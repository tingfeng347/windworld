from pathlib import Path
import shutil
import subprocess as sp
from tempfile import TemporaryDirectory
import unittest

from renderer import conform, encode


class Conform(unittest.TestCase):
    def test_playlist(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'list.ffconcat'

            def bounds(*names):
                path.write_text('ffconcat version 1.0\n' + ''.join(
                    f"file '{name}'\nduration 100000us\n" for name in names), encoding='ascii')
                return [(a, b) for a, b, _ in conform.reels(path, 6)]

            self.assertEqual(bounds('000000.mp4', '000003.mp4'), [(0, 3), (3, 6)])
            self.assertEqual(bounds('f0000-0006.mp4'), [(0, 6)])
            for names in [('1.mp4',), ('0.mp4', '0.mp4'), ('0-2.mp4', '3-6.mp4'),
                          ('0-5.mp4',), ('../0.mov',), ('0.mp4', '6.mp4'), ()]:
                with self.subTest(names=names), self.assertRaises(ValueError):
                    bounds(*names)

    @unittest.skipUnless(shutil.which('ffmpeg') and shutil.which('ffprobe'), 'requires FFmpeg')
    def test_wrong_picture_with_matching_duration(self):
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            movie = root / '合片.mp4'
            path = root / 'list.ffconcat'
            path.write_text("ffconcat version 1.0\nfile '0-6.mp4'\nduration 250000us\n"
                            "file '6-12.mp4'\nduration 250000us\n", encoding='ascii')

            def clip(name, color):
                sp.run([*encode.FFMPEG, '-f', 'lavfi', '-i', f'color={color}:s=128x64:r=24',
                        '-frames:v', '6', '-c:v', 'libx264', root / name], check=True)

            clip('0-6.mp4', 'blue')
            clip('6-12.mp4', 'red')
            sp.run([*encode.FFMPEG, '-f', 'concat', '-i', path, '-c:v', 'copy', movie], check=True)
            self.assertEqual(conform.compare(movie, path), (2, 12))
            clip('6-12.mp4', 'blue')
            with self.assertRaisesRegex(ValueError, '第 6 帧.*第 0 帧'):
                conform.compare(movie, path)
