#!/usr/bin/env python3
"""verify.py -- checks for "The Star on the tree" (magic stars with n points).  Python 3 standard library only.

A normal magic star {n/2}: outer points P[0..n-1], inner points Q[0..n-1], numbers 1..2n once each, and for every i
(indices mod n) the line  P[i], P[i+2], Q[i], Q[i+1]  adds up to 4n+2.  Two stars are the same if one is a rotation or
mirror image of the other.
"""
import json, os, random, sys, time
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
D = json.load(open(os.path.join(HERE, "data.json")))
OK = True
T0 = time.process_time()

def report(good, text):
    global OK
    OK = OK and bool(good)
    print(("PASS " if good else "FAIL ") + text + "   [%.0f s]" % (time.process_time() - T0), flush=True)

# ------------------------------------------------------------------ 1. the example stars really are magic
def is_magic(n, P, Q):
    M = 4 * n + 2
    return (len(P) == len(Q) == n and sorted(P + Q) == list(range(1, 2 * n + 1))
            and all(P[i] + P[(i + 2) % n] + Q[i] + Q[(i + 1) % n] == M for i in range(n)))

def canon(n, P, Q):
    """smallest of the 2n rotated / reflected copies"""
    best = None
    for r in range(n):
        A = tuple(P[(i + r) % n] for i in range(n)) + tuple(Q[(i + r) % n] for i in range(n))
        B = tuple(P[(r - i) % n] for i in range(n)) + tuple(Q[(r - i - 1) % n] for i in range(n))
        for X in (A, B):
            if best is None or X < best:
                best = X
    return best

bad = [(s["n"], j) for s in D["stars"] for j, (P, Q) in enumerate(s["examples"]) if not is_magic(s["n"], P, Q)]
num = sum(len(s["examples"]) for s in D["stars"])
dis = all(len({canon(s["n"], P, Q) for P, Q in s["examples"]}) == len(s["examples"]) for s in D["stars"])
report(not bad and dis, "all %d example stars (n = %d..%d) are magic and pairwise different"
       % (num, D["stars"][0]["n"], D["stars"][-1]["n"]))

# ------------------------------------------------------------------ the little puzzles have exactly one answer
def answers(n, clues, limit=2):
    """how many ways to finish a star with a few numbers given (stops at limit): always work on the fullest line"""
    N, M, val = 2 * n, 4 * n + 2, [0] * (2 * n)
    for place, x in clues.items():
        val[int(place[1:]) + (n if place[0] == "Q" else 0)] = x
    lines = [(i, (i + 2) % n, n + i, n + (i + 1) % n) for i in range(n)]
    free = set(range(1, N + 1)) - set(val)
    def go():
        best = None
        for l in lines:
            empty = [c for c in l if not val[c]]
            rest = M - sum(val[c] for c in l)
            if not empty:
                if rest:
                    return 0
            elif best is None or len(empty) < len(best[0]):
                best = empty, rest
        if best is None:
            return 1
        empty, rest = best
        t = 0
        for x in ([rest] if len(empty) == 1 else sorted(free)):
            if x in free:
                free.discard(x)
                val[empty[0]] = x
                t += go()
                val[empty[0]] = 0
                free.add(x)
                if t >= limit:
                    break
        return t
    return go()

good = all(is_magic(z["n"], z["P"], z["Q"]) and all(z[a[0]][int(a[1:])] == x for a, x in z["clues"].items())
           and answers(z["n"], z["clues"]) == 1 for z in D["puzzles"])
report(good, "all %d puzzles have exactly one answer, the one given" % len(D["puzzles"]))

# ------------------------------------------------------------------ 2. recount the small stars from scratch, two ways
def brute(n):
    """plain search: every star has its 1 at an outer or an inner point; put it at P[0] or Q[0] (each class seen twice)"""
    N, M = 2 * n, 4 * n + 2
    P, Q = [0] * (n + 2), [0] * (n + 2)
    def go(i, av):
        c = M - P[i] - Q[i]
        if i == n - 2:
            q = c - P[0]
            return int(q in av and P[n - 1] + P[1] + q + Q[0] == M)
        t = 0
        for q in av:
            p = c - q
            if p != q and p in av:
                Q[i + 1], P[i + 2] = q, p
                t += go(i + 1, av - {p, q})
        return t
    total = 0
    for outer in (True, False):
        for x in range(2, N + 1):
            for y in range(2, N + 1):
                if x != y:
                    P[0], P[1], Q[0] = (1, x, y) if outer else (x, y, 1)
                    total += go(0, frozenset(range(2, N + 1)) - {x, y})
    assert total % 2 == 0
    return total // 2

def arcs(n, L, k, K, outer_ok, want_v=None, want_b=None):
    """all arcs of L consecutive lines that start at the outer point P[0] = k and end at the outer point b = P[L+1].
    returns {(b, v, set of numbers used without k and b): weight},  v = P[1] + Q[0];  weight 2 if K is at an inner point"""
    N, M = 2 * n, 4 * n + 2
    out = defaultdict(int)
    full = (1 << (N + 1)) - 2
    bits = [1 << x for x in range(N + 1)]
    def go(left, av, p0, p1, q0, used, w, v):
        c = M - p0 - q0
        lo, hi = max(1, c - N), min(N, c - 1)
        if left == 1:
            if want_b is not None:
                rng = (c - want_b,) if lo <= c - want_b <= hi else ()
            else:
                rng = range(lo, hi + 1)
            for q in rng:
                p = c - q
                if p != q and av & bits[q] and av & bits[p] and p in outer_ok:
                    out[p, v, used | bits[q]] += 2 if q == K else w
            return
        for q in range(lo, hi + 1):
            if av & bits[q]:
                p = c - q
                if p != q and p != want_b and av & bits[p] and p in outer_ok:
                    go(left - 1, av ^ bits[q] ^ bits[p], p1, p, q, used | bits[q] | bits[p], 2 if q == K else w, v)
    av = full & ~bits[k]
    for p1 in outer_ok:
        if p1 != k and p1 != want_b:
            for q0 in range(1, N + 1):
                if q0 != p1 and q0 != k and q0 != want_b and (want_v is None or p1 + q0 == want_v):
                    go(L, av ^ bits[p1] ^ bits[q0], k, p1, q0, bits[p1] | bits[q0], 2 if q0 == K else 1, p1 + q0)
    return out

def join(n, A, B, k):
    """sum over fitting pairs of arcs (same b, v + v' = 4n+2, complementary sets) of the product of the weights"""
    full, M, t = (1 << (2 * n + 1)) - 2 - (1 << k), 4 * n + 2, 0
    for (b, v, s), w in A.items():
        t += w * B.get((b, M - v, full ^ (1 << b) ^ s), 0)
    return t

def meet(n):
    """meet in the middle, stage by stage: k = the most extreme number that sits at an outer point"""
    LA = (n - 2) // 2
    LB = n - 2 - LA
    total = 0
    for k in range(1, n // 2 + 2):
        outer_ok = set(range(k, 2 * n + 2 - k))
        A = arcs(n, LA, k, 2 * n + 1 - k, outer_ok)
        B = A if LB == LA else arcs(n, LB, k, 2 * n + 1 - k, outer_ok)
        total += join(n, A, B, k)
    assert total % 2 == 0
    return total // 2

known = {int(a): b for a, b in D["counts"].items()}
for n in (5, 6, 7, 8):
    t = brute(n)
    report(t == known[n], "plain search            a(%d) = %d" % (n, t))
for n in (7, 8, 9, 10, 11):
    t = meet(n)
    report(t == known[n], "meet in the middle      a(%d) = %d" % (n, t))

def calm(n):
    """plain search for the stars whose tips hold exactly the n middle numbers (n even).  Then two neighbouring inner points
    are never both small or both large (the line would be too light or too heavy), so of the two directions around the star
    exactly one has a small number at Q[0]: that is the one counted here, with the smallest tip at P[0]."""
    M, k = 4 * n + 2, n // 2 + 1
    P, Q = [0] * (n + 2), [0] * (n + 2)
    small, large = range(1, k), range(2 * n + 1 - n // 2, 2 * n + 1)
    P[0] = k
    def go(i, tips, free):
        c = M - P[i] - Q[i]
        if i == n - 2:
            q = c - k
            return int(0 < q <= 2 * n and free >> q & 1 and P[n - 1] + P[1] + q + Q[0] == M)
        t = 0
        for q in (small if i & 1 else large):
            p = c - q
            if p > 0 and free >> q & 1 and tips >> p & 1:
                Q[i + 1], P[i + 2] = q, p
                t += go(i + 1, tips ^ (1 << p), free ^ (1 << q))
        return t
    tips = sum(1 << x for x in range(k + 1, k + n))
    free = sum(1 << x for x in small) | sum(1 << x for x in large)
    t = 0
    for x in range(k + 1, k + n):
        for y in small:
            P[1], Q[0] = x, y
            t += go(0, tips ^ (1 << x), free ^ (1 << y))
    return t

C = D["calm_stars"]
got = {str(n): calm(n) for n in (6, 8, 10, 12, 14, 16)}
report(got == C["counts_for_even_n"] and got["16"] == C["count"] and
       all(is_magic(16, P, Q) and sorted(P) == list(range(9, 25)) for P, Q in C["examples"]),
       "plain search: stars with exactly the middle numbers on the tips, n = 6, 8, ..., 16: %s" % list(got.values()))

# odd n: an odd ring cannot alternate small, large, small, large, ... so two small or two large numbers are neighbours.  With the
# tips holding (n+1)/2 .. (3n-1)/2 their line is always too light or too heavy (the other "middle" is the mirror image x -> 2n+1-x).
report(all(2 * ((n - 1) // 2) - 1 + 2 * ((3 * n - 1) // 2) - 1 < 4 * n + 2 < 2 * ((3 * n + 1) // 2) + 1 + 2 * ((n + 1) // 2) + 1
           for n in range(5, 1000, 2)), "odd n: the middle numbers can never fill the tips (two like neighbours give a wrong sum)")

# ------------------------------------------------------------------ 3. recompute pieces of the big runs, star by star
def piece(n, k, b, v, LV, LH):
    """stars of stage k with P0 = k, far tip b, and v = P1+Q0 on the arc of LV lines, so 4n+2-v on the arc of LH lines.
    Written separately from arcs(): the last two lines are solved together, the lighter list is stored, the other looked up."""
    N, M, K = 2 * n, 4 * n + 2, 2 * n + 1 - k
    rest = ((1 << (N + 1)) - 2) & ~(1 << k) & ~(1 << b)
    tips = sum(1 << x for x in range(k, K + 1))
    def walk(lines, start, leaf):
        def go(left, av, p0, p1, q0, w):                       # av: numbers still free
            c = M - p0 - q0
            if left > 2:
                for q in range(max(1, c - N), min(N, c - 1) + 1):
                    if av >> q & 1:
                        p = c - q
                        if p != q and av & tips & (1 << p):
                            go(left - 1, av ^ (1 << q) ^ (1 << p), p1, p, q, 2 if q == K else w)
                return
            d = M - p1 - b                                     # q + p = c and q + r = d finish the arc at the tip b
            if c != d:
                for q in range(max(1, c - N, d - N), min(N, c - 1, d - 1) + 1):
                    if av >> q & 1:
                        p, r = c - q, d - q
                        if p != q and r != q and av & tips & (1 << p) and av & (1 << r):
                            leaf(av ^ (1 << q) ^ (1 << p) ^ (1 << r), 2 if q == K or r == K else w)
        for q0 in range(max(1, start - N), min(N, start - 1) + 1):
            p1 = start - q0
            if p1 != q0 and rest >> q0 & 1 and rest & tips & (1 << p1):
                go(lines, rest ^ (1 << q0) ^ (1 << p1), k, p1, q0, 2 if q0 == K else 1)
    light, total = {}, 0
    def keep(av, w):
        light[rest ^ av] = light.get(rest ^ av, 0) + w         # the numbers this arc used
    def look(av, w):
        nonlocal total
        total += w * light.get(av, 0)                          # the numbers this arc left over
    walk(LV, v, keep)
    walk(LH, M - v, look)
    return total

for c in D["cells"]:
    n, k, b = c["n"], c["k"], c["b"]
    LA = (n - 2) // 2
    LB = n - 2 - LA
    LV, LH = (LB, LA) if c["dir"] else (LA, LB)
    t = sum(piece(n, k, b, v, LV, LH) for v in range(c["v_from"], c["v_to"] + 1))
    report(t == c["value"], "piece of the n = %d run (P0 = %d, far tip = %d, light pair = %d..%d) recounted: %d"
           % (n, k, b, c["v_from"], c["v_to"], t))

# ------------------------------------------------------------------ 4. the big totals add up, and all ways agree
def twice_count(st):
    return sum(2 * r["S"] + r["H"] for r in st)              # twice the number of stars counted in these stages

for run in D["runs"]:
    st = run["stages"]
    pieces = all(r["S"] == sum(x[0] for x in r["by_b"].values()) and r["H"] == sum(x[1] for x in r["by_b"].values()) for r in st)
    report(pieces and twice_count(st) == 2 * known[run["n"]] and len(st) == run["n"] // 2 + 1,
           "n = %d, %s: %d pieces in %d stages add up to %d" % (run["n"], run["name"], sum(len(r["by_b"]) for r in st), len(st),
                                                               twice_count(st) // 2))
for n in sorted({run["n"] for run in D["runs"]}):            # after every second stage both orders have dealt with the same numbers
    a, b = [run["stages"] for run in D["runs"] if run["n"] == n]
    parts = [(twice_count(a[i:i + 2]) // 2, twice_count(b[i:i + 2]) // 2) for i in range(0, len(a), 2)]
    report(all(x == y for x, y in parts), "n = %d, the two orders agree on every pair of stages: %s" % (n, [x for x, y in parts]))

third = D["third_count"]; st = third["stages"]              # the other program, cut at the other opposite tip
one = next(run["stages"] for run in D["runs"] if run["n"] == third["n"])
report(len(st) == len(one) and all(r["S"] == sum(x[0] for x in r["by_b"].values()) == q["S"] and r["H"] == sum(x[1] for x in r["by_b"].values()) == q["H"]
                                   for r, q in zip(st, one)) and twice_count(st) == 2 * known[third["n"]],
       "n = %d, third count with %s: %d of %d pieces are other numbers, but every stage has the same sum, together %d" % (third["n"], third["program"],
           sum(r["by_b"][b] != q["by_b"][b] for r, q in zip(st, one) for b in r["by_b"]), sum(len(r["by_b"]) for r in st), twice_count(st) // 2))

# ------------------------------------------------------------------ 5. the twin star types {n/m} have the same count
def lines_of(n, m):
    """places: 0..n-1 are the tips, n..2n-1 the crossings next to them (n+i sits between tips i and i+1)"""
    return {frozenset((i, (i + m) % n, n + i, n + (i + m - 1) % n)) for i in range(n)}

def turns_and_flips(n):
    turns = [tuple((i + r) % n for i in range(n)) + tuple(n + (i + r) % n for i in range(n)) for r in range(n)]
    flips = [tuple((r - i) % n for i in range(n)) + tuple(n + (r - i - 1) % n for i in range(n)) for r in range(n)]
    return set(turns + flips)

for t in D["twins"]["list"]:
    n, m = t["n"], t["m"]
    move = [0] * (2 * n)                                     # place j of the star {n/2} -> place move[j] of the star {n/m}
    for j in range(n):
        for first, (kind, a, b) in ((0, t["P_goes_to"]), (n, t["Q_goes_to"])):
            move[first + j] = (n if kind == "V" else 0) + (a * j + b) % n
    good = sorted(move) == list(range(2 * n)) and {frozenset(move[c] for c in l) for l in lines_of(n, 2)} == lines_of(n, m)
    back = [move.index(c) for c in range(2 * n)] if good else []
    good = good and {tuple(move[g[back[c]]] for c in range(2 * n)) for g in turns_and_flips(n)} == turns_and_flips(n)
    good = good and all(sum((A + B)[c] for c in l) == 4 * n + 2 for A, B in t["examples"] for l in lines_of(n, m))
    report(good and t["count"] == known[n], "the places of {%d/2} can be moved to {%d/%d}: lines go to lines, turns and flips to turns "
           "and flips, so the counts are equal" % (n, n, m))

# ------------------------------------------------------------------ 6. an honest guess by dice: unbiased random estimate
def estimate(n, R, samples, rng):
    N, M = 2 * n, 4 * n + 2
    P, Q = [0] * (n + 2), [0] * (n + 2)
    def go(i, av):
        c = M - P[i] - Q[i]
        if i == n - 2:
            q = c - P[0]
            return int(0 < q <= N and av >> q & 1 and P[n - 1] + P[1] + q + Q[0] == M)
        t, m = 0, av
        while m:
            low = m & -m
            m ^= low
            q = low.bit_length() - 1
            p = c - q
            if 0 < p <= N and p != q and av >> p & 1:
                Q[i + 1], P[i + 2] = q, p
                t += go(i + 1, av ^ low ^ (1 << p))
        return t
    s = s2 = 0.0
    m = samples
    for _ in range(samples):
        x, y = rng.sample(range(2, N + 1), 2)
        outer = rng.random() < 0.5
        P[0], P[1], Q[0] = (1, x, y) if outer else (x, y, 1)
        av = ((1 << (N + 1)) - 2) & ~(2 | 1 << x | 1 << y)
        w = (N - 1.0) * (N - 2.0)
        for i in range(R):
            c = M - P[i] - Q[i]
            ch = [q for q in range(max(1, c - N), min(N, c - 1) + 1) if av >> q & 1 and c - q != q and av >> (c - q) & 1]
            if not ch:
                w = 0.0
                break
            w *= len(ch)
            q = rng.choice(ch)
            Q[i + 1], P[i + 2] = q, c - q
            av ^= (1 << q) | (1 << (c - q))
        z = w * go(R, av) if w else 0.0
        s += z
        s2 += z * z
    mean = s / m
    return mean, ((s2 / m - mean * mean) / m) ** 0.5

big = sorted(n for n in known if n >= 16)
for n in big:
    est, err = estimate(n, n - 8, 60000 // len(big), random.Random(2026))
    report(abs(est - known[n]) < 5 * err, "random estimate for n = %d: %.3g +- %.2g, exact count %d (off by %.1f standard errors)"
           % (n, est, err, known[n], (est - known[n]) / err))

print("ALL CHECKS PASSED" if OK else "SOME CHECK FAILED")
sys.exit(0 if OK else 1)
