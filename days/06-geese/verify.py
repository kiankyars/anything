#!/usr/bin/env python3
"""Checks for day 6 (six geese a-laying: snowflakes). Standard library only, well under a minute.

A snowflake = a connected, hole-free set of hexagons that looks the same after a 60-degree turn.
It has 6n+1 hexagons: the centre and n rings-of-six.  We describe it by one sixth of it:
ring k (k = 1, 2, ...) has k cells per sixth, numbered i = 0..k-1; cell (k,i) sits at axial
coordinates (k-i, i) and its five copies are the rotations (x,y) -> (-y, x+y).

What is checked:
  1. a direct listing of all snowflakes with up to 61 hexagons (known terms, first new term)
  2. an independent pure-Python recount with a ring-by-ring recursion up to n = 18 (109 hexagons)
  3. the same for the "perfect" (mirror-symmetric) snowflakes up to n = 32, plus their direct listing up to n = 18
  4. with holes allowed: the published counts of John Mason (oeis.org/A000228/a000228_2.pdf) up to 31 hexagons
  5. simple identities linking the columns of the table for every n
  6. every example picture in data.json: size, connected, no hole, symmetry label, no repeats
The largest counts cannot be recomputed here in a minute; the programs in src/ do that.
"""
import json, os, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
T0 = time.time()
FAILED = 0

def report(ok, text):
    global FAILED
    if not ok: FAILED += 1
    print(("PASS " if ok else "FAIL ") + text, "[%.1fs]" % (time.time() - T0), flush=True)

DIRS = [(1, 0), (0, 1), (-1, 1), (-1, 0), (0, -1), (1, -1)]          # cyclic order
rot = lambda c: (-c[1], c[0] + c[1])                                  # turn by 60 degrees
mirror = lambda c: (c[1], c[0])                                       # one of the mirrors
dist = lambda c: max(abs(c[0]), abs(c[1]), abs(c[0] + c[1]))

def sector_index(c):
    """(k,i) of the copy of cell c in the standard sixth"""
    k = dist(c)
    for _ in range(6):
        x, y = c
        if x + y == k and 0 <= y < k: return (k, y)
        c = rot(c)
    raise ValueError(c)

def full_pattern(orbits):
    cells = {(0, 0)}
    for k, i in orbits:
        c = (k - i, i)
        for _ in range(6): cells.add(c); c = rot(c)
    return cells

def is_connected(cells):
    todo = [next(iter(cells))]; seen = set(todo)
    while todo:
        x, y = todo.pop()
        for dx, dy in DIRS:
            d = (x + dx, y + dy)
            if d in cells and d not in seen: seen.add(d); todo.append(d)
    return len(seen) == len(cells)

def has_hole(cells):
    R = max(map(dist, cells)) + 1                                    # flood the outside
    box = {(x, y) for x in range(-R, R + 1) for y in range(-R, R + 1) if dist((x, y)) <= R}
    empty = box - cells
    return not is_connected(empty)

# ---------- 1. direct listing ----------
def listing(nmax, perfect=False):
    """Redelmeier's algorithm on orbits. Returns counts of hole-free (all, mirror-symmetric) patterns.
    perfect=True: orbits of the full 12-fold symmetry group (weights 1 and 2) instead of rotations only."""
    def orbit(kk):
        k, i = kk
        return (k, min(i, (k - i) % k)) if perfect else kk
    nbr, ring = {}, {}
    for k in range(1, nmax + 2):
        for i in range(k):
            c = (k - i, i); lst = []
            for dx, dy in DIRS:
                d = (c[0] + dx, c[1] + dy)
                lst.append((0, 0) if d == (0, 0) else orbit(sector_index(d)))
            if orbit((k, i)) == (k, i): nbr[(k, i)] = lst
    weight = {kk: (1 if (not perfect or kk[1] == 0 or 2 * kk[1] == kk[0]) else 2) for kk in nbr}
    mir = {kk: (kk[0], (kk[0] - kk[1]) % kk[0]) for kk in nbr}
    allc, sym = [0] * (nmax + 1), [0] * (nmax + 1); allc[0] = sym[0] = 1
    occ = {(0, 0), (1, 0)}; allc[1] = sym[1] = 1
    seen = set(occ)
    # Euler characteristic of the plane pattern = 1 + 6*chi with chi summed over added orbits:
    # each added cell changes it by 1 - (number of runs of occupied cells around it).
    def runs(c):
        n = [d in occ for d in nbr[c]]
        return sum(1 for a in range(6) if n[a] and not n[a - 1])
    sys.setrecursionlimit(10000)
    def rec(untried, n, chi):
        while untried:
            c = untried.pop(); m = n + weight[c]
            if m > nmax: continue
            h = chi + weight[c] * (1 - runs(c)); occ.add(c)
            if perfect:
                if not has_hole_fast(): allc[m] += 1
            elif h == 0:
                allc[m] += 1
                if all(mir[d] in occ for d in occ if d != (0, 0)): sym[m] += 1
            if m < nmax:
                new = [d for d in dict.fromkeys(nbr[c]) if d not in seen]; seen.update(new)
                rec(untried + new, m, h); seen.difference_update(new)
            occ.discard(c)
    def has_hole_fast():                                              # flood fill on the wedge of orbits
        R = max(k for k, _ in occ) + 1
        todo = [(R, 0)]; got = {(R, 0)}
        while todo:
            c = todo.pop()
            for d in nbr[c]:
                if d not in got and d not in occ and d[0] <= R: got.add(d); todo.append(d)
        total = sum(1 for c in nbr if c[0] <= R and c not in occ)
        return len(got) != total
    first = [d for d in dict.fromkeys(nbr[(1, 0)]) if d not in seen]; seen.update(first)
    rec(first, 1, 0)
    return allc, sym

# ---------- 2./3. ring-by-ring recursion with component labels ----------
def canon(st):
    m = {}; p = q = 0; out = []
    for a in st:
        b = m.get(a)
        if b is None:
            if a > 0: p += 1; b = p
            else: q -= 1; b = q
            m[a] = b
        out.append(b)
    return tuple(out)

def bridge_bound(st, cyclic, unit):
    """safe lower bound for the cells still needed to join all occupied pieces: of the empty gaps that are
    linked to each other all but one must be bridged, and a gap of g cells needs at least g new cells."""
    T = len(st); gaps = []; i = 0
    while i < T:
        if st[i] < 0:
            j = i
            while j < T and st[j] < 0: j += 1
            gaps.append([st[i], j - i, i == 0 or j == T]); i = j
        else: i += 1
    if len(gaps) < 2: return 0
    if cyclic and st[0] < 0 and st[-1] < 0: gaps[0][1] += gaps[-1][1]; gaps.pop()
    tot, big = {}, {}
    for lab, g, edge in gaps:
        if edge and not cyclic: g = 10 ** 6                           # a gap reaching a mirror axis is never bridged
        tot[lab] = tot.get(lab, 0) + g; big[lab] = max(big.get(lab, 0), g)
    return unit * sum(tot[l] - big[l] for l in tot)

def push(table, st, w, poly, N, cyclic, unit, cache):
    st = canon(st); lim = cache.get(st)
    if lim is None: lim = cache[st] = N - bridge_bound(st, cyclic, unit)
    acc = table.get(st)
    for s, v in poly.items():
        if s + w <= lim:
            if acc is None: acc = table[st] = {}
            acc[s + w] = acc.get(s + w, 0) + v

def count_cone(N, holes=False):
    """all snowflakes (fixed orientation), sizes 6n+1 for n <= N"""
    F = [0] * (N + 1); F[0] = 1; F[1] = 1
    cur = {(1,): {1: 1}}                                              # ring 1 filled
    for k in range(2, N + 1):
        for j in range(1, k + 1):                                     # cells 1,2,...,k-1,0 of ring k
            new, cache = {}, {}
            for st, poly in cur.items():
                left = st[-1]; right = st[0] if j == 1 or len(st) < 2 else st[1]
                old = 0 if j == 1 else st[0]; rest = st if j == 1 else st[1:]
                for occ in (1, 0):
                    same = {a for a in (left, right, old) if a and (a > 0) == bool(occ)}
                    r = rest
                    if same:
                        t = min(same)
                        if len(same) > 1: r = tuple(t if a in same else a for a in r)
                    else: t = 99 if occ else -99
                    if old and (old > 0) != bool(occ) and old not in r and not (holes and old < 0): continue   # lost island or closed hole
                    push(new, r + (t,), occ, poly, N, True, 1, cache)
            cur = new
        for st, poly in cur.items():
            if max(st) == 1:                                          # all occupied pieces already joined
                for s, v in poly.items(): F[s] += v
    return F

def count_wedge(N, holes=False):
    """perfect snowflakes: work in the 30-degree wedge between two mirror axes"""
    F = [0] * (N + 1); F[0] = 1; F[1] = 1
    cur = {(1,): {1: 1}}
    for k in range(2, N + 1):
        h = (k - 1) // 2; last = k // 2
        for i in range(last + 1):
            new, cache = {}, {}; w = 1 if i == 0 or 2 * i == k else 2
            for st, poly in cur.items():
                # frontier: new ring cells 0..i-1, then old ring cells max(i-1,0)..h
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
                    if any(g not in r and not (holes and g < 0) for g in gone): continue
                    push(new, r, w * occ, poly, N, False, 2, cache)
            cur = new
        for st, poly in cur.items():
            if max(st) == 1:
                for s, v in poly.items(): F[s] += v
    return F

def main():
    data = json.load(open(os.path.join(HERE, "data.json")))
    tab = data["table"]
    free = [int(r["snowflakes"]) for r in tab]; perf = [int(r["perfect"]) for r in tab]; fixed = [int(r["fixed"]) for r in tab]
    known = [1, 1, 2, 4, 11, 37, 136, 540, 2229, 9505]
    A, S = listing(10)
    mine = [(a + s) // 2 for a, s in zip(A, S)]
    report(mine[:10] == known, "direct listing reproduces the ten published terms " + ",".join(map(str, mine[:10])))
    report(mine == free[:11] and S == perf[:11], "direct listing confirms the first new term a(10) = %d (61 hexagons)" % mine[10])
    n = 18; F = count_cone(n)
    report(F == fixed[:n + 1], "independent recursion agrees with the table for n = 0..%d (up to %d hexagons)" % (n, 6 * n + 1))
    P, _ = listing(18, perfect=True)
    report(P == perf[:19], "direct listing of perfect snowflakes agrees for n = 0..18")
    n = 32; W = count_wedge(n); pl = [int(v) for v in data["perfect"]]
    report(W == pl[:n + 1] and perf == pl[:len(perf)], "independent recursion for perfect snowflakes agrees for n = 0..%d" % n)
    H = count_cone(8, holes=True); M = count_wedge(8, holes=True)
    mason = [(0, 1), (0, 1), (0, 2), (2, 2), (8, 4), (33, 8)]             # his columns R60 and ALL for sizes 1,7,13,19,25,31
    report([((h - m) // 2, m) for h, m in zip(H, M)][:6] == mason and all((h + m) // 2 == int(r["with_holes_too"]) for h, m, r in zip(H, M, tab)),
           "with holes allowed the recursion reproduces John Mason's published counts up to 31 hexagons")
    report(all(2 * a == f + p for a, f, p in zip(free, fixed, perf)) and all(int(r["lopsided"]) * 2 == f - p for r, f, p in zip(tab, fixed, perf)),
           "identities snowflakes = (fixed + perfect)/2, mirror pairs = (fixed - perfect)/2 hold for n = 0..%d" % (len(tab) - 1))
    # examples
    seen, bad, cnt = set(), 0, 0
    for ex in data["examples"]:
        orb = [(k + 1, i) for k, mask in enumerate(ex["rings"]) for i in range(k + 1) if mask >> i & 1]
        cells = full_pattern(orb); n = ex["n"]
        ok = len(orb) == n and len(cells) == 6 * n + 1 and all(m >> (k + 1) == 0 for k, m in enumerate(ex["rings"]))
        ok = ok and {rot(c) for c in cells} == cells and is_connected(cells) and not has_hole(cells)
        ok = ok and (({mirror(c) for c in cells} == cells) == ex["perfect"])
        key = min(tuple(sorted(cells)), tuple(sorted(mirror(c) for c in cells)))
        ok = ok and key not in seen; seen.add(key); bad += not ok; cnt += 1
    report(bad == 0, "all %d example snowflakes are connected, hole-free, sixfold symmetric, correctly labelled and different" % cnt)
    small = {n: sum(1 for ex in data["examples"] if ex["n"] == n) for n in range(6)}
    report(all(small[n] == free[n] for n in range(6)), "the gallery contains every snowflake with n <= 5: " + str(small))
    print("%s in %.1f s" % ("ALL CHECKS PASSED" if not FAILED else "%d CHECK(S) FAILED" % FAILED, time.time() - T0))
    sys.exit(1 if FAILED else 0)

if __name__ == "__main__":
    main()
