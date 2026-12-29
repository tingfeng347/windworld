"""Run after building check-film and windfilm-stitch in build/native."""
import json
from pathlib import Path
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from render import Film
from renderer.delivery import deliver

film = Film('check-film')
film.info['cuts'] = [1]
film.mix = film.source / 'audio/mix.wav'
config = dict(flat=[256,144], sphere=[1024,512])
with tempfile.TemporaryDirectory(dir=film.output) as temp:
    film.output = Path(temp)
    deliver(film, config, 'v1')
    config['shots'] = {'1':2}
    new = deliver(film, config, 'v2', 'v1', [1])
    info = json.loads((new / 'manifest.json').read_text(encoding='utf8'))
    for mode in config.keys() - {'shots'}:
        rows = info['editions'][mode]['shots']
        if [(r['revision'],r['samples']) for r in rows] != [('v1',1),('v2',2)]:
            raise RuntimeError(f'Unexpected retake history for {mode}')
