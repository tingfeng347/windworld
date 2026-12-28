"""Make a portable WebGL 2 copy of the actual WindWorld WGSL entry points.

Refresh the small precompiled file after shader edits with
WINDFILM_TINT=/path/to/glsl-enabled/tint python3 games/wayfarer/glstages.py
The build refuses stale code. Distribution needs neither Tint nor a server.
"""
import gzip
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

src = Path(__file__).resolve().parent
root = src.parents[1]
cache = src/'glsl-3.json.gz'
version = 2


def shader_source():
    template = (src/'index.html').read_text()
    order = re.findall(r'@@(\w+)@@', template.split('const shader=`', 1)[1].split('`;', 1)[0])
    parts = {'palette': (root/'build/wayfarer/palette.wgsl').read_text()}
    files = {'wgsl': 'world', 'wildWGSL': 'wildlife'}
    return '\n'.join(parts[k] if k in parts else
                     (src/(files.get(k, k.removesuffix('WGSL'))+'.wgsl')).read_text() for k in order)


def fingerprint(wgsl):
    return hashlib.sha256(f'{version}\n{wgsl}'.encode('utf-8')).hexdigest()


def webgl_source(wgsl):
    # The shared pass already converts vector and struct arrays. Here we also
    # have a nested placement read and a three-word, bit-exact vertex layout.
    old = 'return models[u32(models[tag-192u].origin.x)+instance];'
    wgsl = wgsl.replace(old, 'let baseId=u32(models[tag-192u].origin.x); return models[baseId+instance];')
    wgsl = wgsl.replace('var<storage,read> mesh:array<u32>;', '''var mesh:texture_2d<u32>;
fn wfVert(i:u32)->vec3u{
    let w=textureDimensions(mesh).x;
    return textureLoad(mesh,vec2u(i%w,i/w),0).xyz;
}''')
    load = r'let (\w+)=mesh\[(?:3\*id|id\*3){}\];'
    pattern = ''.join(load.format(suffix) for suffix in ('', r'\+1', r'\+2'))
    wgsl = re.sub(pattern, r'let words=wfVert(id);let \1=words.x;let \2=words.y;let \3=words.z;', wgsl)
    if 'mesh[' in wgsl or 'var mesh:texture_2d<u32>' not in wgsl:
        raise ValueError('Unsupported packed vertex lookup')
    # Offscreen rows use the same numeric coordinates in both backends.
    # The WebGL drawing buffer alone starts at bottom left. Flip its six
    # fragment entry points at shader build time instead of blitting a
    # second full-size RGBA8 texture on every displayed frame.
    heights = {'film': 'u.display.y', 'ascii': 'u.display.y', 'between': 'u.display.y',
               'chartFrame': 'u.optics.y', 'lampCanvas': 'u.optics.y',
               'showPrint': 'f32(textureDimensions(sceneTex).y)'}
    for fn, height in heights.items():
        head = rf'(@fragment fn {fn}\(@builtin\(position\) )(\w+)(:vec4f\)->@location\(0\) vec4f\{{)'
        def screen(m):
            return (m[1]+'wfPixel'+m[3]+'\n    let '+m[2]+'=vec4f(wfPixel.x,'+
                    height+'-wfPixel.y,wfPixel.zw);')
        wgsl, changed = re.subn(head, screen, wgsl)
        if changed != 1:
            raise ValueError('Missing presentation coordinates in '+fn)
    return wgsl


def es_builtins(code):
    """GLSL ES 3.10 intrinsics without ES 3.00 equivalents."""
    extra = ''
    if 'unpackUnorm4x8(' in code:
        code = code.replace('unpackUnorm4x8(', 'wfUnpack(')
        extra += """
vec4 wfUnpack(uint x) {
    return vec4(uvec4(x, x >> 8u, x >> 16u, x >> 24u) & uvec4(255u)) / 255.;
}
"""
    if 'bitCount(' in code:
        code = code.replace('bitCount(', 'wfPop(')
        extra += """
int wfPop(uint x) {
    x -= (x >> 1u) & 0x55555555u;
    x = (x & 0x33333333u) + ((x >> 2u) & 0x33333333u);
    return int((((x + (x >> 4u)) & 0x0f0f0f0fu) * 0x01010101u) >> 24u);
}
"""
    return code.replace('precision highp int;', 'precision highp int;'+extra, 1)


def compile_stages(wgsl):
    sys.path.insert(0, str(root/'web'))
    import glsl
    compiler = glsl.compiler()
    if not compiler:
        raise ValueError('WINDFILM_TINT must point to a GLSL-enabled Tint executable.')
    source = webgl_source(wgsl)
    entries = re.findall(r'@(?:vertex|fragment)\s+fn\s+(\w+)', source)
    bindings = {name: int(slot) for slot, name in re.findall(
        r'@binding\((\d+)\)\s+var(?:<[^>]+>)?\s+(\w+)\s*:', source)}
    stages = {}
    with TemporaryDirectory() as folder:
        path = Path(folder)/'wayfarer.wgsl'
        path.write_text(glsl.storage_textures(source, bindings, set(bindings.values())), encoding='utf8')
        for entry in sorted(entries):
            output = subprocess.check_output([compiler, '--format', 'glsl', '--entry-point', entry,
                                              '--disable-robustness', 'true', path], encoding='utf8')
            stage = glsl.es300(output, bindings)
            # Unsigned integer data must use an unfiltered sampler.
            for symbol, name in re.findall(r'uniform highp usampler2D ([vf]_(mesh|visible));', stage['code']):
                stage['textures'][symbol] = [bindings[name], None]
            stage['code'] = es_builtins(stage['code'])
            stages[entry] = stage
    return stages


def verify(wgsl):
    data = json.loads(gzip.decompress(cache.read_bytes()))
    if data['wgsl'] != fingerprint(wgsl):
        raise ValueError('WGSL changed. Run games/wayfarer/glstages.py before packaging.')
    entries = set(re.findall(r'@(?:vertex|fragment)\s+fn\s+(\w+)', wgsl))
    if entries != set(data['stages']):
        raise ValueError('WebGL 2 shader manifest does not match the WGSL entry points')


if __name__ == '__main__':
    source = shader_source()
    stages = compile_stages(source)
    payload = json.dumps({'wgsl': fingerprint(source), 'stages': stages}, separators=(',', ':')).encode('utf8')
    cache.write_bytes(gzip.compress(payload, 9, mtime=0))
    verify(source)
    print(len(stages), 'WindWorld shader entry points in', cache.stat().st_size, 'bytes')
