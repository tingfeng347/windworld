import json
from pathlib import Path
import shutil
import subprocess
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
    def test_short_reel_before_long_reel(self):
        def pipe(size, samples, frames, options, **kwargs):
            subprocess.run([*encode.FFMPEG, '-f', 'lavfi', '-i', 'testsrc2=s=256x128:r=24',
                            '-frames:v', frames[-1], *options], check=True)

        with tempfile.TemporaryDirectory() as tmp, patch.object(encode, 'fingerprint', return_value='test'):
            film = Film.__new__(Film)
            film.output = film.source = Path(tmp)
            film.mix = film.source / 'absent.wav'
            film.pipe = pipe
            for n in (1, 2):
                film.info = dict(title='short', fps=24, frames=n+20, cuts=[n], deep=False, cutBlack=n+20)
                folder = delivery.deliver(film, {'flat':[256,128]}, f'v{n}')
                self.assertEqual(encode.check_frames(folder/'flat/feature.mp4', n+20)['has_b_frames'], 0)
            self.assertNotIn('-bf', encode.reel_options(dict(frames=30, cuts=[10], cutBlack=30), 0, 10))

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
                try:
                    from renderer import pulses
                except ModuleNotFoundError:
                    pass
                else:
                    movie = two / 'flat/feature.mp4'
                    self.assertEqual([r[0] for r in pulses.scan(movie,{3})], [1,4])
                    windows = list(pulses.audio(movie,film.mix,12000))
                    self.assertEqual(windows[0]['compared'],12000)
                    report = movie.with_suffix('.pulses.csv')
                    report.write_text('previous')
                    with patch('sys.argv', ['pulses', str(movie)]), patch.object(
                            pulses, 'scan', side_effect=ValueError('decode failed')):
                        with self.assertRaisesRegex(ValueError, 'decode failed'):
                            pulses.main()
                    self.assertEqual(report.read_text(), 'previous')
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


class Quality(unittest.TestCase):
    @unittest.skipUnless(shutil.which('ffmpeg'), 'needs ffmpeg')
    def test_resample_before_audio_window(self):
        try:
            from renderer import pulses
        except ModuleNotFoundError as error:
            if error.name not in ('numpy','cv2'):
                raise
            self.skipTest('optional motion screening dependencies')
        with tempfile.TemporaryDirectory() as folder:
            paths = []
            for rate in (48000, 96000):
                path = Path(folder) / f'{rate}.wav'
                with wave.open(str(path), 'wb') as out:
                    out.setparams((2,2,rate,0,'NONE',''))
                    out.writeframes(bytes(4*rate*4))
                paths.append(path)
            windows = list(pulses.audio(*paths, 4*48000))
            self.assertEqual([w['compared'] for w in windows], [144000, 48000])

    def test_pulse_and_lag(self):
        try:
            from renderer import pulses
            import numpy as np
        except ModuleNotFoundError as error:
            if error.name not in ('numpy','cv2'):
                raise
            self.skipTest('optional motion screening dependencies')
        rng = np.random.default_rng(42)
        a = rng.integers(30,170,size=(240,320),dtype=np.uint8)
        self.assertGreater(pulses.inspect(a,a+30,a)[2],25)
        self.assertEqual(pulses.inspect(a,a+15,a+30)[2],0)
        audio = rng.normal(size=(12000,2))
        self.assertEqual(pulses.alignment(audio,np.roll(audio,117,axis=0))['lagSamples'],117)
        self.assertIsNone(pulses.alignment(audio,audio*0))
