#!/usr/bin/env python3
"""dual_check.py T : recount every perfect-island box of the table with W+L <= T with swan_dual (which follows the water, not the land)
and compare with swan_dp for every possible number of sea squares, zeros included."""
import subprocess, sys, json, os
D = os.path.dirname(os.path.abspath(__file__)) + '/..'; T = int(sys.argv[1]); C = D + '/dualboxes.jsonl'
plain, dual = {}, {}
for x in open(D + '/boxes.jsonl'):
    r = json.loads(x); w, l, om, _ = r['key']
    if (w, l) not in plain or om > plain[(w, l)][0]: plain[(w, l)] = (om, {q[1]: q[4] for q in r['rows'] if q[0] == 0})
if os.path.exists(C):
    for x in open(C): r = json.loads(x); dual[tuple(r['key'])] = {int(k): v for k, v in r['res'].items()}
same = nonzero = bad = 0
for (w, l), (om, res) in sorted(plain.items(), key=lambda j: (sum(j[0]), j[0])):
    if w + l > T: continue
    k = (w, l, om)
    if k not in dual:
        out = subprocess.run(['nice', '-n', '5', D + '/swan_dual', str(w), str(l), str(om)], capture_output=True, text=True, check=True).stdout
        dual[k] = {int(x.split()[4]): int(x.split()[6]) for x in out.split('\n') if x.startswith('dual')}
        with open(C, 'a') as f: f.write(json.dumps(dict(key=k, res=dual[k])) + '\n')
    for o in range(om + 1):
        a, b = res.get(o, 0), dual[k].get(o, 0)
        if ((w-1)*(l-1) - o) % 3 == 0 or a or b: same += a == b; bad += a != b; nonzero += a > 0
        if a != b: print('DISAGREES', w, l, 'sea', o, 'land method', a, 'water method', b, flush=True)
    print('box', w, l, 'sea <=', om, 'done', flush=True)
print('PROBLEM' if bad else 'ALL AGREE', 'W+L <=', T, ':', same, 'box counts,', nonzero, 'of them nonzero')
