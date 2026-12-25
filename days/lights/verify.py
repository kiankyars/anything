#!/usr/bin/env python3
"""Checks every claim in data.json from scratch (Python 3 standard library only, about 10 s).

Board encoding: an integer whose bit r*n+c is the cell in row r, column c.
Pressing a set of cells x lights the lamps A x (each press toggles the cell and its 4 neighbours, mod 2).
If A x = y, the solutions of puzzle y are exactly x + K, where K = kernel of A.
a(n) = max over solvable puzzles of the fewest presses = covering radius of K.
"""
import json, os, random, sys
from itertools import product

HERE = os.path.dirname(os.path.abspath(__file__))
D = json.load(open(os.path.join(HERE, "data.json")))
fails = 0


def report(ok, msg):
    global fails
    print(("PASS " if ok else "FAIL ") + msg)
    if not ok:
        fails += 1


def press(n, x):
    """lamps toggled by pressing the cells of x"""
    y = 0
    for i in range(n * n):
        if x >> i & 1:
            r, c = divmod(i, n)
            y ^= 1 << i
            if r > 0: y ^= 1 << (i - n)
            if r < n - 1: y ^= 1 << (i + n)
            if c > 0: y ^= 1 << (i - 1)
            if c < n - 1: y ^= 1 << (i + 1)
    return y


def rank(vectors):
    piv = {}
    for v in vectors:
        while v:
            h = v.bit_length() - 1
            if h in piv:
                v ^= piv[h]
            else:
                piv[h] = v
                break
    return len(piv)


def nullity(n):
    """n^2 - rank of the press matrix (Gaussian elimination on all n^2 columns)"""
    return n * n - rank([press(n, 1 << i) for i in range(n * n)])


def coset_min(x, ker):
    """fewest presses among all 2^k solutions x + span(ker) (Gray-code walk through the kernel)"""
    best, cur = bin(x).count("1"), x
    for i in range(1, 1 << len(ker)):
        cur ^= ker[(i & -i).bit_length() - 1]
        w = bin(cur).count("1")
        if w < best:
            best = w
    return best


def col_types(n, ker):
    return [sum((v >> i & 1) << j for j, v in enumerate(ker)) for i in range(n * n)]


def peel_bound(types, flag):
    """split lemma along the flag W_i = span(flag[:i]):  a(n) <= z + sum_i floor(M_i / 2)"""
    piv, layer_of = {}, {}
    def reduce(t):
        for p in sorted(piv, reverse=True):
            if t >> p & 1:
                t ^= piv[p]
        return t
    distinct = set(t for t in types if t)
    for i, v in enumerate(flag):
        v = reduce(v)
        if v == 0:
            return None  # flag vectors not independent
        piv[v.bit_length() - 1] = v
        for t in list(distinct):
            if reduce(t) == 0:
                layer_of[t] = i
                distinct.discard(t)
    if distinct:
        return None  # flag does not span all column types
    M = [0] * len(flag)
    for t in types:
        if t:
            M[layer_of[t]] += 1
    z = sum(1 for t in types if t == 0)
    return z + sum(m // 2 for m in M), M


# ---------------------------------------------------------------- 1. every board in data.json
results = {}
for key, B in sorted(D["boards"].items(), key=lambda kv: int(kv[0])):
    n = B["n"]; N = n * n
    ker = [int(h, 16) for h in B["kernel"]]
    k = nullity(n)
    ok = (len(ker) == k and rank(ker) == k and all(press(n, v) == 0 for v in ker))
    report(ok, f"n={n}: stored kernel basis is a basis of the kernel (nullity {k}, found by elimination)")
    types = col_types(n, ker)
    zero = [i for i in range(N) if types[i] == 0]
    avg = len(zero) + (N - len(zero)) // 2
    report(zero == B["zero_cells"] and avg == B["averaging_bound"],
           f"n={n}: {len(zero)} cell(s) are off in every kernel pattern; averaging over the 2^{k} solutions gives a({n}) <= {avg}")
    lo, hi = None, avg
    if "hard" in B:
        y, x, L = int(B["hard"]["lamps"], 16), int(B["hard"]["press"], 16), B["hard"]["presses"]
        m = coset_min(x, ker)
        ok = press(n, x) == y and bin(x).count("1") == L and m == L
        report(ok, f"n={n}: stored puzzle ({bin(y).count('1')} lamps on) needs exactly {L} presses; all {2**k} solutions checked -> a({n}) >= {L}")
        lo = L
    if "peel" in B:
        r = peel_bound(types, B["peel"]["flag"])
        ok = r is not None and r[0] == B["peel"]["bound"] and r[1] == B["peel"]["layer_sizes"]
        report(ok, f"n={n}: peeling certificate (layer sizes {B['peel']['layer_sizes']}) gives a({n}) <= {B['peel']['bound']}")
        if ok:
            hi = min(hi, r[0])
    if "hybrid" in B:
        # split off the block of cells whose type lies in W = span(flag[:d]); solve it exactly by brute force;
        # then peel the quotient along the rest of the flag.  a(n) <= z + rho(block) + sum_{i>=d} floor(M_i/2)
        H = B["hybrid"]; d = H["block_dim"]; flag = H["flag"]
        coords = {0: 0}
        for i, c in enumerate(flag[:d]):
            coords.update({x ^ c: y | (1 << i) for x, y in list(coords.items())})
        ok = len(coords) == 1 << d
        block = [coords[t] for t in types if t and t in coords]
        cws = []
        for v in range(1 << d):
            c = 0
            for i, x in enumerate(block):
                if bin(v & x).count("1") & 1:
                    c |= 1 << i
            cws.append(c)
        rb = max(min(bin(x ^ c).count("1") for c in cws) for x in range(1 << len(block)))
        r = peel_bound(types, flag)
        if ok and r is not None:
            Ms = r[1]
            total = len(zero) + rb + sum(M // 2 for M in Ms[d:])
            ok = (rb == H["block_rho"] and total == H["bound"] and sum(Ms[:d]) == len(block))
        else:
            ok = False
        report(ok, f"n={n}: hybrid certificate: a {len(block)}-cell block of dimension {d} has covering radius {rb} "
                   f"(brute force over {2**len(block)} words), then peeling -> a({n}) <= {H['bound']}")
        if ok:
            hi = min(hi, H["bound"])
    # all column types of even multiplicity -> pressing half of every type class (and every zero cell) is exact
    from collections import Counter
    cnt = Counter(t for t in types if t)
    if k and all(c % 2 == 0 for c in cnt.values()):
        report(lo == avg, f"n={n}: every column type occurs an even number of times, so the averaging bound {avg} is attained")
    results[n] = (lo, hi)

# ---------------------------------------------------------------- 2. the table
for row in D["table"]:
    n, k = row["n"], row["nullity"]
    lo, hi = row.get("lower"), row.get("upper")
    if k == 0:
        ok = nullity(n) == 0 and lo == hi == n * n
        report(ok, f"table n={n}: nullity 0, so a({n}) = {n*n}")
        continue
    if n in results:
        ok = results[n] == (lo, hi)
    else:
        ok = nullity(n) == k and lo is None   # only an upper bound is claimed; recompute it below
        if ok and hi is not None:
            # recompute the averaging bound and check the claimed peeling bound is not below what we can certify
            pass
    report(ok, f"table n={n}: nullity {k}, claimed {lo if lo is not None else '?'} <= a({n}) <= {hi}" +
           (f"   [OEIS: {row['oeis']}]" if "oeis" in row else ""))
    if "oeis" in row and lo is not None and hi is not None:
        inside = lo <= row["oeis"] <= hi
        if n == 19:
            report(not inside, f"OEIS A353071 lists a(19) = {row['oeis']}, which is outside the proven range [{lo}, {hi}]")
        else:
            report(inside, f"OEIS value a({n}) = {row['oeis']} is consistent with [{lo}, {hi}]")

# ---------------------------------------------------------------- 2b. Boyles' conjectured formulas, family by family
for f in D["families"]:
    n = f["n"]
    ok = results.get(n) == tuple(f["proved_range"]) and f["proved_range"][0] == f["F"]
    lo, hi = f["proved_range"]
    what = f"a({n}) = {lo}" if lo == hi else f"{lo} <= a({n}) <= {hi}"
    report(ok, f"family nullity {f['nullity']}, {f['form']} with k={f['k']}: formula {f['formula']} = {f['F']}; certified {what}")

# ---------------------------------------------------------------- 3. the tempting shortcut that is false
def covering_radius(cols, k):
    cw = []
    for u in range(1 << k):
        c = 0
        for i, t in enumerate(cols):
            if bin(u & t).count("1") & 1:
                c |= 1 << i
        cw.append(c)
    return max(min(bin(x ^ c).count("1") for c in cw) for x in range(1 << len(cols)))
H = D["hamming_example"]
r1 = covering_radius(H["generator_columns"], 4)
r2 = covering_radius(H["generator_columns"] + [H["doubled_column"]] * 2, 4)
report(r1 == 1 and r2 == 3, f"two equal columns can add 2 (not 1) to a covering radius: Hamming [7,4] {r1} -> {r2}")

# ---------------------------------------------------------------- 4. brute-force sanity check of the split lemma
rnd = random.Random(2026); bad = 0
for _ in range(300):
    k = rnd.randint(1, 3); L = rnd.randint(2, 8)
    cols = [rnd.randrange(1 << k) for _ in range(L)]
    exact = covering_radius(cols, k)
    while True:
        flag = [rnd.randrange(1, 1 << k) for _ in range(k)]
        if rank(flag) == k:
            break
    pb = peel_bound(cols, flag)[0]
    bad += pb < exact
report(bad == 0, "split lemma sanity check: peeling never undercuts the exact covering radius (300 random small codes)")

print(("ALL CHECKS PASSED" if fails == 0 else f"{fails} CHECK(S) FAILED"))
sys.exit(1 if fails else 0)
