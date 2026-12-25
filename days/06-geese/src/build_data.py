#!/usr/bin/env python3
"""Collects the program outputs in results/ into ../data.json (standard library only).
Also makes the complete list of all snowflakes with n <= 5 by a third, very simple method:
start from the centre, add one orbit at a time, throw away repeats (rotations never matter, mirror images are merged)."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, ".."))
import verify as v

def read(name):
    path = os.path.join(HERE, "results", name)
    return [int(line.split()[1]) for line in open(path)] if os.path.exists(path) else []

turn, turn2 = read("turn_stream_tm.txt"), read("turn_cone_tm.txt")
both = min(len(turn), len(turn2)); assert turn[:both] == turn2[:both]
mirror = read("mirror_cone_tm.txt"); holes = read("turn_holes_stream_tm.txt"); holes2 = read("turn_holes_cone_tm.txt")
k = min(len(holes), len(holes2)); assert holes[:k] == holes2[:k]; holes = holes[:k]
mholes = read("mirror_holes.txt")

table = []
for n, f in enumerate(turn):
    m = mirror[n]; assert (f + m) % 2 == 0
    row = {"n": n, "hexagons": 6 * n + 1, "snowflakes": str((f + m) // 2), "perfect": str(m), "lopsided": str((f - m) // 2), "fixed": str(f)}
    if n < len(holes) and n < len(mholes): row["with_holes_too"] = str((holes[n] + mholes[n]) // 2)
    row["checked_by"] = 2 if n < both else 1
    table.append(row)

def rings(orbits):
    out = [0] * max([k for k, _ in orbits] + [0])
    for k, i in orbits: out[k - 1] |= 1 << i
    return out
flip = lambda o: frozenset((k, (k - i) % k) for k, i in o)
examples, level = [], {frozenset()}
for n in range(6):
    good = []
    for o in sorted(level, key=lambda o: sorted(o)):
        if not v.has_hole(v.full_pattern(o)): good.append(o)
    assert len(good) == int(table[n]["snowflakes"]), (n, len(good))
    for o in sorted(good, key=lambda o: (flip(o) != o, sorted(o))): examples.append({"n": n, "perfect": flip(o) == o, "how": "complete list", "rings": rings(o)})
    nxt = set()
    for o in level:                                                   # all connected patterns (holes allowed while growing)
        cells = v.full_pattern(o)
        for x, y in cells:
            for dx, dy in v.DIRS:
                d = (x + dx, y + dy)
                if d not in cells: p = o | {v.sector_index(d)}; nxt.add(min(p, flip(p), key=lambda q: sorted(q)))
    level = nxt

def samples(name, how, quota):
    seen, cnt = set(), {}
    for line in open(os.path.join(HERE, "results", name)):
        a = list(map(int, line.split())); n, r = a[0], a[1:]
        o = frozenset((k + 1, i) for k, m in enumerate(r) for i in range(k + 1) if m >> i & 1)
        key = min(o, flip(o), key=lambda q: sorted(q))
        if key in seen or cnt.get(n, 0) >= quota.get(n, 0): continue   # keep the first few different ones, in the order drawn
        seen.add(key); cnt[n] = cnt.get(n, 0) + 1
        examples.append({"n": n, "perfect": flip(o) == o, "how": how, "rings": r})
samples("samples_turn.txt", "random", {8: 40, 12: 40, 16: 40, 20: 40, 24: 40, 28: 40, 36: 40, 40: 40})
samples("samples_mirror.txt", "random perfect", {12: 40, 20: 40, 30: 40, 40: 40, 60: 40})

data = {
 "slug": "06-geese",
 "what": "Snowflakes: connected, hole-free patterns of 6n+1 equal hexagons that look the same after a 60-degree turn. Two patterns count as the same if one is a turn or mirror image of the other.",
 "how_to_draw": "rings[k-1] is a bitmask for ring k; bit i (0 <= i < k) switches on the hexagon with axial coordinates (x,y) = (k-i, i) and its five copies under (x,y) -> (-y, x+y). The centre (0,0) is always on. Pixel position for pointy-top hexagons of size s: px = s*sqrt(3)*(x + y/2), py = s*1.5*y.",
 "columns": {"snowflakes": "different shapes (this is OEIS A253927)", "perfect": "those with mirror symmetry as well (all 12 symmetries)", "lopsided": "shapes that differ from their mirror image, each counted once together with its mirror image", "fixed": "patterns when mirror images count separately (= perfect + 2*lopsided)", "with_holes_too": "shapes when holes are allowed (centre hexagon still present)", "checked_by": "number of independent large-scale programs that gave this value"},
 "published_until_n": 9, "table": table, "perfect": [str(x) for x in mirror],
 "random_how": "Examples marked 'random' are exact uniform random draws from ALL fixed patterns of that size (src/sampler.cpp), 'random perfect' likewise from all perfect ones (src/sample_perfect.py). Seeds are fixed, repeats are skipped.",
 "examples": examples}
json.dump(data, open(os.path.join(HERE, "..", "data.json"), "w"), separators=(",", ":"))
print("n up to", len(turn) - 1, "checked twice up to", both - 1, "perfect up to", len(mirror) - 1, "examples", len(examples), "bytes", os.path.getsize(os.path.join(HERE, "..", "data.json")))
