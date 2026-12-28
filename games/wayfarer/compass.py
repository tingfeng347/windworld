"""Fit each journal compass to its walkable ground in map units."""
from math import hypot


def compass(scene):
    # Shift higher floors towards the top left so a bridge and its landing
    # remain separate. Open ground has a single height, so use a plan view.
    west, north = (0, 0) if scene.get('open') else (
        (.54, .21) if scene.get('inside') else (.14, .24))
    disks = []

    def add(point, radius=0):
        x, y, z = point
        disks.append((x - west*y, z - north*y, radius))

    if scene.get('open'):
        # The signed runs in clear cover half-metre cells. The four corners
        # of each row of walkable cells also cover any path between them.
        half = scene['fieldSize']
        n = half * 4
        start = 0
        for count in scene['clear']:
            stop = start + abs(count)
            if count > 0:
                while start < stop:
                    row, x = divmod(start, n)
                    span = min(n - x, stop - start)
                    for a in (x, x + span):
                        for b in (row, row + 1):
                            disks.append((a/2 - half, b/2 - half, 0))
                    start += span
            start = stop
        if start != n * n:
            raise ValueError('invalid journal ground mask')
    else:
        for site in scene['sites']:
            add(site['p'], site['r'])
            for corner in site['outline']:
                add(corner)
        for bay in scene.get('court', {}).get('bays', []):
            add(bay['p'], max(bay['w'], bay['r']))
        for p in scene.get('flight', {}).get('line', []):
            add(p)
    for edge in scene['paths']:
        for p in edge['line']:
            add(p, edge['w'])

    # Refine the centre at build time. The final radius includes every
    # disk even on an irregular map. Leave room for the player ring (4.7)
    # inside the longest compass ticks (90).
    def extent(x, z):
        return max(hypot(u-x, v-z)+r for u, v, r in disks)

    a, b = ((min(p[k]-p[2] for p in disks) + max(p[k]+p[2] for p in disks)) / 2
            for k in (0, 1))
    radius = extent(a, b)
    step = radius / 4
    for _ in range(9):
        radius, a, b = min((extent(x, z), x, z)
                           for x in (a, a-step, a+step) for z in (b, b-step, b+step))
        step /= 2
    return [round(v, 6) for v in (a, b, 84 / radius, west, north)]
