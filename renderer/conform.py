"""Compare decoded pictures of a stream-copy master with its ordered WindWorld reels."""
import argparse
from pathlib import Path
import re
import subprocess as sp

from . import encode


def reels(playlist, count):
    # Read only WindWorld's local numeric filenames. Never run a supplied concat script.
    lines = playlist.read_text(encoding='ascii').splitlines()
    if len(lines) < 3 or len(lines) % 2 != 1 or lines[0] != 'ffconcat version 1.0':
        raise ValueError('分段清单不完整')
    clips = []
    for name, duration in zip(lines[1::2], lines[2::2]):
        match = re.fullmatch(r"file '(f?([0-9]+)(?:-([0-9]+))?\.(?:mp4|mov))'", name)
        if not match or not re.fullmatch(r'duration [0-9]+us', duration):
            raise ValueError(f'无法识别分段记录 {name}')
        clips.append((int(match[2]), match[3], playlist.parent / match[1]))
    bounds = [a for a, _, _ in clips] + [count]
    if bounds[0] != 0 or bounds != sorted(set(bounds)):
        raise ValueError('分段必须从零开始并严格递增，且不超出片长')
    for (a, end, path), b in zip(clips, bounds[1:]):
        if end is not None and int(end) != b:
            raise ValueError(f'{path.name} 终点与下一段或片长不符')
        yield a, b, path


def pictures(path, count, pix_fmt):
    # Remuxing H.264 can insert parameter sets. Hash the native decoded planes in
    # presentation order instead of requiring byte-identical compressed packets.
    data = sp.check_output([*encode.FFMPEG, '-i', path, '-map', '0:v:0',
                            '-fps_mode', 'passthrough', '-c:v', 'rawvideo',
                            '-pix_fmt', '+' + pix_fmt, '-f', 'framehash', '-hash', 'sha256', '-'])
    hashes = [line.rsplit(b',', 1)[-1].strip() for line in data.splitlines()
              if line and not line.startswith(b'#')]
    if len(hashes) != count or any(len(h) != 64 for h in hashes):
        raise ValueError(f'{path} 应解码 {count} 帧，得到 {len(hashes)} 帧')
    return hashes


def compare(movie, playlist):
    video = encode.probe(movie)['streams'][0]
    count = int(video['nb_frames'])
    layout = ('width', 'height', 'pix_fmt')
    shape = tuple(video[k] for k in layout)
    clips = list(reels(playlist, count))
    result = pictures(movie, count, shape[2])
    for a, b, path in clips:
        stream = encode.probe(path)['streams'][0]
        if tuple(stream[k] for k in layout) != shape:
            raise ValueError(f'{path.name} 尺寸或像素格式与成片不符')
        for i, digest in enumerate(pictures(path, b-a, shape[2]), a):
            if result[i] != digest:
                raise ValueError(f'成片第 {i} 帧与 {path.name} 第 {i-a} 帧不同')
    return len(clips), count


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('movie', type=Path)
    parser.add_argument('playlist', type=Path)
    args = parser.parse_args()
    segments, frames = compare(args.movie, args.playlist)
    print(f'{segments} 段，共 {frames} 帧，解码画面逐帧一致')
