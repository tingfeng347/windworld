import importlib.util
import unittest


@unittest.skipUnless(importlib.util.find_spec('numpy'), 'optional NumPy')
class Seams(unittest.TestCase):
    def test_edges(self):
        import numpy as np
        from renderer import seams

        for width in (1024, 2048, 2880, 4096, 8192):
            h = width // 2
            edges = seams.boundaries(width, h)
            luma = np.zeros((h, width), dtype='u1')
            for name, edge in edges.items():
                self.assertEqual(seams.score(luma, edge), 0)
            luma[:, :width//2] = 240
            self.assertEqual(seams.score(luma, edges['longitude']), 1)
            self.assertEqual(seams.score(luma, edges['sides']), 0)
            luma[:, :width//8] = 0
            self.assertEqual(seams.score(luma, edges['sides']), .25)
            for pole in ('north', 'south'):
                luma.fill(0)
                y, x, _, _ = edges[pole]
                luma[y[0], x] = 240
                self.assertEqual(seams.score(luma, edges[pole]), 1)
            luma[:, ::2] = 240
            self.assertEqual(seams.score(luma, edges['longitude']), 0)

    def test_dimensions(self):
        from renderer import seams
        for size in [(1920, 1080), (1026, 513), (32, 16)]:
            with self.assertRaises(ValueError):
                seams.boundaries(*size)
