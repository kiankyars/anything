#!/usr/bin/env python3
"""verify.py -- checks for "Twelve drummers drumming" (perfect quintuplet rhythmic tilings).

Standard library only.  One PASS/FAIL line per check; exit code 1 if anything fails.
"python3 verify.py long" also recounts T(9) and goes up to n=16 for "within one round" (about 3 more minutes of CPU time).
A perfect rhythmic tiling of the beats 1..k*n: n voices, each plays k evenly spaced beats a, a+d, ..., a+(k-1)d,
all tempos (spacings) d different, every beat played by exactly one voice.
"""
import json, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
FAILS = 0


def report(ok, msg):
    global FAILS
    print(("PASS " if ok else "FAIL ") + msg)
    if not ok:
        FAILS += 1


def is_tiling(k, n, voices):
    """voices = list of (d, a): beats a, a+d, ..., a+(k-1)d, all inside 1..k*n."""
    N = k * n
    hit = [0] * (N + 1)
    if len(voices) != n or len({d for d, a in voices}) != n:
        return False
    for d, a in voices:
        if d < 1:
            return False
        for j in range(k):
            x = a + j * d
            if x < 1 or x > N or hit[x]:
                return False
            hit[x] = 1
    return all(hit[1:])


def count_tilings(k, n, tempos, all_forced):
    """Count perfect tilings of 1..k*n whose tempos come from `tempos` (mirror images counted separately).
    Depth-first: fill the leftmost empty beat (its voice must START there) or the rightmost empty beat (its voice must
    END there), whichever has fewer options.  If all_forced, every tempo must be used, so we stop as soon as an unused
    tempo has no free place left.  Beats are bits 0..N-1 of the integer `free`."""
    N = k * n
    span = [(k - 1) * d for d in tempos]
    nodes = 0
    sols = 0

    def fits_mask(free, d):            # bit a set  <=>  beats a, a+d, ..., a+(k-1)d all free
        m = free
        for j in range(1, k):
            m &= free >> (j * d)
        return m

    def rec(free, unused, left):
        nonlocal nodes, sols
        nodes += 1
        if left == 0:
            if free == 0:
                sols += 1
            return
        if all_forced:
            for i in unused:
                if fits_mask(free, tempos[i]) == 0:
                    return
        lo = (free & -free).bit_length() - 1
        hi = free.bit_length() - 1
        optl, optr = [], []
        for i in unused:
            d = tempos[i]
            if lo + span[i] <= hi and (fits_mask(free, d) >> lo) & 1:
                optl.append((i, lo))
            a = hi - span[i]
            if a >= lo and (fits_mask(free, d) >> a) & 1:
                optr.append((i, a))
        for i, a in (optl if len(optl) <= len(optr) else optr):
            d = tempos[i]
            m = 0
            for j in range(k):
                m |= 1 << (a + j * d)
            rec(free & ~m, [t for t in unused if t != i], left - 1)

    rec((1 << N) - 1, list(range(len(tempos))), n)
    return sols, nodes


data = json.load(open(os.path.join(HERE, "data.json")))

# ---- 1. the counting lemma: L = floor((k n - 1)/(k - 1)) is exactly the n-th number that is not a multiple of k
ok = True
for k in range(2, 13):
    for n in range(1, 20001):
        L = (k * n - 1) // (k - 1)
        if L % k == 0 or L - L // k != n:
            ok = False
report(ok, "lemma: for k=2..12 and n=1..20000 the largest possible tempo L=floor((kn-1)/(k-1)) is the n-th non-multiple of k")

# ---- 2. consequences for k=5: multiples of 5 below L number floor((n-1)/4); u>=1 needs five of them, so n>=21
ok = all(((5 * n - 1) // 4) // 5 == (n - 1) // 4 for n in range(1, 20001))
ok &= all(((5 * n - 1) // 4) // 5 < 5 for n in range(2, 21)) and ((5 * 21 - 1) // 4) // 5 == 5
report(ok, "k=5: exactly floor((n-1)/4) multiples of 5 fit below L, fewer than 5 for n<=20, so u=0 and the tempo set is forced")

# ---- 3. the checker itself on published tilings (OEIS A261516 n=5 example, Ekhad, Pudwell and Zeilberger 60-beat quadruplets)
ex = data["examples"]
report(is_tiling(3, 5, [tuple(v) for v in ex["triplets_n5"]["voices"]]), "checker accepts the published 15-beat triplet tiling")
report(is_tiling(4, 15, [tuple(v) for v in ex["quadruplets_n15"]["voices"]]), "checker accepts the published 60-beat quadruplet tiling")
bad = [tuple(v) for v in ex["quadruplets_n15"]["voices"]]
bad[0] = (bad[0][0], bad[0][1] + 1)
report(not is_tiling(4, 15, bad), "checker rejects a corrupted copy of it")

# ---- 4. the search engine reproduces known counts (OEIS A261516: triplets)
t0 = time.time()
known = {2: 0, 3: 0, 4: 0, 5: 2, 6: 0, 7: 18, 8: 66, 9: 382}
got = {n: count_tilings(3, n, list(range(1, (3 * n - 1) // 2 + 1)), False)[0] for n in known}
report(got == known, "search reproduces A261516 (triplet tilings) for n=2..9: %s  [%.1fs]" % (got, time.time() - t0))

# ---- 5. no quintuplet tiling for small n, unrestricted tempo choice (does not use the lemma)
t0 = time.time()
res = {n: count_tilings(5, n, list(range(1, (5 * n - 1) // 4 + 1)), False) for n in range(2, 13)}
report(all(s == 0 for s, _ in res.values()), "no quintuplet tiling for n=2..12, any tempos (%d nodes) [%.1fs]" % (sum(v[1] for v in res.values()), time.time() - t0))

# ---- 6. no quintuplet tiling for n=2..20 with the forced tempo set (complete by checks 1-2 and the residue argument)
t0 = time.time()
tot = 0
ok = True
for n in range(2, 21):
    L = (5 * n - 1) // 4
    D = [d for d in range(1, L + 1) if d % 5]
    assert len(D) == n
    s, nodes = count_tilings(5, n, D, True)
    tot += nodes
    ok &= (s == 0)
report(ok, "no quintuplet tiling for n=2..20 (forced tempos, %d nodes) [%.1fs]" % (tot, time.time() - t0))

# ---- 7. the near miss shown in the toy is a genuine packing with the stated holes
nm = data["near_miss"]
k, n = 5, nm["n"]
hit = [0] * (5 * n + 1)
ok = len({d for d, a in nm["voices"]}) == len(nm["voices"])
for d, a in nm["voices"]:
    for j in range(5):
        x = a + j * d
        ok &= 1 <= x <= 5 * n and not hit[x]
        if 1 <= x <= 5 * n:
            hit[x] = 1
ok &= [x for x in range(1, 5 * n + 1) if not hit[x]] == nm["holes"]
ok &= all(sorted(h % 5 for h in nm["holes"]).count(r) == len(nm["holes"]) // 5 for r in range(5))
report(ok, "near miss for n=%d: %d drummers placed, empty beats %s, two in every class mod 5" % (n, len(nm["voices"]), nm["holes"]))


# ================= loops: the beats 0..5n-1 stand on a circle =================
from math import gcd


def loop_steps(n, one_round=False):
    """allowed steps: 1<=d<=5n/2, five different hits (order of d >= 5), of n and 2n only n; one_round: 4d < 5n."""
    N = 5 * n
    out = []
    for d in range(1, N // 2 + 1):
        o = N // gcd(d, N)
        if o < 5 or (o == 5 and d != n) or (one_round and 4 * d >= N):
            continue
        out.append(d)
    return out


def patterns_up_to_turning(n):
    """smallest step of every five-stroke pattern on 5n beats, patterns that are turnings of each other counted once"""
    N, seen = 5 * n, {}
    for d in range(1, N):
        P = {j * d % N for j in range(5)}
        if len(P) == 5:
            seen.setdefault(min(tuple(sorted((x - y) % N for x in P)) for y in P), d)
    return sorted(seen.values())


def hits(N, d, a):
    return frozenset((a + j * d) % N for j in range(5))


def is_loop(n, voices, one_round=False):
    N = 5 * n
    allowed = set(loop_steps(n, one_round))
    if len(voices) != n or len({d for d, a in voices}) != n or not all(d in allowed for d, a in voices):
        return False
    seen = set()
    for d, a in voices:
        h = hits(N, d, a)
        if len(h) != 5 or seen & h:
            return False
        seen |= h
    return len(seen) == N


def all_loops(n, one_round=False):
    """every loop of the circle with 5n beats, as a list of tilings (each a frozenset of hit sets with their step)."""
    N = 5 * n
    steps = loop_steps(n, one_round)
    opts = [[] for _ in range(N)]          # opts[x] = (step index, bit mask) of every hit set through beat x
    for i, d in enumerate(steps):
        sets = {hits(N, d, a) for a in range(N)}
        for h in sets:
            m = sum(1 << x for x in h)
            for x in h:
                opts[x].append((i, m, h))
    found = []

    def rec(free, used, chosen):
        if free == 0:
            found.append(frozenset(chosen))
            return
        x = (free & -free).bit_length() - 1
        for i, m, h in opts[x]:
            if not (used >> i) & 1 and m & free == m:
                chosen.append((steps[i], h))
                rec(free & ~m, used | (1 << i), chosen)
                chosen.pop()

    rec((1 << N) - 1, 0, [])
    return found


lp = data["loops"]
t0 = time.time()
cnt = {n: len(all_loops(n)) for n in range(1, 8)}
want = {n: lp["counts_T"][str(n)] for n in range(1, 8)}
report(cnt == want, "loops recounted from scratch for n=1..7: %s  [%.1fs]" % (cnt, time.time() - t0))

sm = lp["smallest"]
report(all(patterns_up_to_turning(n) == loop_steps(n) for n in range(1, 61)),
       "the step rules say exactly: no two drummers play the same pattern, not even turned (n=1..60)")
report(is_loop(6, [tuple(v) for v in sm["loop"]]), "the 6-drummer loop on 30 beats %s is a valid loop" % sm["loop"])
# all 240 loops for n=6 are one loop up to turning, mirroring and multiplying by a unit mod 30
L6 = all_loops(6)
units = [u for u in range(1, 30) if gcd(u, 30) == 1]
def canon(t):
    best = None
    for u in units:
        for s in range(30):
            img = tuple(sorted(tuple(sorted((u * x + s) % 30 for x in h)) for d, h in t))
            if best is None or img < best:
                best = img
    return best
orbits = {canon(t) for t in L6}
report(len(L6) == 240 and len(orbits) == 2, "n=6: %d loops, exactly %d classes up to turning/mirroring/multiplying by units" % (len(L6), len(orbits)))
other = [tuple(v) for v in sm["loop_other_class"]]
report(is_loop(6, other) and canon([(d, hits(30, d, a)) for d, a in other]) != canon([(d, hits(30, d, a)) for d, a in sm["loop"]]),
       "the second stored 6-drummer loop is valid and belongs to the other class")
def symmetries(v):
    t = frozenset(hits(30, d, a) for d, a in v)
    return [(u, s) for u in units for s in range(30) if (u, s) != (1, 0) and frozenset(frozenset((u * x + s) % 30 for x in h) for h in t) == t]
report(symmetries(sm["loop"]) == [(19, 9)] and symmetries(other) == [(11, 25)],
       "each has exactly one hidden symmetry: x -> 19x+9 and x -> 11x+25 (mod 30)")

ok = all(is_loop(12, [tuple(v) for v in t]) for t in lp["loops12"])
inside = [sum(4 * d < 60 for d, a in t) for t in lp["loops12"]]
report(ok, "%d stored loops of 12 drummers on 60 beats are valid; drummers finishing inside one round: %s" % (len(lp["loops12"]), inside))

l21 = [tuple(v) for v in data["loop21"]]
steps21 = sorted(d for d, a in l21)
mult = sorted((a % 5, d) for d, a in l21 if d % 5 == 0)
report(is_loop(21, l21, one_round=True) and all(4 * d < 105 for d in steps21)
       and steps21 == [d for d in range(1, 27) if d not in (2, 7, 14, 18, 21)] and [r for r, d in mult] == [0, 1, 2, 3, 4],
       "21 drummers on 105 beats, every one inside one round: valid loop; steps 1..26 without 2,7,14,18,21; "
       "the steps 5,10,15,20,25 sit one in each class mod 5 (u=1)")

t0 = time.time()
none_round = all(len(all_loops(n, True)) == 0 for n in range(2, 10))
report(none_round, "no loop 'within one round' (all 4d < 5n) for n=2..9, any steps  [%.1fs]" % (time.time() - t0))


def completions(n, steps, placed):
    """In how many ways can the drummers `placed` (pairs step, start) be completed to a loop of n drummers with the other
    `steps`, each used at most once?  Complete search on the circle: branch on the empty beat that the fewest drummers can
    still hit or, when every remaining step must be used, on the step with the fewest starts."""
    N = 5 * n
    full = (1 << N) - 1

    def rot(x, s):
        s %= N
        return ((x << s) | (x >> (N - s))) & full

    def pat(d, a):
        return sum(1 << x for x in hits(N, d, a))

    def rec(free, unused, left):
        if left == 0:
            return 1
        c0 = c1 = c2 = 0                       # for every beat: how many placements hit it, in binary (c2 means "4 or more")
        alive = []
        for d in unused:
            s = free                           # bit a of s: the five beats a, a+d, ..., a+4d are all free
            for j in range(1, 5):
                s &= rot(free, -j * d)
            if d == n:
                s &= (1 << n) - 1              # step n: starts a and a+n give the same five beats
            if s:
                alive.append((d, s))
                for j in range(5):
                    k0 = c0 & s
                    c0 ^= s
                    c2 |= c1 & k0
                    c1 ^= k0
                    s = rot(s, d)
        if len(alive) < left or free & ~(c0 | c1 | c2):
            return 0
        few = free & ~c2
        one, two = few & c0 & ~c1, few & c1 & ~c0
        total = 0
        if len(alive) == left and not one:
            m, d, s = min((bin(s).count("1"), d, s) for d, s in alive)
            if m <= (2 if two else 3 if few else 99):
                for a in range(N):
                    if s >> a & 1:
                        total += rec(free & ~pat(d, a), [e for e, _ in alive if e != d], left - 1)
                return total
        beat = one or two or few or free
        x = (beat & -beat).bit_length() - 1
        for d, s in alive:
            for a in {(x - j * d) % (n if d == n else N) for j in range(5)}:
                if s >> a & 1:
                    total += rec(free & ~pat(d, a), [e for e, _ in alive if e != d], left - 1)
        return total

    free = full
    for d, a in placed:
        free &= ~pat(d, a)
    return rec(free, [d for d in steps if d not in {e for e, _ in placed}], n - len(placed))


def count_loops(n):
    """T(n): turn every loop until its smallest step starts at beat 0; for n>=2 each loop has 5n different turnings."""
    order = [d for d in loop_steps(n) if d != n] + [n]
    return 5 * n * sum(completions(n, order[i:], [(order[i], 0)]) for i in range(len(order) - n + 1))


longer = len(sys.argv) > 1 and sys.argv[1] == "long"
t0 = time.time()
want = {n: lp["counts_T"][str(n)] for n in range(6, 10 if longer else 9)}
got = {n: count_loops(n) for n in want}
report(got == want, "a second, faster search gives the same loop counts: %s  [%.1fs]" % (got, time.time() - t0))
report(completions(21, list(range(1, 27)), sorted(l21, reverse=True)[:8]) == 1,
       "told only the 8 largest steps of the 21-drummer loop, this search finds the other 13 drummers (one way)")
t0 = time.time()
top = 16 if longer else 14
ok = True
for n in range(2, top + 1):                    # the steps are forced (checks 1-2, residue theorem); turn one drummer to beat 0
    D = [d for d in range(1, (5 * n - 1) // 4 + 1) if d % 5]
    ok &= len(D) == n and completions(n, D, [(D[-1], 0)]) == 0
report(ok, "no loop 'within one round' for n=2..%d (forced steps)  [%.1fs]" % (top, time.time() - t0))
print("NOTE not checked here, needs the C++ programs in src/: none within one round for n=%d..20, none on the line for n=21" % (top + 1))

sys.exit(1 if FAILS else 0)
