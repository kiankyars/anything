#!/usr/bin/env python3
"""sat_check.py T [CMAX] : compare the SAT count with the transfer matrix (boxes.jsonl, sym.jsonl) in every box with W+L <= T, for every possible
number of sea squares, zero counts included. Plain counts above CMAX (default 1000) are skipped, symmetric counts never.
sat_check.py table A B : recount with SAT every symmetric count that the table uses for A..B lakes (final.json)."""
import sys, json, os, collections
from sat_sym import count
D = os.path.dirname(os.path.abspath(__file__)) + '/..'
if sys.argv[1] == 'table':
    f = json.load(open(D + '/final.json')); A, B = int(sys.argv[2]), int(sys.argv[3]); same = bad = nonzero = 0
    for n in range(A, B + 1):
        for w, l, o, c, _, V, H, R, DD, Q in f[str(n)]['boxes']:
            todo = [('v', w, l, V), ('r', w, l, R)] + ([('d', w, l, DD)] if w == l else [('v', l, w, H)])
            for g, a, b, want in todo:
                got = count(a, b, o, g); same += got == want; bad += got != want; nonzero += want > 0
                if got != want: print('DISAGREES', n, 'lakes', a, b, 'sea', o, g, 'sat', got, 'table', want, flush=True)
        print(n, 'lakes: symmetric counts done', flush=True)
    print('PROBLEM' if bad else 'ALL AGREE', 'lakes', A, 'to', B, ':', same, 'symmetric counts,', nonzero, 'of them nonzero'); sys.exit(bad > 0)
T = int(sys.argv[1]); CMAX = int(sys.argv[2]) if len(sys.argv) > 2 else 1000
plain, sym = {}, {}
for x in open(D + '/boxes.jsonl'):
    r = json.loads(x); w, l, om, _ = r['key']
    if (w, l) not in plain or om > plain[(w, l)][0]: plain[(w, l)] = (om, {q[1]: q[4] for q in r['rows'] if q[0] == 0})
for x in open(D + '/sym.jsonl'):
    r = json.loads(x); m, w, l, om = r['key']
    if m == 'Q': continue                      # quarter turns come from the SAT program itself
    if (m, w, l) not in sym or om > sym[(m, w, l)][0]: sym[(m, w, l)] = (om, {int(k): v for k, v in r['res'].items()})
ok = bad = skipped = 0; nonzero = 0; kinds = collections.Counter()
jobs = [((w, l), 'id', om, res) for (w, l), (om, res) in plain.items()] + [((w, l), m.lower(), om, res) for (m, w, l), (om, res) in sym.items()]
for (w, l), g, om, res in sorted(jobs, key=lambda j: (sum(j[0]), j[0], j[1])):
    if w + l > T: continue
    for o in range(om + 1):
        if ((w-1)*(l-1) - o) % 3: continue
        want = res.get(o, 0)
        if g == 'id' and want > CMAX: skipped += 1; continue
        got = count(w, l, o, g); good = got == want
        ok += good; bad += not good; nonzero += want > 0; kinds[g] += 1
        if not good: print('DISAGREES', w, l, 'sea', o, g, 'sat', got, 'matrix', want, flush=True)
    print('box', w, l, g, 'done, comparisons so far', ok + bad, flush=True)
print('PROBLEM' if bad else 'ALL AGREE', 'W+L <=', T, ':', ok, 'comparisons', dict(kinds), 'of which', nonzero, 'nonzero;', skipped, 'large counts skipped')
