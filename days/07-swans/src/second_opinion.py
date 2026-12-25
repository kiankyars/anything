#!/usr/bin/env python3
"""second_opinion.py [WIDTH] : recount the table in ../data.json with programs written separately by a second checker (needs g++).
WIDTH = widest box side that is swept: 7 -> 1-13 lakes, 11 -> 1-35, 12 -> 1-43 (default, about 10 seconds of computing), 13 -> 1-51, 14 -> 1-59,
15 -> all of 1-64 (a few minutes).
For every number of lakes h it starts from the smallest size the area rule allows, not from the published size, so it also shows that nothing smaller exists.
Compared: sizes, every box count, every mirror / half-turn / quarter-turn count, and the number of different islands (Burnside's lemma)."""
import collections, json, math, os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); WIDTH = int(sys.argv[1]) if len(sys.argv) > 1 else 12
TABLE = {r['lakes']: r for r in json.load(open(HERE + '/../data.json'))['table']}
root = lambda x: math.isqrt(x - 1) + 1                                   # square root, rounded up
def least(h):                                                            # n+1-2h >= half the perimeter of the box, and the box holds n+h squares
    n = 1
    while n + 1 - 2 * h < root(4 * (n + h)): n += 1
    return n
targets = [(h, n) for h in TABLE for n in range(least(h), TABLE[h]['squares'] + 1)]
R = collections.defaultdict(dict)
with tempfile.TemporaryDirectory() as tmp:
    for p in ('second_opinion', 'second_opinion_quarter'):
        subprocess.run(['g++', '-O3', '-march=native', '-std=c++17', '-w', '-o', f'{tmp}/{p}', f'{HERE}/{p}.cpp'], check=True)
    open(tmp + '/t', 'w').write(''.join(f'{h} {n}\n' for h, n in targets))
    big = max(n + 1 - 2 * h for h, n in targets)
    jobs = [['second_opinion', '1', w, 't'] for w in range(1, WIDTH + 1)] + [['second_opinion', '2', w, 't'] for w in range(2, big)] \
        + [['second_opinion', '3', w, 't'] for w in range(2, WIDTH + 1)] + [['second_opinion_quarter', 't', 3, WIDTH]]
    for j in jobs:
        for x in subprocess.run([f'{tmp}/{j[0]}'] + [tmp + '/t' if a == 't' else str(a) for a in j[1:]], capture_output=True, text=True, check=True).stdout.split('\n'):
            if x: name, *v = x.split(); w, l, n, h, c = map(int, v); R[name][w, l, n, h] = c
good = bad = boxes = 0; alone = []
for h, n in targets:
    T = n + 1 - 2 * h; mine, fixed, free = {}, 0, 0
    todo = [(w, S - w) for S in range(T - 3, T + 1) for w in range(1, S // 2 + 1) if w * (S - w) >= n + h]
    if any(w > WIDTH for w, _ in todo): continue
    for w, l in todo:
        k = (w, l, n, h); c = R['ALL'][k]; lr, ud, half = R['LR'].get(k, 0), R['UD'].get(k, 0), R['R180'].get(k, 0); boxes += 1
        assert ud == R['LR'].get((l, w, n, h), 0), 'the two ways to count top-bottom mirrors differ'
        diag, quarter = (R['DIAG'].get(k, 0), R['R90'].get(k, 0)) if w == l else (0, 0)
        q, rest = divmod(c + lr + ud + half + 2 * diag + 2 * quarter, 8 if w == l else 4); assert rest == 0
        fixed += c * (1 if w == l else 2); free += q
        if c: mine[w, l] = (c, *sorted((lr, ud)), half, diag, quarter)
    row = TABLE[h]
    if n < row['squares']: ok = fixed == 0                               # allowed by the area rule, but no such island exists
    else: ok = (fixed, free) == (row['fixed'], row['islands']) and mine == {(b[0], b[1]): (b[3], *sorted(b[4:6]), *b[6:]) for b in row['boxes']}
    good += ok; bad += not ok; alone += [h] * (free == 1)
    if not ok: print('DIFFERS', h, 'lakes', n, 'squares:', fixed, free, mine)
    elif n == row['squares']: print(f'{h:2d} lakes, {n:3d} squares: {free} different islands, agrees')
print('PROBLEM' if bad else 'ALL AGREE', f': {good} sizes in {boxes} boxes; exactly one island for {alone} lakes'); sys.exit(bad > 0)
