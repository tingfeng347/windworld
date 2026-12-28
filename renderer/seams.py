"""Rank suspicious longitude and cube edges of an 8-bit WindWorld panorama."""
import argparse
import json
from pathlib import Path
import subprocess as sp

import numpy as np

from . import encode


def boundaries(width, height):
    if width != 2 * height or width % 8 or width < 128:
        raise ValueError('需要宽度至少 128 且为 8 的倍数的 2:1 全景')
    # At a polar face boundary |y| = max(|x|, |z|) on the unit sphere.
    x = np.arange(width)
    angle = (x + .5) * (2 * np.pi / width)
    lat = np.arctan(np.maximum(np.abs(np.sin(angle)), np.abs(np.cos(angle))))
    top = np.rint(height * (.5 - lat / np.pi)).astype(int)
    offset = np.array([0, -4, -3, -2, 2, 3, 4])[:, None]

    def vertical(columns, rows):
        col = np.repeat(columns, len(rows)) + offset
        row = np.tile(rows, len(columns))
        return row, col % width, row, (col - 1) % width

    def horizontal(rows):
        row = rows + offset
        return row, x, row - 1, x

    return {
        'longitude': vertical([0], np.arange(height)),
        'sides': vertical(np.arange(1, 8, 2) * (width // 8),
                          np.arange(top.max()+2, height-top.max()-2)),
        'north': horizontal(top),
        'south': horizontal(height-top),
    }


def score(luma, indices):
    y, x, previous_y, previous_x = indices
    jumps = np.abs(luma[y, x].astype('i2') - luma[previous_y, previous_x])
    # Isolated luma step across the seam, with quiet strips on both sides.
    return float(np.mean((jumps[0] >= 12) & (jumps[1:].max(axis=0) < 4)))


def inspect(path):
    stream = encode.probe(path)['streams'][0]
    if stream.get('pix_fmt') != 'yuv420p':
        raise ValueError('接缝检查需要 8 位 yuv420p 视频')
    w, h, count = (int(stream[k]) for k in ('width', 'height', 'nb_frames'))
    edges = boundaries(w, h)
    peaks = {name: [] for name in edges}
    command = [*encode.FFMPEG, '-i', path, '-map', '0:v:0', '-vf', 'extractplanes=y',
               '-fps_mode', 'passthrough', '-f', 'rawvideo', '-']
    with sp.Popen(command, stdout=sp.PIPE) as decoder:
        try:
            for i in range(count):
                data = decoder.stdout.read(w*h)
                if len(data) != w*h:
                    raise ValueError(f'第 {i} 帧解码不完整')
                luma = np.frombuffer(data, dtype='u1').reshape(h, w)
                for name, indices in edges.items():
                    value = score(luma, indices)
                    if value:
                        peaks[name].append((i, value))
            if decoder.stdout.read(1):
                raise ValueError('解码帧数超过容器记录')
        finally:
            decoder.stdout.close()
        if decoder.wait():
            raise sp.CalledProcessError(decoder.returncode, command)
    return dict(frames=count, width=w, height=h,
                peaks={k: sorted(v, key=lambda p: -p[1])[:8] for k, v in peaks.items()})


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('movie', type=Path)
    print(json.dumps(inspect(parser.parse_args().movie), indent=2))
