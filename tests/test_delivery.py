import json
from pathlib import Path
import shutil
import tempfile
import unittest
from unittest.mock import patch
import wave

from render import Film
from renderer import delivery, encode


class Delivery(unittest.TestCase):
    def test_plan(self):
        info = dict(cuts=[2], frames=5)
        for data in [{}, {'flat':[256,121]}, {'sphere':[3840,2160]}, {'flat':[256,128],'shots':{'1':3}},
                     {'flat':[256,128],'samples':True}, {'flat':[256,128],'samples':129}]:
            with self.assertRaises(ValueError):
                delivery.plan(info, data)
        self.assertEqual(delivery.plan(info, {'sphere':[1024,512],'shots':{'2':6}})[1],
                         [(0,2,1),(2,5,6)])

    @unittest.skipUnless(shutil.which('ffmpeg') and shutil.which('ffprobe'), 'needs ffmpeg')
    def test_retake(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            film = Film.__new__(Film)
            film.source = root / 'films/demo'
            film.source.mkdir(parents=True)
            film.output = root / 'out'
            film.binary = root / 'demo'
            film.mix = film.source / 'silence.wav'
            film.info = dict(title='test', fps=24, frames=6, cuts=[3], deep=False, cutBlack=6)
            with wave.open(str(film.mix),'wb') as f:
                f.setparams((2,2,48000,0,'NONE',''))
                f.writeframes(bytes(48000))
            calls = []

            def pipe(size, samples, frames, options, **kwargs):
                calls.append((samples, frames[1]))
                import subprocess
                subprocess.run([*encode.FFMPEG, '-f', 'lavfi', '-i', 'color=s=256x128:r=24',
                                '-frames:v', '3', *options], check=True)
            film.pipe = pipe
            config = dict(flat=[256,128], assets=['light.bin'])
            asset = film.source / 'light.bin'
            asset.write_bytes(b'A')
            with patch.object(encode, 'fingerprint', side_effect=lambda f,n,s: s[1]['light.bin']):
                one = delivery.deliver(film, config, 'one')
                before = (one/'manifest.json').read_bytes()
                config['shots'] = {'3':2}
                asset.write_bytes(b'B')
                with self.assertRaisesRegex(ValueError, 'keep-unselected'):
                    delivery.deliver(film, config, 'two', 'one', [3])
                two = delivery.deliver(film, config, 'two', 'one', [3], True)
                self.assertEqual(calls, [(1,'0'),(1,'3'),(2,'3')])
                self.assertEqual((one/'manifest.json').read_bytes(), before)
                rows = json.loads((two/'manifest.json').read_text())['editions']['flat']['shots']
                self.assertEqual([r['revision'] for r in rows], ['one','two'])
                with self.assertRaises(ValueError):
                    delivery.deliver(film, config, 'two')
                (two/'flat/000000.mp4').write_bytes(b'broken')
                with self.assertRaisesRegex(ValueError, '摘要'):
                    delivery.deliver(film, config, 'three', 'two', [3])
                self.assertFalse((two.parent/'three').exists())
                self.assertTrue((one/'flat/000000.mp4').stat().st_size > 6)
