"""Screen moving image regions and compare a delivered soundtrack to its mix."""
import argparse
import csv
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess as sp

import cv2 as cv
import numpy as np

from . import encode


def track(frame, other, p):
    # Small patches, three pyramid levels. Reject occlusions and newly
    # revealed surfaces by tracking back to the middle frame.
    def shift(a,b,src):
        return cv.calcOpticalFlowPyrLK(a,b,src,None,winSize=(17,17),maxLevel=3,
            criteria=(cv.TERM_CRITERIA_COUNT|cv.TERM_CRITERIA_EPS,18,.012))
    dst, good, _=shift(frame,other,p)
    home, more, _=shift(other,frame,dst)
    keep=good & more
    keep=keep.ravel().astype(bool) & (np.linalg.norm(home-p,axis=1)<.58)
    h,w=frame.shape
    keep&=((dst[:,0]>=5)&(dst[:,1]>=5)&(dst[:,0]<w-5)&(dst[:,1]<h-5))
    return dst,keep


def sample(im,points):
    x=points[:,0,None]+np.array([-2,0,2]*3,'float32')
    y=points[:,1,None]+np.repeat(np.array([-2,0,2],'float32'),3)
    return cv.remap(im,x,y,cv.INTER_LINEAR,borderMode=cv.BORDER_REPLICATE).astype('float32')


def match_frame(img):
    # Suppress local brightness changes only for correspondence. A sudden
    # change must not make all features in that patch untrackable.
    box=cv.blur(img,(15,15))
    return cv.addWeighted(img,1.08,box,-1.08,128.)


def inspect(a,b,c,matched=None):
    left,mid,right=matched if matched is not None else map(match_frame,(a,b,c))
    points=cv.goodFeaturesToTrack(mid,480,.0025,11,blockSize=5)
    if points is None:return (0,0,0,0,0,0)
    p=points[:,0,:]
    pp, lp=track(mid,left,p)
    pn, ln=track(mid,right,p)
    both=lp & ln
    if not both.any():return (0,0,0,0,0,0)
    pp,p,pn=[x[both] for x in (pp,p,pn)]
    x,y,z=[sample(i,pts) for i,pts in zip((a,b,c),(pp,p,pn))]
    d1,d2=y-x,y-z
    # A monotone shift in lighting is not a one-frame flash. Use the
    # median of a 3 x 3 stencil so one singular pixel does not score a tile.
    pulses=np.where((d1*d2)>0,np.minimum(np.abs(d1),np.abs(d2)),0)
    residual=np.median(pulses,axis=1)
    j=int(np.argmax(residual))
    return (len(residual),round(float(residual.mean()),4),
        round(float(np.percentile(residual,95)),3),float(residual[j]),int(p[j,0]),int(p[j,1]))

def scan(path, cuts):
    """Keep only the current triple. Never compare across a cut."""
    reader = cv.VideoCapture(str(path))
    if not reader.isOpened():
        raise ValueError(f'无法打开 {path}')
    previous = middle = None
    index = 0
    try:
        while True:
            ok, frame = reader.read()
            if not ok:
                break
            if index in cuts:
                previous = middle = None
            gray = cv.cvtColor(frame, cv.COLOR_BGR2GRAY)
            frame = cv.GaussianBlur(gray, (5, 5), .82)
            current = (frame, match_frame(frame))
            if previous is not None:
                images, matched = zip(previous, middle, current)
                yield (index-1, *inspect(*images, matched=matched))
            previous, middle = middle, current
            index += 1
    finally:
        reader.release()
    encode.check_frames(path, index)


def alignment(reference, copy):
    """Zero-lag stereo correlation and strongest-channel delay in samples."""
    a, b = reference.astype('d'), copy.astype('d')
    energy = np.sqrt((a*a).sum(0)*(b*b).sum(0))
    if energy.max() < 1e-6:
        return None
    coefficients = (a*b).sum(0) / np.maximum(energy, 1e-8)
    channel = int(energy.argmax())
    size = 1 << (2*len(a)-1).bit_length()
    corr = np.fft.irfft(np.fft.rfft(b[:,channel],size) *
                        np.conj(np.fft.rfft(a[:,channel],size)),size)
    limit = min(len(a)-1, 4096)
    lag = int(np.argmax(corr[np.arange(-limit,limit+1)]))-limit
    return dict(lagSamples=lag, correlation=coefficients.round(7).tolist())


def audio(path, reference, count):
    def window(file, offset, length):
        # Bound memory even for long films. Decode the two inputs at 48 kHz.
        raw = sp.check_output([*encode.FFMPEG, '-ss', str(offset/48000), '-i', file,
                               '-map', '0:a:0', '-ac','2','-ar','48000',
                               '-af', f'aresample=48000,atrim=end_sample={length}', '-f','f32le','-'])
        return np.frombuffer(raw,dtype='<f4').reshape(-1,2)

    for start in range(0,count,144000):
        length = min(144000,count-start)
        a, b = (window(file,start,length) for file in (reference,path))
        n = min(len(a),len(b))
        if n == 0:
            raise ValueError('音轨提前结束')
        yield dict(second=start/48000, compared=n, expected=length, result=alignment(a[:n],b[:n]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('movie', type=Path)
    parser.add_argument('--cuts', nargs='+', type=int, default=[])
    parser.add_argument('--mix', type=Path)
    args = parser.parse_args()
    path = args.movie
    stream = encode.probe(path)['streams'][0]
    frames = int(stream['nb_frames'])
    if any(not 0 < cut < frames for cut in args.cuts):
        parser.error('切点须为影片内部的帧号')
    # Failed decodes and missing mixes must not truncate an earlier QA report.
    with TemporaryDirectory(dir=path.parent) as directory:
        report = Path(directory) / 'pulses.csv'
        with report.open('w', newline='') as output:
            writer = csv.writer(output)
            writer.writerow(['frame','tracked','mean','p95','peak','x','y'])
            writer.writerows(scan(path,set(args.cuts)))
        if args.mix:
            count = round(float(stream['duration'])*48000)
            result = list(audio(path,args.mix,count))
            alignment_report = Path(directory) / 'alignment.json'
            alignment_report.write_text(json.dumps(result,indent=2)+'\n')
            alignment_report.replace(path.with_suffix('.alignment.json'))
        report.replace(path.with_suffix('.pulses.csv'))


if __name__ == '__main__':
    main()
