#!/usr/bin/env python3
"""hex_free.py HMAX : list the smallest hexagon islands with 1..HMAX lakes, check each by flood fill, and count them up to the 12 turns/mirrors.
Squares (q,r) of a slanted grid stand for hexagons; neighbours are (1,0) (0,1) (-1,1) and their opposites."""
import json, os, subprocess, sys
D = os.path.dirname(os.path.abspath(__file__)) + '/..'; H = int(sys.argv[1]); N6 = [(1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1)]
def fill(s, ok):
    seen, todo = {s}, [s]
    while todo:
        q, r = todo.pop()
        for a, b in N6:
            p = (q+a, r+b)
            if p not in seen and ok(p): seen.add(p); todo.append(p)
    return seen
def survey(A):
    if len(fill(min(A), A.__contains__)) != len(A): return None
    Q = [q for q, _ in A]; R = [r for _, r in A]
    water = {(q, r) for q in range(min(Q)-1, max(Q)+2) for r in range(min(R)-1, max(R)+2)} - A
    water -= fill((min(Q)-1, min(R)-1), water.__contains__); n, sizes = 0, []
    while water: c = fill(min(water), water.__contains__); water -= c; sizes.append(len(c))
    return len(A), len(sizes), max(sizes)
def standard(A):
    best = None
    for m in range(2):
        B = [(r, q) for q, r in A] if m else list(A)
        for _ in range(6):
            B = [(-r, q+r) for q, r in B]; a = min(q for q, _ in B); b = min(r for _, r in B)
            t = tuple(sorted((q-a, r-b) for q, r in B)); best = t if best is None or t < best else best
    return best
best = {}; where = {}
for x in open(D + '/hexboxes.jsonl'):
    r = json.loads(x); w, l, _ = r['key']
    for h, n, c in r['rows']:
        if h <= H and n <= best.get(h, 10**9):
            if n < best.get(h, 10**9): best[h] = n; where[h] = {}
            where[h][(w, l)] = c
out = {}
for h in sorted(where):
    n = best[h]; forms, fixed = {}, 0
    for (w, l), c in sorted(where[h].items()):
        o = subprocess.run(['nice', '-n', '5', D + '/hex_dp', str(w), str(l), str(h), 'list', str(n), str(h)], capture_output=True, text=True, check=True).stdout.split('\n')
        pics = [x for x in o if x and set(x) <= set('#./o')]; assert len(pics) == len(set(pics)) == c, (h, w, l, len(pics), c)
        fixed += c * (1 if w == l else 2)
        for p in pics:
            A = {(q, r) for r, row in enumerate(p.split('/')) for q, ch in enumerate(row) if ch == '#'}
            s = survey(A); assert s is not None and s[:2] == (n, h), (p, s); f = standard(A); forms.setdefault(f, [0, s[2]])
    # every form must be met in all its different positions
    pos = 0
    for f in forms:
        S = set()
        for m in range(2):
            B = [(r, q) for q, r in f] if m else list(f)
            for _ in range(6):
                B = [(-r, q+r) for q, r in B]; a = min(q for q, _ in B); b = min(r for _, r in B); S.add(tuple(sorted((q-a, r-b) for q, r in B)))
        pos += len(S)
    assert pos == fixed, (h, pos, fixed)
    out[h] = dict(cells=n, fixed=fixed, islands=len(forms), biggest_lake=max(v[1] for v in forms.values()), shapes=[list(map(list, f)) for f in sorted(forms)])
    print(h, 'lakes', n, 'hexagons, placements', fixed, ', different islands', len(forms), ', biggest lake', out[h]['biggest_lake'], flush=True)
json.dump(out, open(D + '/hex_free.json', 'w'))
