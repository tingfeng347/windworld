"""Versioned AVC shot deliveries. Existing movie/panorama caches are untouched."""
import argparse
import json
from fractions import Fraction
from pathlib import Path
import re
import shutil
import subprocess as sp
from tempfile import TemporaryDirectory

from . import encode, panorama


def plan(info, config):
    if not isinstance(config, dict) or config.keys() - {'flat', 'sphere', 'samples', 'shots', 'assets'}:
        raise ValueError('未知交付字段')
    bounds = [0, *info['cuts'], info['frames']]
    if sorted(set(bounds)) != bounds:
        raise ValueError('无效切点')
    sizes = {}
    for mode in ('flat', 'sphere'):
        if mode not in config:
            continue
        size = config[mode]
        if (not isinstance(size, list) or len(size) != 2 or
                any(type(v) is not int or not 120 <= v <= 8192 or v % 2 for v in size)):
            raise ValueError('输出尺寸应为偶数宽高')
        w, h = size
        if w < 256 or (mode == 'sphere' and (w != 2*h or w % 8 or w < 1024)):
            raise ValueError('全景须为 2:1、宽度至少 1024 且为 8 的倍数，普通版宽度至少 256')
        sizes[mode] = size
    if not sizes:
        raise ValueError('未指定输出版本')
    shots = config.get('shots', {})
    if not isinstance(shots, dict) or shots.keys() - set(map(str, bounds[:-1])):
        raise ValueError('采样覆盖须使用镜头起始帧')
    default = config.get('samples', 1)
    if any(type(n) is not int or not 1 <= n <= 128 for n in [default, *shots.values()]):
        raise ValueError('采样数应为 1 至 128')
    return sizes, [(a, b, shots.get(str(a), default)) for a, b in zip(bounds, bounds[1:])]


def dependencies(film, config):
    files = config.get('assets', [])
    if not isinstance(files, list):
        raise ValueError('assets 应为相对路径列表')
    result = {}
    for name in files:
        if not isinstance(name, str) or Path(name).is_absolute():
            raise ValueError('资源须位于影片目录下')
        path = (film.source / name).resolve(strict=True)
        path.relative_to(film.source.resolve())
        result[name] = encode.digest(path)
    return result


def render_clip(film, mode, size, shot, path):
    start, end, samples = shot
    if mode == 'sphere':
        panorama.capture(film, size[0], samples, 'high', start, end-start, path, mux=False)
    else:
        info = dict(film.info, frames=end-start, cutBlack=film.info['cutBlack']-start)
        film.pipe(tuple(size), samples, ['--start', str(start), '--count', str(end-start)],
                  ['-an', *encode.convert('yuv420p'), *encode.avc_options(info),
                   *panorama.clocks(info['fps']), path], deep=info['deep'])


def video(path, size, count, fps):
    stream = encode.check_frames(path, count)
    if ([stream['width'], stream['height']] != size or stream['codec_name'] != 'h264'
            or stream['pix_fmt'] != 'yuv420p'):
        raise ValueError(f'{path} 画幅或编码不符')
    panorama.check_timing(path, stream, count, fps)
    return stream


def assemble(film, mode, size, folder, rows):
    fps, count = film.info['fps'], film.info['frames']
    lines = ['ffconcat version 1.0']
    for row in rows:
        a, b = row['start'], row['end']
        us = round(b*1_000_000/fps) - round(a*1_000_000/fps)
        lines.extend([f"file '{a:06d}.mp4'", f'duration {us}us'])
    playlist = folder / 'join.ffconcat'
    playlist.write_text('\n'.join(lines)+'\n', encoding='ascii')
    path = folder / 'feature.mp4'
    sp.run([*encode.FFMPEG, '-f', 'concat', '-safe', '1', '-i', playlist,
            *encode.tracks(film, False, faststart=mode=='flat'), '-c:v', 'copy',
            *panorama.clocks(fps), path], check=True)
    if mode == 'sphere':
        panorama.mark_spherical(path)
        panorama.progressive(path)
    if (film.source / 'zh.srt').is_file():
        encode.disable_caption(path)
    stream = video(path, size, count, fps)
    if mode == 'sphere':
        panorama.check(film, path)
    elif any('projection' in d for d in stream.get('side_data_list', [])):
        raise ValueError('普通版出现投影元数据')
    streams = encode.probe(path)['streams']
    audio = [s for s in streams if s['codec_type']=='audio']
    if len(audio) != int(film.mix.is_file()):
        raise ValueError('音轨数量异常')
    for track in audio:
        if (abs(Fraction(track['duration']) - Fraction(count, fps)) > Fraction(3,100)
                or abs(Fraction(track['start_time'])-Fraction(stream['start_time'])) > Fraction(1,100)):
            raise ValueError('音画起点或时长不符')
    sp.run([*encode.FFMPEG, '-i', path, '-map', '0:v', '-map', '0:a?', '-f', 'null', '-'], check=True)
    return encode.digest(path)


def deliver(film, config, revision, base=None, retake=(), keep=False):
    sizes, shots = plan(film.info, config)
    root = film.output / 'editions'
    for name in [revision] + ([base] if base is not None else []):
        if not re.fullmatch('[A-Za-z0-9_-]+', name):
            raise ValueError('版本名只能含英文、数字、下划线和短横线')
    target = root / revision
    if target.exists():
        raise ValueError('请指定新版本，已有版本保持不变')
    if (bool(retake) != bool(base) or set(retake) - {s[0] for s in shots}
            or len(set(retake)) != len(retake) or (keep and not base)):
        raise ValueError('局部重拍需指定基版和不重复的镜头起始帧')
    layout = dict(fps=film.info['fps'], sizes=sizes, bounds=[[a,b] for a,b,_ in shots])
    inputs = dependencies(film, config)
    tools = [encode.digest(Path(__file__)), encode.digest(Path(panorama.__file__))]
    if 'sphere' in sizes:
        tools.append(encode.digest(film.binary.with_name('windfilm-stitch'+film.binary.suffix)))
    source = encode.fingerprint(film, None, [tools, inputs])
    manifest = dict(layout=layout, source=source, assets=inputs, base=base,
                    retake=list(retake), keep=keep, editions={})
    for name, path in [('mix', film.mix), ('subtitles', film.source / 'zh.srt')]:
        manifest[name] = encode.digest(path) if path.is_file() else None
    if base:
        previous = json.loads((root / base / 'manifest.json').read_text(encoding='utf8'))
        if previous['layout'] != layout:
            raise ValueError('基版时间轴或画幅不匹配')
        if previous['source'] != source and not keep:
            raise ValueError('源码或资源已变化，核对影响范围后才可使用 --keep-unselected')
    root.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=root) as temp:
        stage = Path(temp) / 'edition'
        for mode, size in sizes.items():
            folder = stage / mode
            folder.mkdir(parents=True)
            rows = []
            for i, shot in enumerate(shots):
                a, b, samples = shot
                clip = folder / f'{a:06d}.mp4'
                if base and a not in retake:
                    old = previous['editions'][mode]['shots'][i]
                    if (old['start'], old['end'], old['samples']) != shot:
                        raise ValueError(f'第 {a} 帧起的采样变化需要重拍')
                    shutil.copyfile(root / base / mode / clip.name, clip)
                    if encode.digest(clip) != old['sha256']:
                        raise ValueError(f'基版片段摘要不符 {mode}/{clip.name}')
                    rows.append(old)
                else:
                    render_clip(film, mode, size, shot, clip)
                    rows.append(dict(start=a, end=b, samples=samples, source=source,
                                     revision=revision, sha256=encode.digest(clip)))
                video(clip, size, b-a, layout['fps'])
            digest = assemble(film, mode, size, folder, rows)
            manifest['editions'][mode] = dict(shots=rows, sha256=digest)
        (stage / 'manifest.json').write_text(json.dumps(manifest, indent=2)+'\n', encoding='utf8')
        stage.rename(target)
    return target


def main():
    from render import Film, build, films
    from . import assets
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('film', choices=films())
    parser.add_argument('config', type=Path)
    parser.add_argument('revision')
    parser.add_argument('--base')
    parser.add_argument('--retake', type=int, nargs='+', default=[])
    parser.add_argument('--keep-unselected', action='store_true')
    args = parser.parse_args()
    config = json.loads(args.config.read_text(encoding='utf8'))
    build(args.film)
    film = Film(args.film)
    sizes, _ = plan(film.info, config)
    if 'sphere' in sizes:
        build('windfilm-stitch')
    film.mix = assets.mix(film.source)
    print(deliver(film, config, args.revision, args.base, args.retake, args.keep_unselected))


if __name__ == '__main__':
    main()
