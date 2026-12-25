#!/usr/bin/env python3
"""Checks for "Eleven pipers piping: the longest snake on a doughnut".   Python 3 standard library only.

  python3 verify.py          all checks below, well under a minute
  python3 verify.py --full   also re-proves the slower upper bounds (n = 13 open, n = 15; several minutes)

The board is an n x n chessboard whose left/right and top/bottom edges are glued (a torus).  A snake is a chain of cells in
which consecutive cells share an edge and no other two cells of the snake touch.  "open" = two ends, "ring" = it bites its tail.

  1 every snake stored in data.json really is a snake of the stated length               (so the values are reached)
  2 brute force over ALL snakes for n = 3..6                                              (no cleverness at all)
  3 the simple rule gives a ring of n(2n-1)/3 cells for n = 5, 8, 11, ...
  4 the counting steps of the proof in README.md, on every possible row and on every stored snake
  5 an exhaustive search shows that nothing longer exists                                 (so the values are the maximum)
This file shares no code with src/.
"""
import json, os, sys, time
HERE = os.path.dirname(os.path.abspath(__file__)); T0 = time.process_time(); bad = 0
def report(ok, text):
    global bad; bad += not ok
    print(("PASS " if ok else "FAIL ") + text + "   [%.1fs]" % (time.process_time() - T0), flush=True)
def around(n, c):
    i, j = c; return (((i+1) % n, j), ((i-1) % n, j), (i, (j+1) % n), (i, (j-1) % n))
def is_snake(n, path, ring):
    path = [tuple(c) for c in path]; at = {c: k for k, c in enumerate(path)}; m = len(path)
    if len(at) != m or any(not (0 <= i < n and 0 <= j < n) for i, j in path): return False
    for k, c in enumerate(path):
        touching = {at[x] for x in around(n, c) if x in at}
        want = {k-1, k+1} if not ring else {(k-1) % m, (k+1) % m}
        if touching != {w for w in want if 0 <= w < m}: return False
    return True

# ---------------------------------------------------------------- 5: exhaustive search with a waste budget
def longest_possible(n, B, ring):
    """Is there a snake whose waste (touching pairs of empty cells) is <= B?  Returns the least waste, or None if there is none.
    Rows are added one at a time.  Between two rows we remember O (snake cells of the last row), D (those that continue
    downwards), the number of snake ends used, and which open strands belong together.  By the cycle lemma we may choose the
    first row so that after i rows the waste is at most i*B/n; that is what keeps the search small."""
    N = range(n); full = (1 << n) - 1
    left = [((x << 1) | (x >> (n-1))) & full for x in range(full+1)]
    right = [((x >> 1) | (x << (n-1))) & full for x in range(full+1)]
    ones = [bin(x).count("1") for x in range(full+1)]
    gapw = [ones[(full ^ x) & left[full ^ x]] for x in range(full+1)]
    maxe = 0 if ring else 2; table = {}
    def nxt(O, D):                      # all next rows, cheapest first: (cost, row, must go down, goes down unless it is an end)
        r = table.get((O, D))
        if r is None:
            r = []; E = full & ~O; M = E
            while True:
                O2 = D | (E & ~M); c = ones[M] + gapw[O2]
                if c <= B and O2 != full:
                    a, b = left[O2], right[O2]
                    if not O2 & a & b & D:
                        one = O2 & (a ^ b); zero = O2 & ~a & ~b; must = zero & ~D
                        if ones[must] <= maxe: r.append((c, O2, must, (one & ~D) | (zero & D)))
                if M == 0: break
                M = (M-1) & E
            r.sort(); table[(O, D)] = r
        return r
    def downs(must, may, e):            # choose which cells are snake ends; the others go down (never two side by side)
        e += ones[must]
        if e > maxe: return
        b = must | may
        if not b & left[b]: yield b, e
        if e < maxe:
            cs = [1 << j for j in N if may >> j & 1]
            for i, q in enumerate(cs):
                b1 = b & ~q
                if not b1 & left[b1]: yield b1, e+1
                if e+1 < maxe:
                    for q2 in cs[i+1:]:
                        b2 = b1 & ~q2
                        if not b2 & left[b2]: yield b2, e+2
    mirror = lambda x: int(format(x, "0%db" % n)[::-1], 2)
    starts = []
    for O in range(full+1):
        a = O; ok = True
        for _ in N:
            if a < O: ok = False; break
            a = left[a]
        if not ok: continue
        allow = O & ~(left[O] & right[O]); D = allow
        while True:
            if not D & left[D] and ones[O & ~left[O] & ~right[O] & ~D] <= maxe:
                best = True
                for x, y in ((O, D), (mirror(O), mirror(D))):
                    for _ in N:
                        if (x, y) < (O, D): best = False; break
                        x, y = left[x], left[y]
                    if not best: break
                if best and any(n*c <= B for c, *_ in nxt(O, D)[:1]): starts.append((O, D))
            if D == 0: break
            D = (D-1) & allow
    answer = None
    for O0, D0 in starts:
        layers = [{(O0, D0, 0): 0}]     # first pass: forget which strands belong together
        for i in range(1, n+1):
            new = {}; lim = i*B//n
            for (O, D, e), f in layers[-1].items():
                for c, O2, must, may in nxt(O, D):
                    if f+c > lim: break
                    if i == n and O2 != O0: continue
                    if i == n-1 and (O2 & O0) & ~(must | may): continue
                    for D2, e2 in downs(must, may, e):
                        if i == n and (D2 != D0 or e2 != maxe): continue
                        if i == n-1 and D2 != O2 & O0: continue
                        k = (O2, D2, e2)
                        if new.get(k, 999) > f+c: new[k] = f+c
            layers.append(new)
            if not new: break
        if len(layers) < n+1 or not layers[n]: continue
        back = [None]*(n+1); back[n] = {(O0, D0, maxe): 0}
        for i in range(n-1, -1, -1):
            b = {}; nb = back[i+1]
            for (O, D, e), f in layers[i].items():
                r = 999
                for c, O2, must, may in nxt(O, D):
                    if f+c > B: break
                    for D2, e2 in downs(must, may, e):
                        q = nb.get((O2, D2, e2))
                        if q is not None and q+c < r: r = q+c
                if f+r <= B: b[(O, D, e)] = r
            back[i] = b
        if not back[0]: continue
        cols0 = [c for c in N if D0 >> c & 1]   # second pass: follow the strands
        cur = {((O0, D0, 0), tuple(("t", c) for c in cols0), ()): 0}
        for i in range(1, n+1):
            new = {}; lim = i*B//n; nb = back[i]
            for ((O, D, e), lab, cut), x in cur.items():
                for c, O2, must, may in nxt(O, D):
                    if x+c > lim: break
                    for D2, e2 in downs(must, may, e):
                        q = nb.get((O2, D2, e2))
                        if q is None or x+c+q > B: continue
                        res = thread(n, D, O2, D2, lab, cut, ring)
                        if res is None: continue
                        k = ((O2, D2, e2),)+res
                        if new.get(k, 999) > x+c: new[k] = x+c
            cur = new
            if not cur: break
        for (_, lab, cut), x in cur.items():
            if single(lab, cut, cols0, ring) and (answer is None or x < answer): answer = x
    return answer
def thread(n, D, O2, D2, lab, cut, ring):
    """Carry the strands through one row.  Labels: ("t",c) = joined to the strand entering at the cut in column c,
    "E" = joined to a snake end, a number = joined to the other open strand with the same number."""
    if cut == "done": return ((), "done") if O2 == 0 else None
    L = dict(zip([c for c in range(n) if D >> c & 1], lab)); cut = dict(cut); done = 0; new = {}; fresh = 100; runs = []
    for c in range(n):
        if O2 >> c & 1 and not O2 >> ((c-1) % n) & 1:
            l = c
            while O2 >> ((l+1) % n) & 1: l = (l+1) % n
            runs.append((c, l))
    def rename(a, b):
        for d in (L, new):
            for q in d:
                if d[q] == a: d[q] = b
    for c, l in runs:
        ends = []
        if c == l:
            if D >> c & 1: ends.append(("u", c))
            if D2 >> c & 1: ends.append(("d", c))
        else:
            for q in (c, l): ends.append(("u", q) if D >> q & 1 else ("d", q) if D2 >> q & 1 else ("E", None))
        while len(ends) < 2: ends.append(("E", None))
        labels = [L.pop(q) if t == "u" else "E" if t == "E" else None for t, q in ends]
        dn = [q for t, q in ends if t == "d"]
        if len(dn) == 2: fresh += 1; new[dn[0]] = new[dn[1]] = fresh
        elif len(dn) == 1: new[dn[0]] = [x for x in labels if x is not None][0]
        else:
            a, b = labels
            if a == b and a != "E":
                if not ring: return None
                done += 1; continue
            if a == "E" and b == "E": done += 1; continue
            if isinstance(a, int): rename(a, b)
            elif isinstance(b, int): rename(b, a)
            else:
                if a == "E": a, b = b, a
                cut[a[1]] = b if b == "E" else b[1]
                if b != "E": cut[b[1]] = a[1]
    if done: return None if done > 1 or D2 or cut or new else ((), "done")
    names = {}; out = []
    for c in sorted(new):
        x = new[c]; out.append(names.setdefault(x, len(names)) if isinstance(x, int) else x)
    return tuple(out), tuple(sorted(cut.items()))
def single(lab, cut, cols, ring):
    """Glue the last row to the first.  Is the result exactly one snake?"""
    if not cols: return cut == "done"
    if cut == "done": return False
    link = {}; pos = {}
    for c, x in zip(cols, lab):
        if isinstance(x, int):
            if x in pos: link[("b", c)] = ("b", pos[x]); link[("b", pos[x])] = ("b", c)
            else: pos[x] = c
        elif x == "E": link[("b", c)] = "E"
        else: link[("b", c)] = ("t", x[1]); link[("t", x[1])] = ("b", c)
    for c, x in cut: link[("t", c)] = "E" if x == "E" else ("t", x)
    p = ("b", cols[0]) if ring else [q for q in link if link[q] == "E"][0]; s = p; cnt = 0
    while True:
        cnt += 2; p = link[("t" if p[0] == "b" else "b", p[1])]
        if p == "E" or p == s: return cnt == 2*len(cols)

# ---------------------------------------------------------------- 2: brute force
def brute(n):
    cells = [(i, j) for i in range(n) for j in range(n)]; A = {c: around(n, c) for c in cells}
    best = [1, 0]; rings = {}; ways = {}
    path = [(0, 0)]; S = {(0, 0)}
    def go():
        m = len(path); ways[m] = ways.get(m, 0)+1; best[0] = max(best[0], m)
        for x in A[path[-1]]:
            if x in S: continue
            t = [y for y in A[x] if y in S]
            if len(t) == 1: path.append(x); S.add(x); go(); S.remove(x); path.pop()
            elif len(t) == 2 and m >= 3 and path[0] in t: rings[m+1] = rings.get(m+1, 0)+1
    go(); best[1] = max(rings)
    count_open = ways[best[0]]*n*n//2                                    # every start cell, both directions
    total_rings = sum(v*n*n//(2*m) if v*n*n % (2*m) == 0 else -10**9 for m, v in rings.items())
    return best[0], best[1], count_open, rings[best[1]]*n*n//(2*best[1]), total_rings

def rule(n): return {(i, j) for i in range(n) for j in range(n) if (j-2*i) % n % 3}
def trace(n, S):
    c = min(S); path = [c]; prev = None
    while True:
        nx = [x for x in around(n, c) if x in S and x != prev]
        if not nx: return path
        prev, c = c, nx[0]
        if c == path[0] or len(path) > len(S): return path
        path.append(c)
def row_facts(n, cells_in_row):                                          # lone cells, extra length beyond 2, wasted pairs
    r = cells_in_row; runs = []
    for j in range(n):
        if r[j] and not r[j-1]:
            l = 0
            while r[(j+l) % n]: l += 1
            runs.append(l)
    return runs.count(1), sum(l-2 for l in runs if l > 1), sum(1 for j in range(n) if not r[j] and not r[(j+1) % n])

if __name__ == "__main__":
    data = json.load(open(os.path.join(HERE, "data.json"))); table = {r["n"]: r for r in data["table"]}
    # 1
    for kind in ("open", "closed"):
        ok = all(is_snake(int(n), p, kind == "closed") and len(p) == table[int(n)][kind] for n, p in data["snakes"][kind].items())
        report(ok, "%s snakes from data.json are genuine: %s" % (kind, " ".join("%s:%d" % (n, len(p)) for n, p in data["snakes"][kind].items())))
    r77 = data["snakes"]["closed"]["11"]
    report(is_snake(11, r77, True) and len(r77) == 77, "a ring of 77 cells exists on the 11 x 11 doughnut (OEIS A357358 listed 73)")
    # 2
    known_rings = {3: 15, 4: 224, 5: 1815, 6: 28716}                     # OEIS A297669, chordless cycles of the torus grid
    for n in (3, 4, 5, 6):
        o, c, no, nc, tot = brute(n); t = table[n]
        report((o, c, no, nc) == (t["open"], t["closed"], t["openCount"], t["closedCount"]) and tot == known_rings[n],
               "brute force n=%d: longest open %d (%d of them), longest ring %d (%d of them), %d rings in all as published" % (n, o, no, c, nc, tot))
    # 3
    sizes = range(5, 63, 3); ok = True
    for n in sizes:
        p = trace(n, rule(n)); ok &= len(p) == len(rule(n)) == n*(2*n-1)//3 and is_snake(n, p, True) and is_snake(n, p[:-1], False)
    report(ok, "the rule 'empty when (j-2i) mod n is a multiple of 3' gives one ring of n(2n-1)/3 cells for n = 5, 8, ..., %d" % sizes[-1])
    # 4
    ok = True
    for n in (5, 8, 11, 14):
        for x in range(2**n - 1):
            a, b, h = row_facts(n, [x >> j & 1 for j in range(n)]); ok &= 2*a+b+h >= 2 and (n-(b+h-a)) % 3 == 0
    report(ok, "proof step 2 holds for every possible row (n = 5, 8, 11, 14)")
    ok = True
    for kind in ("open", "closed"):
        for n, p in data["snakes"][kind].items():
            n = int(n); S = {tuple(c) for c in p}
            if len(S) == n*n: continue
            R = [row_facts(n, [(i, j) in S for j in range(n)]) for i in range(n)]
            C = [row_facts(n, [(i, j) in S for i in range(n)]) for j in range(n)]
            lone, extra, wh = map(sum, zip(*R)); clone, cextra, wv = map(sum, zip(*C))
            ends = [p[0], p[-1]] if kind == "open" else []
            eh = sum(1 for (i, j) in ends if (i, (j+1) % n) in S or (i, (j-1) % n) in S); ev = len(ends)-eh
            ok &= 3*len(S) == 2*n*n-(kind == "open")-(wh+wv) and lone == cextra+ev and clone == extra+eh and 2*wh >= 2*extra+eh and 2*wv >= 2*cextra+ev
    report(ok, "proof steps 1, 3, 4 (waste identity, long runs cost waste, lone cells) hold on every stored snake")
    ok = all(table[n]["closed"] == n*(2*n-1)//3 and table[n]["open"] == n*(2*n-1)//3-1 for n in table if n % 3 == 2)
    report(ok, "table agrees with the theorem for n = 5, 8, 11, 14, 17, 20, 23")
    # 5
    todo = [(n, r) for n in range(3, 13) for r in (False, True)]+[(13, True), (14, True), (14, False)]
    if "--full" in sys.argv: todo += [(15, True), (15, False), (13, False)]
    for n, ring in todo:
        k = table[n]["closed" if ring else "open"]; W = 2*n*n-(0 if ring else 1)-3*k
        w = longest_possible(n, W-3, ring) if W >= 3 else None
        # tiny boards: a full straight row (n cells) is the only ring the search skips, and it is never the longest
        report(w is None and k >= n, "n=%d: no %s has more than %d cells (exhaustive)" % (n, "ring" if ring else "open snake", k))
    print("ALL CHECKS PASSED" if not bad else "%d CHECK(S) FAILED" % bad); sys.exit(bad > 0)
