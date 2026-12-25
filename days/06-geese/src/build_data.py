#!/usr/bin/env python3
"""Collects the program outputs in results/ into ../data.json (standard library only), refusing any disagreement.
Also makes the complete list of all snowflakes with n <= 5 by yet another, very simple method: start from the
centre, add one orbit of six at a time and throw away repeats (mirror images are merged).

How the files in results/ were made ("fixed" counts: mirror images counted separately):
  turn_strands_last.txt    strand_fast 40 0 1            turn_strands_first.txt  strand_fast 33 0 0
  turn_labels.txt          label_stream 40 0             turn_brackets.txt       cone_tm cone 1 28 0
  turn_listing.txt, mirror_listing.txt   the two hole-free columns of   brute 14
  mirror_brackets.txt      cone_tm wedge 72              mirror_labels.txt       wedge_labels 54
  mirror_python.txt        count_wedge(40) of verify.py
  turn_holes_labels.txt    label_stream 30 1             turn_holes_strands.txt  strand_fast 30 1 1
  turn_holes_brackets.txt  cone_tm cone 1 26 1           mirror_holes.txt        wedge_labels 30 1
  second_opinion.txt       second_opinion 38 (modulo 2^64)       third_opinion.txt       third_opinion 40 (modulo 2^32)
  half_slice.txt           half_slice 72 (modulo 2^32, compiled with -DCOEF=uint32_t)
                           (later checks, not used by this script)
  samples_mirror.txt       sample_perfect.py 30 6 12 60 20 60 30 60   and   sample_perfect.py 36 6 36 45
  samples_turn.txt         ring_sampler N DIR 20261225 n m   for n = 8 (60 draws), 12, 16, 20, 24, 28 (50 each) with
                           N = 28, n = 32 (45) with N = 32 and n = 40 (6) with N = 40, where the layers in the folder
                           DIR come from   strand_fast N 0 1 0 unused.bin 1e9 DIR
"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, ".."))
import verify as v

def read(name):
    path = os.path.join(HERE, "results", name)
    return [int(line.split()[1]) for line in open(path) if len(line.split()) == 2] if os.path.exists(path) else []

def merge(sources):
    """longest list, after checking that all lists agree wherever they overlap"""
    lists = {what: read(name) for what, name in sources}
    lists = {what: l for what, l in lists.items() if l}
    best = max(lists.values(), key=len)
    for what, l in lists.items(): assert l == best[:len(l)], "disagreement: " + what
    return best, lists

turn, by = merge([("strands, corner last", "turn_strands_last.txt"), ("strands, corner first", "turn_strands_first.txt"),
                  ("component labels", "turn_labels.txt"), ("brackets, hash table", "turn_brackets.txt"), ("direct listing", "turn_listing.txt")])
mirror, mby = merge([("brackets, hash table", "mirror_brackets.txt"), ("component labels, other direction", "mirror_labels.txt"),
                     ("component labels, Python", "mirror_python.txt"), ("direct listing", "mirror_listing.txt")])
holes, _ = merge([("labels", "turn_holes_labels.txt"), ("strands", "turn_holes_strands.txt"), ("brackets", "turn_holes_brackets.txt")]); mholes = read("mirror_holes.txt")

FAMILY = {"strands, corner last": "strands", "strands, corner first": "strands", "component labels": "labels",
          "brackets, hash table": "brackets", "direct listing": "listing"}   # two visiting orders of one program count once
table = []
for n, f in enumerate(turn):
    m = mirror[n]; assert (f + m) % 2 == 0
    row = {"n": n, "hexagons": 6 * n + 1, "snowflakes": str((f + m) // 2), "perfect": str(m), "lopsided": str((f - m) // 2), "fixed": str(f)}
    if n < len(holes) and n < len(mholes): row["with_holes_too"] = str((holes[n] + mholes[n]) // 2)
    row["programs_agreeing"] = len({FAMILY[what] for what, l in by.items() if n < len(l)})
    table.append(row)

def rings(orbits):
    out = [0] * max([k for k, _ in orbits] + [0])
    for k, i in orbits: out[k - 1] |= 1 << i
    return out
flip = lambda o: frozenset((k, (k - i) % k) for k, i in o)
order = lambda o: sorted(o)
examples, level = [], {frozenset()}
for n in range(6):
    good = [o for o in sorted(level, key=order) if not v.has_hole(v.full_pattern(o))]
    assert len(good) == int(table[n]["snowflakes"]), (n, len(good))
    for o in sorted(good, key=lambda o: (flip(o) != o, order(o))): examples.append({"n": n, "perfect": flip(o) == o, "how": "complete list", "rings": rings(o)})
    nxt = set()
    for o in level:                                                   # all connected patterns; holes allowed while growing
        cells = v.full_pattern(o)
        for x, y in cells:
            for dx, dy in v.DIRS:
                d = (x + dx, y + dy)
                if d not in cells: p = o | {v.sector_index(d)}; nxt.add(min(p, flip(p), key=order))
    level = nxt

def samples(name, how, most):
    path, seen, cnt = os.path.join(HERE, "results", name), set(), {}
    if not os.path.exists(path): return
    for line in open(path):
        a = list(map(int, line.split())); n, r = a[0], a[1:]
        o = frozenset((k + 1, i) for k, m in enumerate(r) for i in range(k + 1) if m >> i & 1)
        key = min(o, flip(o), key=order)
        if key in seen or cnt.get(n, 0) >= most: continue             # keep the first few different ones, in the order drawn
        seen.add(key); cnt[n] = cnt.get(n, 0) + 1
        examples.append({"n": n, "perfect": flip(o) == o, "how": how, "rings": r})
samples("samples_turn.txt", "random", 40)
samples("samples_mirror.txt", "random perfect", 40)

data = {
 "slug": "06-geese",
 "what": "Snowflakes: connected, hole-free patterns of 6n+1 equal hexagons that look the same after a 60-degree turn. Two patterns count as the same if one is a turn or mirror image of the other.",
 "how_to_draw": "rings[k-1] is a bitmask for ring k; bit i (0 <= i < k) switches on the hexagon with axial coordinates (x,y) = (k-i, i) and its five copies under (x,y) -> (-y, x+y). The centre (0,0) is always on. For pointy-top hexagons of size s: px = s*sqrt(3)*(x + y/2), py = s*1.5*y. For patterns up to ring 30 the masks fit in 32 bits; larger ones need BigInt or floating-point division.",
 "columns": {"snowflakes": "different shapes (OEIS A253927)", "perfect": "those that also have mirror symmetry (all 12 symmetries)", "lopsided": "shapes that differ from their mirror image; a shape and its mirror image are counted once", "fixed": "patterns when mirror images count separately (= perfect + 2*lopsided)", "with_holes_too": "shapes when holes are allowed (centre hexagon still present)", "programs_agreeing": "how many different programs produced this value (1 = not yet confirmed by a second program)"},
 "published_until_n": 9,
 "checked": {what: len(l) - 1 for what, l in by.items()}, "perfect_checked": {what: len(l) - 1 for what, l in mby.items()},
 "table": table, "perfect": [str(x) for x in mirror],
 "random_how": "Examples marked 'random' are exact uniform random draws from ALL fixed patterns of that size (src/ring_sampler.cpp); 'random perfect' likewise from all perfect ones (src/sample_perfect.py). Seeds are fixed; repeats are skipped.",
 "snow_crystals_per_year": {"rough_guess": "1000000000000000000000000", "by": "Jon Nelson, cloud physicist; he said he may be off by one or two zeros", "source": "https://www.nbcnews.com/id/wbna16759121",
                            "first_n_with_more_snowflakes": next((r["n"] for r in table if int(r["snowflakes"]) > 10 ** 24), None)},
 "examples": examples}
json.dump(data, open(os.path.join(HERE, "..", "data.json"), "w"), separators=(",", ":"))
print("snowflakes up to n =", len(turn) - 1, data["checked"]); print("perfect up to n =", len(mirror) - 1, data["perfect_checked"])
print("examples", len(examples), "data.json bytes", os.path.getsize(os.path.join(HERE, "..", "data.json")))
