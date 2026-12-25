#!/usr/bin/env python3
"""Uniformly random "perfect" snowflakes (all twelve symmetries), drawn from the exact count.
usage: sample_perfect.py N seed n1 m1 [n2 m2 ...]   (n <= N)
Same recursion as count_wedge in verify.py, but every layer and all arrows are kept; then we walk back from a
random final state, choosing each arrow with probability proportional to the exact number of patterns behind it.
Output: n followed by one bitmask per ring of the 60-degree sector (bit i = cell i of ring k)."""
import os, random, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from verify import canon, bridge_bound

def layers(N):
    out = [(1, 0, {(1,): {1: 1}}, None)]                              # (ring, cell, table, arrows)
    cur = out[0][2]
    for k in range(2, N + 1):
        h, last = (k - 1) // 2, k // 2
        for i in range(last + 1):
            new, back, w = {}, {}, (1 if i == 0 or 2 * i == k else 2)
            for st, poly in cur.items():
                left = st[i - 1] if i else 0
                b1 = st[i] if i else 0
                pos = i + 1 if i else 0
                b2 = st[pos] if pos < len(st) else 0
                for occ in (1, 0):
                    same = {a for a in (left, b1, b2) if a and (a > 0) == bool(occ)}
                    r = st
                    if same:
                        t = min(same)
                        if len(same) > 1: r = tuple(t if a in same else a for a in r)
                    else: t = 99 if occ else -99
                    if i == 0: r = (t,) + r; gone = []
                    else: gone = [r[i]]; r = r[:i] + (t,) + r[i + 1:]
                    if i == last and len(r) > last + 1: gone.append(r[-1]); r = r[:-1]
                    if any(g not in r for g in gone): continue
                    r = canon(r); lim = N - bridge_bound(r, False, 2)
                    hit = False
                    for s, v in poly.items():
                        if s + w * occ <= lim:
                            d = new.setdefault(r, {}); d[s + w * occ] = d.get(s + w * occ, 0) + v; hit = True
                    if hit: back.setdefault(r, []).append((st, occ, w * occ))
            cur = new; out.append((k, i, new, back))
    return out

def main():
    N, seed = int(sys.argv[1]), int(sys.argv[2]); rng = random.Random(seed); L = layers(N)
    for a in range(3, len(sys.argv) - 1, 2):
        n, m = int(sys.argv[a]), int(sys.argv[a + 1]); fin = []
        for t, (k, i, tab, _) in enumerate(L):
            if i == k // 2 or k == 1:
                for st, poly in tab.items():
                    if max(st) == 1 and poly.get(n): fin.append((t, st, poly[n]))
        total = sum(f[2] for f in fin); print("n=%d: %d perfect snowflakes" % (n, total), file=sys.stderr)
        for _ in range(m):
            v = rng.randrange(total)
            for t, st, w in fin:
                if v < w: break
                v -= w
            s, need, rings = n, w, {1: 1}
            while t:
                k, i, _, back = L[t]; prev = L[t - 1][2]
                opts = [(p, occ, dw, prev[p].get(s - dw, 0)) for p, occ, dw in back[st]]
                assert sum(o[3] for o in opts) == need, "backward check failed"
                v = rng.randrange(need)
                for p, occ, dw, w in opts:
                    if v < w: break
                    v -= w
                if occ: rings[k] = rings.get(k, 0) | 1 << i | 1 << ((k - i) % k)
                st, s, need, t = p, s - dw, w, t - 1
            print(n, *[rings.get(k, 0) for k in range(1, max(rings) + 1)])

main()
