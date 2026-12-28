"""Build the WindWorld maps and a self-contained WebGPU / WebGL 2 player."""
import base64
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import glstages
from compass import compass


src = Path(__file__).resolve().parent
root = src.parents[1]
out, build = (root / sub / src.name for sub in ('out', 'build'))
FOUR_WORLDS = range(4)
EFFECTS = {'wind', 'stream', 'spring', 'rigging', 'meadow', 'pinewind', 'shower', 'roof', 'signal', 'crystal', 'page', 'sand', 'winch',
           'fox', 'warble', 'flutter', 'purr', 'jingling', 'hop',
           'stroke', 'flight', 'pin', 'drop', 'tea', 'china', 'stamp', 'release',
           'eave', 'catch', 'unfurl', 'dewdrop', 'fish', 'gust',
           'shuttle0', 'shuttle1', 'shuttle2', 'shuttle3', 'stonewheel', 'stove', 'timbergear'} | {
    f'{surface}{i}' for surface in ('snow', 'board', 'stone', 'moss') for i in range(4)
}
token = re.compile(r'@@([a-zA-Z][\w]*)@@')


def require(ok, why):
    if not ok:
        raise ValueError(why)


def pack(path):
    if path.suffix == '.mesh':
        data = path.with_suffix('.wmesh').read_bytes()
        magic, n, m = struct.unpack_from('<4sII', data)
        escapes = data.count(b'\x80', 12+12*n, 12+12*n+m)
        require(magic == b'WWP2' and n and m and m % 3 == 0 and
                len(data) == 12+12*n+m+4*escapes and path.stat().st_size == 4+12*n+4*m,
                f'{path}: invalid mesh stream')
    else:
        data = path.read_bytes()
    return compressed(data)


def compressed(data):
    return base64.b64encode(gzip.compress(data, 8, mtime=0)).decode()


def serialize(obj):
    return json.dumps(obj, ensure_ascii=False, separators=(',', ':'), allow_nan=False).replace('<', r'\u003c')


def geometry():
    exe = build / 'scene'
    sources = [src/'scene.cpp', *src.glob('*.hpp'), root/'renderer/mesh.hpp', root/'renderer/vec.hpp']
    if not exe.exists() or any(p.stat().st_mtime_ns > exe.stat().st_mtime_ns for p in sources):
        subprocess.run([os.getenv('CXX', 'c++'), '-std=c++20', '-O2', '-Wall', '-I', root/'renderer',
                        src/'scene.cpp', '-o', exe], check=True)
    subprocess.run([exe, build], check=True)
    lantern = (build/'lantern.mesh').read_bytes()
    count, = struct.unpack_from('<I', lantern)
    require(count > 0 and len(lantern) > 4 + count*12 and len(lantern) % 12 == 4, 'Incomplete travel lamp')
    require(max(struct.iter_unpack('<I', lantern[4 + count*12:]))[0] < count, 'Invalid travel lamp index')
    ranges = json.loads((build/'parade.json').read_text())
    lanterns = (build/'parade.mesh').read_bytes()
    verts, = struct.unpack_from('<I', lanterns)
    end = 0
    require(len(ranges) == 3, 'Missing a lantern detail level')
    for base, size in ranges:
        require(base == end and size > 0 and size % 3 == 0, 'Invalid paper lantern range')
        end += size
    require(4 + verts * 12 + end * 4 == len(lanterns), 'Truncated paper lanterns')
    # Keep the clip buffer in sync with walkingPose and climbingPose in WGSL.
    require((build/'gait.bin').stat().st_size == 2*48*10*64, 'Expected 2 clips of 48 frames and 10 joints')


def previous_ground(index, scene):
    """Only ship changes to the old walking surface, never the old models.

    The fixture is a compressed snapshot of clear runs, heights and hiking
    keys from the first release of the four fields (493b841). It is also the
    reference for the saved-coordinate regression in check.cjs.
    """
    past = json.loads(gzip.decompress((src/'fields-v1.json.gz').read_bytes()))[index]
    require(len(scene['heights']) == len(past['heights']), 'changed open ground resolution')
    delta = [[i, v] for i, v in enumerate(past['heights']) if v != scene['heights'][i]]
    return {'heights': delta, 'clear': past['clear'], 'keys': past['keys']}


def map_asset(i):
    scene = json.loads((build/f'{i}.json').read_text())
    mesh = build/f'{i}.mesh'
    with mesh.open('rb') as binary:
        count, = struct.unpack('<I', binary.read(4))
    index_bytes = mesh.stat().st_size - 4 - count * 12
    require(count and index_bytes > 0 and index_bytes % 12 == 0, f'{i}: incomplete triangle data')

    def valid_range(first, length):
        return first >= 0 and length > 0 and (first+length)*4 <= index_bytes and length % 3 == 0

    def site(k):
        return isinstance(k, int) and 0 <= k < len(scene['sites'])

    sites = scene['sites']
    require(all(o.get('surface', -1) >= 0 for o in sites + scene['paths']), f'{i}: missing footing material')
    require(len(sites) == len(scene['markers']), f'{i}: mismatched landmark markers')
    require(len(scene['hinges']) <= 94, f'{i}: hinge tags exceed 32..125')
    require(valid_range(*scene['actor']), f'{i}: invalid traveler draw range')
    require(site(scene['portal']) and not sites[scene['portal']]['action'], f'{i}: invalid portal')
    if scene.get('open'):
        require(valid_range(*scene['mate']) and scene['mate'][0] >= sum(scene['actor']),
                f'{i}: invalid field guide draw range')
        n = scene['fieldSize'] * 2
        house = scene['shelter']
        require(site(house['id']) and house['id'] == len(sites)-1 and
                not sites[house['id']]['action'] and house['id'] != scene['portal'] and
                min(house['rx'], house['rz']) > 2 and isinstance(house['circular'], bool) and
                all(len(house[k]) == 3 for k in ('center', 'look', 'bench', 'vent', 'keeper')) and
                any(e['b'] == house['id'] for e in scene['paths']), f'{i}: invalid workshop')
        require(len(scene['heights']) == (n+1)**2, f'{i}: truncated ground heights')
        require(sum(abs(k) for k in scene['clear']) == 4*n*n, f'{i}: truncated walking mask')
        actions = set(j for j, s in enumerate(sites) if s['action'])
        require(len(sites) <= 23 and len(actions) == 3 and actions == {s['id'] for s in scene['subjects']},
                f'{i}: mismatched photo locations')
        require(all(len(s['p']) == 3 and s['r'] > 0 for s in scene['subjects']), f'{i}: invalid photo target')
    elif scene.get('inside'):
        require(12 <= len(sites) < 23 and sum(bool(s['action']) for s in sites) == 3,
                f'{i}: expected three objects in a walkable chamber')
        require(scene['cuts'][0] < scene['cuts'][1], f'{i}: invalid map slice levels')
        if i == 'hall2':
            require(valid_range(*scene['glass']) and sum(scene['glass']) <= scene['actor'][0],
                    f'{i}: invalid glass submesh')
    else:
        require(site(scene['fieldGate']) and scene['fieldGate'] != scene['portal'] and
                not sites[scene['fieldGate']]['action'], f'{i}: invalid open field entrance')
        require(len(sites) == 30 and not sites[23]['action'] and all(not s['action'] for s in sites[24:]),
                f'{i}: keep the memorial and the outer circuit independent of journal lamps')
        require(len(scene['celestial']) % 8 == 0 and scene['celestial'], f'{i}: broken star chart')
        require(site(scene['sight']['site']) and sites[scene['sight']['site']]['action'], f'{i}: invalid encounter')
        court = scene['court']
        require(court['site'] == 28 and len(court['p']) == 3 and
                court['p'][1] > sites[28]['p'][1]+court['radius'] and
                0 < 2*court['depth'] < court['range'] and 0 < court['radius'] < court['range'] and
                abs(court['pitch']) < .58 and abs(court['yaw']) < 3.142,
                f'{i}: unreachable alignment or buried observatory')
        require(len(court['bays']) == 2 and all(
            len(bay['p']) == 3 and bay['p'][1] == sites[28]['p'][1] and
            1 < bay['w'] < bay['r'] and bay['name'] for bay in court['bays']),
            f'{i}: invalid scenic balconies')
        dial = scene['dial']
        require(site(dial['site']) and dial['site'] != 23 and not sites[dial['site']]['action'] and
                len(dial['p']) == 3, f'{i}: unavailable dial')
        flight = scene['flight']
        for stop, index in [('from', 0), ('to', -1)]:
            s = flight[stop]
            require(site(s) and flight['line'][index] == sites[s]['p'], f'{i}: misaligned {stop} platform')
    batch_tags = {b['id'] for b in scene['batches']}
    for b in scene['batches']:
        if 'far' in b:
            tag, offset, length, pixels = b['far']
            require(0 <= tag < 64 and tag not in batch_tags and valid_range(offset, length)
                    and 0 < length < b['n'] and pixels > 0, f'{i}: invalid distant instance data')
            batch_tags.add(tag)
        require(0 <= b['id'] < 64 and valid_range(b['at'], b['n']), f'{i}: invalid instancing data')
    for path in scene['paths']:
        require(site(path['a']) and site(path['b']) and len(path['line']) > 1, f'{i}: invalid path')
    scene['compass'] = compass(scene)
    scene['packed'] = pack(mesh)
    # Placement records are only needed by the renderer and camera of a
    # visited scene. Keep the chart and routing metadata directly readable.
    scene['placements'] = compressed(serialize(scene.pop('batches')).encode())
    return scene


def player():
    template = (src/'index.html').read_text()
    assets = [map_asset(i) for i in FOUR_WORLDS]
    for i, world in enumerate(assets):
        world['inner'] = map_asset(f'hall{i}')
        world['field'] = map_asset(f'field{i}')
        world['field']['prior'] = previous_ground(i, world['field'])
        entry = world['fieldGate']
        require(entry not in (world['portal'], world['dial']['site'], 23) and not world['sites'][entry]['action'],
                f'{i}: ambiguous field entrance')
    palette = (build/'palette.wgsl').read_text()
    ids = {k: int(v) for k, v in re.findall(r'const (\w+) = (\d+);', palette)}
    recordings = {p.stem: base64.b64encode(p.read_bytes()).decode() for p in sorted((src/'sound').glob('*.ogg'))}
    require(set(recordings) == EFFECTS, f'Audio manifest mismatch: {set(recordings)^EFFECTS}')
    require(ids and max(ids.values()) < 256, 'Material labels must fit one byte')

    # index.html owns the module order. Unknown and duplicate sections should
    # fail at build time, rather than first surfacing as an empty browser tab.
    modules = {p.stem: p.read_text() for p in src.glob('*.js')}
    modules.update({p.stem+'Css': p.read_text() for p in src.glob('*.css')})
    modules.update({k: (src/(v+'.wgsl')).read_text() for k, v in {
        'wgsl': 'world', 'engravingWGSL': 'engraving', 'lamplightWGSL': 'lamplight', 'chartWGSL': 'chart', 'vaultWGSL': 'vault', 'orielWGSL': 'oriel', 'daylightWGSL': 'daylight', 'wildWGSL': 'wildlife', 'starsWGSL': 'stars',
        'real': 'real', 'optics': 'optics', 'workshopWGSL': 'workshop', 'weatherWGSL': 'weather', 'keepersWGSL': 'keepers', 'courtWGSL': 'court', 'paradeWGSL': 'parade', 'trailmatesWGSL': 'trailmates'}.items()})
    modules.update(backend=(root/'web/webgpu.js').read_text(), palette=palette, maps=serialize(assets),
                   chartMesh=pack(build/'chart.mesh'), paradeMesh=pack(build/'parade.mesh'), paradeRanges=(build/'parade.json').read_text(),
                   lampMesh=pack(build/'lantern.mesh'), gait=pack(build/'gait.bin'), materialIds=json.dumps(ids), recordings=serialize(recordings))
    shader = template.split('const shader=`', 1)[1].split('`;', 1)[0]
    glstages.verify(token.sub(lambda m: modules[m[1]], shader))
    modules['miniIcon'] = base64.b64encode((src/'app/icon-32.png').read_bytes()).decode('ascii')
    for prefix in ('dawn', 'snow'):
        for size in ('wide', 'tall', 'portrait', 'square', 'cinema'):
            image = (src/f'app/{prefix}-{size}.webp').read_bytes()
            modules[prefix+size.title()] = base64.b64encode(image).decode('ascii')
    modules['glStages'] = base64.b64encode(glstages.cache.read_bytes()).decode('ascii')
    tags = token.findall(template)
    require(len(set(tags)) == len(tags), 'Duplicate embedded script or asset')
    require(set(tags) == set(modules), f'Missing template section or source: {set(tags)^set(modules)}')
    return token.sub(lambda match: modules[match[1]], template)


def web_cache(folder):
    """Optional offline copy for players who use a web URL."""
    digest = hashlib.sha256((folder/'index.html').read_bytes()).digest()
    integrity = {'index.html': 'sha256-' + base64.b64encode(digest).decode('ascii')}
    worker = (src/'worker.js.in').read_text().replace('__GAME_FILES__', serialize(integrity))
    revision = hashlib.sha256(worker.encode()).hexdigest()[:20]
    (folder/'worker.js').write_text(worker.replace('__GAME_VERSION__', revision))


def main():
    for folder in (out, build):
        folder.mkdir(parents=True, exist_ok=True)
    geometry()
    html = player().encode()
    dest = out/'index.html'
    with tempfile.NamedTemporaryFile(dir=out, delete=False) as temp:
        temp.write(html)
    os.chmod(temp.name, 0o644)
    os.replace(temp.name, dest)
    web_cache(out)
    print(dest, f'{len(html)/1048576:.2f} MiB')


if __name__ == '__main__':
    main()
