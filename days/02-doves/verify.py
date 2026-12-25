#!/usr/bin/env python3
"""Checks every claim of this door.  Python 3 standard library only, about 10 seconds.   python3 verify.py

Party = n couples + s single guests.  A draw is a permutation (who gives to whom).  Rules:
  (i) nobody draws themselves or their partner; (ii) if A draws B then B does not draw A;
  (iii, optional) if A draws B then A's partner does not draw B's partner.
OEIS A367537 = rules (i)+(ii), A367538 = rules (i)+(ii)+(iii), couples only.
"""
import json
import os
import sys
from collections import Counter, defaultdict
from fractions import Fraction as Fr
from functools import lru_cache
from itertools import permutations, product
from math import comb, factorial

HERE = os.path.dirname(os.path.abspath(__file__))
OEIS_A367537 = [0, 2, 48, 2652, 251328, 34213080, 6362490816]
OEIS_A367538 = [0, 0, 32, 1200, 126720, 17862400, 3403153920]
OEIS_A322750 = [0, 0, 2, 48, 2640, 250368, 34110720, 6347520000, 1548506695680, 479803798978560, 184129120416890880,
                85745639432768716800, 47641675692995680665600, 31136704274310139949875200,
                23648713823583540896543539200, 20656479556900320525708322406400, 20562214181280414983626615160832000]
failed = 0


def check(ok, text):
    global failed
    failed += not ok
    print(("PASS " if ok else "FAIL ") + text, flush=True)


# ------------------------------------------------------------------ method 1: try everything, straight from the rules
def brute(n, s, mirror):
    N = 2 * n + s
    partner = [i ^ 1 if i < 2 * n else None for i in range(N)]
    give, taken = [None] * N, [False] * N

    def go(i):
        if i == N:
            return 1
        total = 0
        for j in range(N):
            if taken[j] or j == i or j == partner[i] or (j < i and give[j] == i):
                continue
            if mirror and i < 2 * n and i & 1 and j < 2 * n and give[i - 1] == partner[j]:
                continue
            give[i], taken[j] = j, True
            total += go(i + 1)
            give[i], taken[j] = None, False
        return total
    return go(0)


# ------------------------------------------------------------------ method 2: let households arrive one at a time
def insertion(n, s, mirror):
    """Only additions, no formula.  A state is the multiset of earlier households with their still-open slots:
    (is_couple, open givers, open receivers) as bitmasks.  All arrows between a new household and an old one are
    drawn when the new one arrives, so the rules can be checked on the spot."""
    swap = (0, 2, 1, 3)

    def canon(c, g, r):
        return min((c, g, r), (c, swap[g], swap[r])) if c else (c, g, r)
    states, coming = {(): 1}, 2 * n + s
    for couple in [0] * s + [1] * n:
        size = 1 + couple
        coming -= size
        new = defaultdict(int)

        def link(t, giving, p, q):
            c, g, r, out, inn = t                         # out: (new p -> old q), inn: (old q -> new p)
            if giving:
                if (p, q) in inn or (mirror and couple and c and (1 - p, 1 - q) in out):
                    return None
                return (c, g, r & ~(1 << q), out + ((p, q),), inn)
            if (p, q) in out or (mirror and couple and c and (1 - p, 1 - q) in inn):
                return None
            return (c, g & ~(1 << q), r, out, inn + ((p, q),))

        def go(slot, touched, rest, w, og, orr):
            if slot == 2 * size:
                left = [h for h, m in rest.items() for _ in range(m)]
                left += [canon(*t[:3]) for t in touched if t[1] or t[2]]
                if og or orr:
                    left.append(canon(couple, og, orr))
                if sum(bin(h[1]).count("1") for h in left) <= coming:
                    new[tuple(sorted(left))] += w
                return
            giving, p = slot < size, slot % size
            go(slot + 1, touched, rest, w, og | (1 << p) * giving, orr | (1 << p) * (not giving))
            for k, t in enumerate(touched):
                for q in (0, 1):
                    if t[2 if giving else 1] >> q & 1:
                        u = link(t, giving, p, q)
                        if u:
                            go(slot + 1, touched[:k] + [u] + touched[k + 1:], rest, w, og, orr)
            for h, m in rest.items():
                if m:
                    for q in (0, 1):
                        if h[2 if giving else 1] >> q & 1:
                            u = link(h + ((), ()), giving, p, q)
                            go(slot + 1, touched + [u], {**rest, h: m - 1}, w * m, og, orr)
        for st, ways in states.items():
            go(0, [], dict(Counter(st)), ways, 0, 0)
        states = new
    return states.get((), 0)


# ------------------------------------------------------------------ method 3: build the rings person by person (rules i+ii)
@lru_cache(None)
def rings(two, one, single, length=0, mate=0, first=0):
    """Only additions, no formula.  Legal under rules (i)+(ii) = everybody stands in rings of at least 3 people, each person
    gives to the next one, and no two neighbours are partners.  The rings are filled one person at a time.
    Still to be placed: two / one = couples of whom both / one are missing, single = single guests.
    Open ring: length (3 = three or more, 0 = none open), mate = 1 if the partner of its last person is still missing,
    first = where the partner of its first person is: 1 still missing, 2 is the last person, 0 otherwise."""
    if not length:                                      # open a ring with somebody who is left (a fixed choice, so one way)
        if one:
            return rings(two, one - 1, single, 1, 0, 0)
        if two:
            return rings(two - 1, one + 1, single, 1, 1, 1)
        return rings(two, one, single - 1, 1, 0, 0) if single else 1
    total = rings(two, one, single) if length == 3 and first != 2 else 0                    # close the ring
    more, f = min(3, length + 1), int(first == 1)
    if two:
        total += 2 * two * rings(two - 1, one + 1, single, more, 1, f)
    if single:
        total += single * rings(two, one, single - 1, more, 0, f)
    others = one - mate - (f if length > 1 else 0)      # not the last person's partner; the first person's partner comes below
    if others:
        total += others * rings(two, one - 1, single, more, 0, f)
    if f and length > 1:
        total += rings(two, one - 1, single, more, 0, 2)
    return total


# ------------------------------------------------------------------ method 4: closed formula and fast recurrences
def fall(n, k):
    r = 1
    for i in range(k):
        r *= n - i
    return r


def glue_formula(n, s, sub):
    """sum_j C(n,j)(-2)^j sum_i (-1)^i p!/(2^i i!(p-2i)!) !(p+j-2i),  p = 2(n-j)+s,  !m = subfactorial"""
    tot = 0
    for j in range(n + 1):
        p = 2 * (n - j) + s
        tot += comb(n, j) * (-2) ** j * sum((-1) ** i * (fall(p, 2 * i) // (2 ** i * factorial(i))) * sub[p + j - 2 * i]
                                            for i in range(p // 2 + 1))
    return tot


def rec(N, poly_e, terms, rhs):
    """seq[n] = 2n(2n-1) seq[n-1] + sum c*n^(k falling)*seq[n-i] + sum r_i*n^(i falling)*e[n-i],
    where e = coefficients (times n!) of E, (1+2x)^2 E' = poly_e(x) E, E(0) = 1.  Also returns the e-part."""
    e, a, extra = [1], [1], [None]
    for n in range(N):
        v = -4 * n * e[n] - 4 * n * (n - 1) * (e[n - 1] if n else 0)
        e.append(v + sum(c * fall(n, i) * e[n - i] for i, c in enumerate(poly_e) if i <= n))
    for n in range(1, N + 1):
        v = 2 * n * (2 * n - 1) * a[n - 1] + sum(c * fall(n, k) * a[n - i] for i, k, c in terms if k <= n)
        extra.append(sum(c * fall(n, i) * e[n - i] for i, c in enumerate(rhs) if i <= n))
        a.append(v + extra[n])
    return a, extra


NMAX = 1500
A, HA = rec(NMAX, [0, 2, 8], [(2, 2, 12), (3, 3, 16)], [1, -2, -12, -16])
B, HB = rec(NMAX, [4, 8, -8, -24], [(2, 2, 32), (3, 3, 64), (3, 4, -32), (4, 4, -48), (5, 5, -64), (5, 6, 64), (6, 6, 448),
                                (7, 7, 384), (8, 8, -768)], [1, -6, -12, 16, 0, -96])

print("--- counts")
check(A[1:8] == OEIS_A367537 and B[1:8] == OEIS_A367538, "recurrences give all 7+7 terms printed in A367537 and A367538")
check(all(brute(n, 0, m) == (B if m else A)[n] for n in range(1, 6) for m in (0, 1)),
      "trying every draw for 1..5 couples (up to 10! draws) gives the same numbers")
top = 9
check(all(insertion(n, 0, m) == (B if m else A)[n] for n in range(1, top + 1) for m in (0, 1)),
      "independent household-by-household count agrees for 1..%d couples; new terms: %d, %d | %d, %d" % (
          top, A[8], A[9], B[8], B[9]))
check(all(rings(n, 0, 0) == A[n] for n in range(1, 61)),
      "second count without a formula (rings filled person by person) agrees for A367537, 1..60 couples")
sub = [1, 0]
while len(sub) < 420:
    sub.append((len(sub) - 1) * (sub[-1] + sub[-2]))
check(all(glue_formula(n, 0, sub) == A[n] for n in list(range(1, 61)) + [100, 150, 200]),
      "double-sum formula = recurrence for A367537, n = 1..60, 100, 150, 200")
conn = [0]
for n in range(1, 17):
    conn.append(A[n] - sum(comb(n - 1, k - 1) * conn[k] * A[n - k] for k in range(1, n)))
check(conn == OEIS_A322750, "the 'connected' part (log transform) of A367537 is exactly OEIS A322750, all 17 printed terms")

def order6(n):
    """The homogeneous recurrence of order 6 for A367537 (helper sequence eliminated); must be 0 for all n >= 0."""
    c = [128 * (n + 1) * (n + 2) * (n + 3) * (n + 4) * (n + 5) * (4 * n**3 + 50 * n**2 + 211 * n + 306),
         -32 * (n + 2) * (n + 3) * (n + 4) * (n + 5) * (8 * n**4 + 92 * n**3 + 334 * n**2 + 312 * n - 313),
         -8 * (n + 3) * (n + 4) * (n + 5) * (40 * n**4 + 536 * n**3 + 2596 * n**2 + 5393 * n + 3919),
         -4 * (n + 4) * (n + 5) * (16 * n**5 + 328 * n**4 + 2648 * n**3 + 10514 * n**2 + 20601 * n + 15977),
         -2 * (n + 5) * (32 * n**5 + 624 * n**4 + 4844 * n**3 + 18710 * n**2 + 36007 * n + 27709),
         -2 * (n + 5) * (8 * n**4 + 120 * n**3 + 668 * n**2 + 1657 * n + 1603),
         4 * n**3 + 38 * n**2 + 123 * n + 141]
    return sum(x * A[n + i] for i, x in enumerate(c))


check(all(order6(n) == 0 for n in range(500)), "order-6 linear recurrence with polynomial coefficients for A367537, n < 500")

print("--- the recurrences are proved from the generating functions (polynomial identities)")


def mul(*ps):
    r = [1]
    for p in ps:
        q = [0] * (len(r) + len(p) - 1)
        for i, a in enumerate(r):
            for j, b in enumerate(p):
                q[i + j] += a * b
        r = q
    return r


def lin(*pairs):
    r = [0] * max(len(p) for c, p in pairs)
    for c, p in pairs:
        for i, a in enumerate(p):
            r[i] += c * a
    while r and r[-1] == 0:
        r.pop()
    return r


def diff(p):
    return [i * a for i, a in enumerate(p)][1:]


L2 = [1, 4, 4]                                                         # (1+2x)^2
# A = E (1+2x)^2/D * F(N/D^2), N = x+2x^2, D = 1+6x+4x^2, F = sum (2k)!/k! y^k, 4y^2F' = (1-2y)F-1
N, D, M = [0, 1, 2], [1, 6, 4], [1, -2, -12, -16]
ok = lin((1, mul(diff(N), D)), (-2, mul(N, diff(D)))) == M
lhs = lin((4, mul([0, 0, 1], [0, 2, 8], D)), (16, mul([0, 0, 1], [1, 2], D)), (-4, mul([0, 0, 1], L2, diff(D))),
          (1, mul(M, lin((1, mul(D, D)), (-2, N)))))
ok &= lhs == lin((1, mul(M, L2, D)))
check(ok, "4x^2 A' = (1-2x-12x^2-16x^3)(A-E)")
# B = E/D * F(N/D^2), N = x-4x^3, D = 1+6x-8x^3
N, D, M = [0, 1, 0, -4], [1, 6, 0, -8], [1, -6, -12, 16, 0, -96]
R = [1, -2, -32, -64, 48, 64, -448, -384, 768]
ok = lin((1, mul(diff(N), D)), (-2, mul(N, diff(D)))) == M
lhs = lin((4, mul(N, N, [4, 8, -8, -24], D)), (-4, mul(N, N, L2, diff(D))), (1, mul(M, lin((1, mul(D, D)), (-2, N)), L2)))
ok &= lhs == lin((1, mul(R, L2, D)))
check(ok, "4x^2(1-4x^2)^2 B' = (1-2x-32x^2-64x^3+48x^4+64x^5-448x^6-384x^7+768x^8) B - (1-6x-12x^2+16x^3-96x^5) E")

print("--- four couples is the unluckiest party")


def P(seq, n):
    return Fr(seq[n], factorial(2 * n))


def odd(n, k):                                                         # O_k = (2n-1)(2n-3)...(2n-2k+1)
    r = 1
    for i in range(1, k + 1):
        r *= 2 * n - 2 * i + 1
    return r


def step_a(n):                                                         # rule (R1) of src/proofs.txt
    p = lambda i: P(A, i) if i >= 0 else Fr(0)
    return p(n - 1) + 3 * p(n - 2) / odd(n, 2) + 2 * p(n - 3) / odd(n, 3) + Fr(HA[n], factorial(2 * n))


def step_b(n):                                                         # rule (R2) of src/proofs.txt
    q = lambda i: P(B, i) if i >= 0 else Fr(0)
    return (q(n - 1) + 8 * q(n - 2) / odd(n, 2) - (4 * n - 20) * q(n - 3) / odd(n, 3) - 3 * q(n - 4) / odd(n, 4)
            + (2 * n - 12) * q(n - 5) / odd(n, 5) + 7 * q(n - 6) / odd(n, 6) + 3 * q(n - 7) / odd(n, 7)
            - 3 * q(n - 8) / odd(n, 8) + Fr(HB[n], factorial(2 * n)))


check(all(step_a(n) == P(A, n) and step_b(n) == P(B, n) for n in range(1, 61)),
      "the one-step rules for the chance itself, exactly as printed in src/proofs.txt, n = 1..60")
# |h(n)| <= 20*4^n*n! and <= 28*4^n*n! (majorant series at x = 1/4): 2^1.5*2.5*e < 20, 2^0.5*3.59375*e^1.6875 < 28
check(P(A, 4) == Fr(221, 3360) and P(B, 4) == Fr(5, 168), "4 couples: 221/3360 = 1 in 15.2036; with rule (iii) 5/168 = 1 in 33.6")
check(all(abs(HA[n]) < 20 * 4 ** n * factorial(n) and abs(HB[n]) < 28 * 4 ** n * factorial(n) for n in range(1, 400)),
      "the correction terms stay below the proved bounds 20*4^n*n! and 28*4^n*n! (looked at n < 400)")
ok = all(P(A, n) > P(A, n - 1) for n in range(5, 14)) and all(P(B, n) > P(B, n - 1) for n in range(5, 14))
n = 13                       # from here on the gain per extra couple beats the tiny correction term, by induction
ok &= 3 * P(A, 4) * factorial(2 * n) > 20 * 4 ** n * factorial(n) * (2 * n - 1) * (2 * n - 3)
ok &= 5 * P(B, 4) * factorial(2 * n) > 28 * 4 ** n * factorial(n) * (2 * n - 1) * (2 * n - 3)
ok &= Fr(3, (2 * n - 5) * (2 * n - 7)) * 2 < 1
check(ok, "couples only: from 4 couples on, every extra couple makes a legal draw more likely (finite part + induction step)")
linked = lambda n: Fr(conn[n], factorial(2 * n))
ok = linked(4) == Fr(11, 168) and all(linked(n) > linked(4) for n in range(2, 17) if n != 4)
ok &= all(P(A, k) <= Fr(1, 12) for k in range(1, 14)) and P(A, 5) - Fr(3, 144 * 20) > Fr(11, 168)
check(ok, "the 'all couples linked' version (A322750): four couples is the unluckiest size there too, 11/168 = 1 in 15.27")
T = {}
SMALL = 24
for nn in range(SMALL // 2 + 1):
    for s in range(SMALL + 1 - 2 * nn):
        T[nn, s, 0] = glue_formula(nn, s, sub)
ok = all(T[nn, s + 1, 0] == (nn + s) * T[nn, s, 0] + (s * (s - 1) * T[nn, s - 2, 0] if s > 1 else 0)
         + (4 * nn * s * T[nn - 1, s, 0] if nn and s else 0) + (4 * nn * (nn - 1) * T[nn - 2, s + 2, 0] if nn > 1 else 0)
         + (nn * T[nn - 1, s + 2, 0] if nn else 0) for nn, s, _ in list(T) if 2 * nn + s < SMALL)
ok &= all(rings(nn, 0, s) == v for (nn, s, _), v in T.items())
check(ok, "adding one single guest: the all-positive counting identity holds for every party of up to %d people" % SMALL)
T3 = {(a, s): insertion(a, s, 1) for a in range(5) for s in range(10) if 2 * a + s <= 9}
ok = all(T3[a, s + 1] >= (2 * a + s) * T3[a, s] + (s * (s - 1) * T3[a, s - 2] if s > 1 else 0)
         + ((4 * a * s + 4 * a * (a - 1)) * T3[a - 1, s] + 2 * a * T3[a - 1, s + 1] if a else 0)
         for a, s in T3 if (a, s + 1) in T3)
check(ok, "same step with the mirror rule: the proved lower bound holds for every party of up to 9 people")
for mirror, base, seq in ((0, 6, A), (1, 8, B)):
    m = P(seq, 4)
    fam = {(a, s): (insertion if mirror else brute)(a, s, mirror) for a in range(5) for s in range(9) if 2 * a + s <= base}
    small = [(Fr(v, factorial(2 * a + s)), a, s) for (a, s), v in fam.items() if v and (a, s) != (4, 0)]
    # the induction step uses parties with 1, 2 and 3 people fewer, so sizes base-2 .. base must already be fine
    ok = all(p > m for p, a, s in small) and all(v > 0 for (a, s), v in fam.items() if 2 * a + s >= base - 2)
    check(ok, "couples and singles, %s: base cases (up to %d people) of the 'unluckiest party' theorem" % (
        "rule (iii) on" if mirror else "rules (i)+(ii)", base))

print("--- why a bad draw must be redone from the start")


def patched(n, mirror):
    """People pull one after another (Ann, her partner, Bob, his partner, ...).  A forbidden name goes back and is pulled
    again at once.  Exact chance of every legal outcome, and the chance that somebody has no allowed name left."""
    N, give, used, out, stuck = 2 * n, [None] * (2 * n), [False] * (2 * n), [], [Fr(0)]

    def go(i, p):
        if i == N:
            out.append(p)
            return
        ok = [j for j in range(N) if not used[j] and j not in (i, i ^ 1) and not (j < i and give[j] == i)
              and not (mirror and i & 1 and give[i - 1] == j ^ 1)]
        if not ok:
            stuck[0] += p
        for j in ok:
            give[i], used[j] = j, True
            go(i + 1, p / len(ok))
            give[i], used[j] = None, False
    go(0, Fr(1))
    return len(out), max(out) / min(out), stuck[0]


check(patched(3, 0) == (48, 4, Fr(1, 3)) and patched(4, 0) == (2652, 15, Fr(52889, 162000)) and patched(4, 1)[:2] == (1200, 18),
      "putting back only the bad slip (couple by couple) is unfair: with 4 couples some legal draws are 15 times likelier than "
      "others, 33% get stuck")
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(HERE, "src"))
try:
    import patching
    every = [patching.patched(q) for q in patching.queues(4)]
    check(len(every) == 105 and all(0.26 < r[0] < 0.33 and r[1] >= 8 and r[2] == 2652 for r in every),
          "4 couples in any pulling order (105 queues): 26% to 33% get stuck, the likeliest legal draw is 8 or more times as likely as the rarest")
except ImportError as err:
    check(False, "patching: %r" % err)

print("--- the limit")


def enclosure(seq, terms, C, M):
    """Rigorous bounds for lim P(n): sum the one-step gains beyond M with telescoping sums; P is increasing there."""
    S = 10 ** 60
    lo = lambda k: Fr(seq[k] * S // factorial(2 * k), S)
    hi = lambda k: lo(k) + Fr(1, S)
    eps = Fr(2 * C * 4 ** M * factorial(M), factorial(2 * M))          # covers the sum of all tiny corrections

    def tail(k):                                                       # sum over n>M of 1/((2n-1)(2n-3)...(2n-2k+1))
        r = Fr(1, 2 * (k - 1))
        for i in range(1, k):
            r /= 2 * M - 2 * i + 1
        return r
    plus = sum(c * tail(k) for k, c in terms if c > 0)
    minus = -sum(c * tail(k) for k, c in terms if c < 0)
    low = lo(M) + plus * lo(M - 8) - minus * 1 - eps
    high = (hi(M) - minus * lo(M - 8) + eps) / (1 - plus)              # limit <= P(M) + plus*limit - minus*P(M-8) + eps
    low = lo(M) + plus * lo(M - 8) - minus * high - eps
    return low, high


def exp_minus(x):                                                      # e^-x by its alternating series, error < 1e-40
    t, s = Fr(1), Fr(0)
    for k in range(1, 80):
        s += t
        t *= -x / k
    return s


# gains: A: 3/O2 + 2/O3 ;  B: 8/O2 - (4n-20)/O3 - 3/O4 + 2(n-6)/O5 + 7/O6 + 3/O7 - 3/O8, rewritten over the O_k
for seq, terms, C, x, name in ((A, [(2, 3), (3, 2)], 20, Fr(5, 2), "e^(-5/2)"),
                               (B, [(2, 8), (2, -2), (3, 10), (4, -3), (4, 1), (5, -3), (6, 7), (7, 3), (8, -3)], 28, Fr(3), "e^(-3)")):
    low, high = enclosure(seq, terms, C, NMAX)
    check(low < exp_minus(x) < high and high - low < Fr(1, 10 ** 6),
          "chance for ever bigger parties lies in [%.10f, %.10f]; %s = %.10f" % (low, high, name, exp_minus(x)))
check(all(P(A, k) < exp_minus(Fr(5, 2)) < P(A, 2) == Fr(1, 12) for k in range(3, 60)),
      "couples only: 2 couples (exactly 1 in 12) beat the limit 1 in 12.1825; 3, 4, 5, ... couples stay below it")

print("--- how many really different draws? (names forgotten, partners exchangeable)")
PATTERNS = [0, 1, 4, 14, 87, 839, 10212, 152340, 2601879, 49782116]
PATTERNS_M = [0, 0, 2, 6, 42, 438, 5419, 82502, 1430523, 27682336]


def legal_draws(n, mirror):
    give, out = [], []

    def go(i):
        if i == 2 * n:
            out.append(tuple(give))
            return
        for j in range(2 * n):
            if j in give or j in (i, i ^ 1) or (j < i and give[j] == i) or (mirror and i & 1 and give[i - 1] == j ^ 1):
                continue
            give.append(j)
            go(i + 1)
            give.pop()
    go(0)
    return out


def gallery_is_complete(n, gallery, mirror):
    """Apply all 2^n n! renamings to every example: the families must be disjoint, as big as stated, and cover all legal draws."""
    left = set(legal_draws(n, mirror))
    for g in gallery:
        if not mirror or g["mirror_rule_ok"]:
            family = set()
            for order in permutations(range(n)):
                for flip in product((0, 1), repeat=n):
                    h = [2 * order[x // 2] + ((x & 1) ^ flip[x // 2]) for x in range(2 * n)]
                    e = [0] * (2 * n)
                    for x in range(2 * n):
                        e[h[x]] = h[g["draw"][x]]
                    family.add(tuple(e))
            if len(family) != g["shown_by"] or not family <= left:
                return False
            left -= family
    return not left


try:
    import patterns as pat
    pics = json.load(open(os.path.join(HERE, "data.json")))["patterns"]
    check([len(pics["gallery"][str(n)]) for n in (2, 3, 4)] == [1, 4, 14] and all(
        gallery_is_complete(n, pics["gallery"][str(n)], m) for n in (2, 3, 4) for m in (0, 1)),
        "the 2652 legal draws of 4 couples show exactly 14 patterns, 6 with the mirror rule (all renamings tried); 3 couples: 4 and 2")
    f, g = pat.patterns(20, 0), pat.patterns(20, 1)
    check(f[1:11] == PATTERNS and g[1:11] == PATTERNS_M and [len(pat.direct(n, 0)) for n in range(1, 7)] == f[1:7]
          and [len(pat.direct(n, 1)) for n in range(1, 7)] == g[1:7],
          "patterns for 1..6 couples: direct listing = Burnside's lemma with the closed formula; 5 couples 87, 6 couples 839 (42, 438)")
    check(all(pat.N1(L, p, q, m) == pat.N2(L, p, q, m) for m in (0, 1) for L in range(1, 7) for p in range(4)
              for q in range(1 if L % 2 else 7 - 2 * p) if 2 * p + q <= 6),
          "the closed formula inside Burnside's lemma = a plain count, for all small symmetries (up to 6 cycles of length up to 6)")
    check([int(v) for v in pics["rules_1_2"]] == f[1:] and [int(v) for v in pics["with_mirror_rule"]] == g[1:], "pattern table in data.json agrees")
except (ImportError, OSError, KeyError, ValueError) as err:
    check(False, "patterns: %r" % err)

print("--- data files")
try:
    d = json.load(open(os.path.join(HERE, "data.json")))
    rows = d["couples"]
    ok = all(int(r["legal"]) == A[r["n"]] and int(r["legal_mirror_rule"]) == B[r["n"]] for r in rows) and len(rows) >= 40
    ok &= all(int(r[2]) == glue_formula(r[0], r[1], sub) for r in d["mixed"]["rows"])
    ok &= all(brute(r[0], r[1], 1) == int(r[3]) for r in d["mixed"]["rows"] if 2 * r[0] + r[1] <= 8)
    check(ok, "data.json agrees")
    for name, seq in (("b367537.txt", A), ("b367538.txt", B)):
        t = [tuple(map(int, l.split())) for l in open(os.path.join(HERE, "src", name)) if l.strip() and l[0] != "#"]
        check(len(t) == 200 and all(v == seq[k] for k, v in t), "src/%s: 200 terms agree" % name)
except (OSError, KeyError, ValueError) as err:
    check(False, "data files: %r" % err)
print("ALL CHECKS PASSED" if not failed else "%d CHECK(S) FAILED" % failed)
sys.exit(1 if failed else 0)
