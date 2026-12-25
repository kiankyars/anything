#!/usr/bin/env python3
"""How many REALLY DIFFERENT legal draws are there for n couples?

Two draws show the same pattern if one becomes the other by renaming the couples and/or exchanging the two partners inside
couples.  So a pattern is a set of rings (who gives to whom) plus a pairing (who is whose partner), names forgotten.
Three ways to count patterns (the first shares nothing with the other two, which differ in how they count symmetric draws):
  direct(n, mirror)          fix the rings, list all pairings, glue equal ones together (quick up to 7 couples)
  patterns(n, mirror, N1)    Burnside's lemma, with a closed formula N1 for the draws that respect a given symmetry
  patterns(n, mirror, N2)    Burnside's lemma, with a plain count N2 instead (couple by couple, only additions)
Proofs: proofs.txt, section 11.      python3 patterns.py [nmax]
"""
import sys
from collections import Counter, defaultdict
from fractions import Fraction
from functools import lru_cache
from math import comb, factorial


# ------------------------------------------------------------------ 1. direct
def ring_types(n, least=3):
    """All ways to write n as an increasing sum of ring lengths >= 3 (1 = own name, 2 = swap are forbidden)."""
    if n == 0:
        yield []
    for k in range(least, n + 1):
        for rest in ring_types(n - k, k):
            yield [k] + rest


def pairings(people):
    if not people:
        yield {}
    for i in range(1, len(people)):
        for m in pairings(people[1:i] + people[i + 1:]):
            yield {people[0]: people[i], people[i]: people[0], **m}


def direct(n, mirror):
    """One entry per pattern: dict(rings = lengths, draw = an example with partners 0&1, 2&3, ..., shown_by = number of draws)."""
    N, out = 2 * n, []
    everyone = [tuple(m[x] for x in range(N)) for m in pairings(tuple(range(N)))]
    for rings in ring_types(N):
        give, start, turns = [], [], []
        for k in rings:
            s = len(give)
            start.append(s)
            give += [s + (i + 1) % k for i in range(k)]
        for s, k in zip(start, rings):                          # symmetries of the rings: turn one ring by one step ...
            turns.append([s + (x - s + 1) % k if s <= x < s + k else x for x in range(N)])
        for a, k in enumerate(rings[:-1]):                      # ... or exchange two rings of equal length
            if rings[a + 1] == k:
                s, t = start[a], start[a + 1]
                turns.append([x + t - s if s <= x < s + k else x - t + s if t <= x < t + k else x for x in range(N)])
        good = [m for m in everyone if all(m[x] != give[x] for x in range(N))
                and not (mirror and any(m[give[x]] == give[m[x]] for x in range(N)))]
        root = {m: m for m in good}

        def find(m):
            while root[m] != m:
                root[m] = m = root[root[m]]
            return m
        for h in turns:
            for m in good:
                image = [0] * N
                for x in range(N):
                    image[h[x]] = h[m[x]]
                root[find(m)] = find(tuple(image))
        size = Counter(find(m) for m in good)
        symmetries = 1
        for k, c in Counter(rings).items():
            symmetries *= k ** c * factorial(c)
        for m in good:
            if find(m) == m:                                    # rename the people so that partners become 0&1, 2&3, ...
                name = {}
                for x in range(N):
                    if x not in name:
                        name[x], name[m[x]] = len(name), len(name) + 1
                draw = [0] * N
                for x in range(N):
                    draw[name[x]] = name[give[x]]
                out.append(dict(rings=rings, draw=draw, shown_by=2 ** n * factorial(n) * size[m] // symmetries))
    return out


def key(draw):
    """A name for the pattern of a draw (partners 0&1, 2&3, ...): equal keys <=> same pattern.  Same as patternKey in sampler.js.
    Walk through each linked group: from everybody reached so far go to the receiver and to the partner; smallest text wins."""
    digits, todo, parts = "0123456789abcdefghijklmnopqrstuvwxyz", set(range(len(draw))), []
    while todo:
        texts, group = [], walk(draw, min(todo))
        for x in group:
            order = walk(draw, x)
            at = {y: i for i, y in enumerate(order)}
            texts.append("".join(digits[at[draw[y]]] + digits[at[y ^ 1]] for y in order))
        parts.append(min(texts))
        todo -= set(group)
    return "|".join(sorted(parts))


def walk(draw, first):
    order = [first]
    for y in order:
        for z in (draw[y], y ^ 1):
            if z not in order:
                order.append(z)
    return order


# ------------------------------------------------------------------ 2. closed formula for N_L(p, q)
def mul(a, b):
    r = [0] * max(0, len(a) + len(b) - 1)
    for i, x in enumerate(a):
        if x:
            for j, y in enumerate(b):
                r[i + j] += x * y
    return r


def add(a, b, k=1):
    r = [0] * max(len(a), len(b))
    for i, x in enumerate(a):
        r[i] += x
    for i, y in enumerate(b):
        r[i] += k * y
    return r


def N1(L, p, q, mirror):
    """Legal draws commuting with a symmetry that has p straight cycle pairs and q twisted cycles of length L."""
    if q and L % 2:
        return 0
    eps = 1 - L % 2
    H = [[1], [0, 1]]                                   # U^m stands for H_m(w), H_{m+1} = w H_m - m L H_{m-1}
    for m in range(1, 2 * p + q + 1):
        H.append(add([0] + H[m], H[m - 1], -m * L))

    def mean(poly):                                     # integral e^-t poly(L t - 1 - eps) dt
        return sum(c * sum(comb(m, j) * L ** j * factorial(j) * (-1 - eps) ** (m - j) for j in range(m + 1))
                   for m, c in enumerate(poly) if c)

    def power(b, m):
        r = [1]
        for _ in range(m):
            r = mul(r, b)
        return r
    tot = []
    if not mirror:                                      # (U^2 - 2w - 2 eps)^p U^q
        for i in range(p + 1):
            tot = add(tot, mul(power([-2 * eps, -2], i), H[q + 2 * (p - i)]), comb(p, i))
        return mean(tot)
    T = [1 + eps, 1]                                    # T = L t
    T2 = mul(T, T)
    c1 = add(add([4 * L * L - 6 * L], T, 8 * L), T2, -4 * L)
    c2 = add(add([8 * L ** 3 - 24 * L * L], T, 32 * L * L), T2, -4 * L * L)
    c3 = add([-24 * L ** 3], T, 32 * L ** 3)
    K = [[1]]                                           # clusters of mirrors between different straight pairs
    for k in range(p):
        r = add([], K[k], -4 * L * k)
        if k >= 1:
            r = add(add(r, K[k - 1], -4 * L * L * k * (k - 1)), mul(c1, K[k - 1]), k)
        if k >= 2:
            r = add(r, mul(c2, K[k - 2]), k * (k - 1))
        if k >= 3:
            r = add(r, mul(c3, K[k - 3]), k * (k - 1) * (k - 2))
        K.append(r)
    house = {}                                          # the q twisted cycles behave like one household (section 9)
    for m in range(q + 1):
        rooks = []
        for i in range(q - m + 1):
            rooks = add(rooks, power(T, q - m - i), (-L) ** i * factorial(i) * comb(q - m, i) ** 2)
        for j in range(m // 2 + 1):
            c, e = comb(q, m) * L ** j * factorial(m) // (2 ** j * factorial(j) * factorial(m - 2 * j)), m - 2 * j
            for u in range(e + 1):
                house[u] = add(house.get(u, []), mul([0] * (e - u) + [comb(e, u) * (-1) ** (e - u) * c], rooks))
    for k in range(p + 1):
        for i in range(p - k + 1):
            b = mul(power([-2 * (L - 1), -2], i), K[k])
            for u, h in house.items():
                tot = add(tot, mul(mul(b, h), H[u + 2 * (p - k - i)]), comb(p, k) * comb(p - k, i))
    return mean(tot)


# ------------------------------------------------------------------ 3. the same number by plain counting
SWAP = (0, 2, 1, 3)


def canon(c, g, r):
    return min((c, g, r), (c, SWAP[g], SWAP[r])) if c else (c, g, r)


def shifts(c1, c2, out, inn, L, mirror):
    """Choices of the shifts for the arrows out = (p,q): new p -> old q and inn = (p,q): old q -> new p."""
    if not c1 and not c2 and mirror and (out or inn):
        return 0
    w = 1
    if mirror and c1 and c2:                            # swap and mirror conflicts form a 4-ring for each matching
        for m in (0, 1):
            o, i = [p for p, q in out if p ^ q == m], [p for p, q in inn if p ^ q == m]
            r = len(o) + len(i)
            opposite = r == 2 and len(o) == 1 and o[0] != i[0]
            w *= (1, L, L * L if opposite else L * (L - 1), L * (L - 1) ** 2, (L - 1) ** 4 + L - 1)[r]
        return w
    for a in set(out) | set(inn):
        w *= L * (L - 1) if a in out and a in inn else L
    return w


@lru_cache(None)
def N2(L, p, q, mirror):
    if q and L % 2:
        return 0
    s = L - 1 if L % 2 else L - 2
    both = (L - 1) * (L - 2) - (s if mirror else 0)
    inside = {0: [(1, 0, 0), (0 if mirror else L - 2, 1, 1)],
              1: [(1, 0, 0), (s, 1, 1), (s, 2, 2), (s * s - (s if mirror else 0), 3, 3), (L - 1, 1, 2), (L - 1, 2, 1), (both, 3, 3)]}
    states, coming = {(): 1}, 2 * p + q
    for c in [0] * q + [1] * p:
        size, new = 1 + c, defaultdict(int)
        coming -= size

        def go(slot, cg, cr, touched, rest, w, og, orr):
            if slot == 2 * size:
                left = [h for h, m in rest.items() for _ in range(m)]
                for t in touched:
                    w *= shifts(c, t[0], t[3], t[4], L, mirror)
                    if t[1] or t[2]:
                        left.append(canon(*t[:3]))
                if og or orr:
                    left.append(canon(c, og, orr))
                if w and sum(bin(h[1]).count("1") for h in left) <= coming:
                    new[tuple(sorted(left))] += w
                return
            giving, a = slot < size, slot % size
            if (cg if giving else cr) >> a & 1:
                return go(slot + 1, cg, cr, touched, rest, w, og, orr)
            go(slot + 1, cg, cr, touched, rest, w, og | (1 << a) * giving, orr | (1 << a) * (not giving))
            for b in (0, 1):
                def link(t):
                    if giving:
                        return (t[0], t[1], t[2] & ~(1 << b), t[3] + ((a, b),), t[4])
                    return (t[0], t[1] & ~(1 << b), t[2], t[3], t[4] + ((a, b),))
                for k, t in enumerate(touched):
                    if t[2 if giving else 1] >> b & 1:
                        go(slot + 1, cg, cr, touched[:k] + [link(t)] + touched[k + 1:], rest, w, og, orr)
                for h, m in rest.items():
                    if m and h[2 if giving else 1] >> b & 1:
                        go(slot + 1, cg, cr, touched + [link(h + ((), ()))], {**rest, h: m - 1}, w * m, og, orr)
        for st, ways in states.items():
            for weight, cg, cr in inside[c]:
                if weight:
                    go(0, cg, cr, [], dict(Counter(st)), ways * weight, 0, 0)
        states = new
    return states.get((), 0)


# ------------------------------------------------------------------ Burnside's lemma, sorted by cycle type
def patterns(nmax, mirror, N=N1):
    """[number of patterns for n = 0..nmax couples] = coefficients of prod_L sum_{p,q} N_L(p,q) x^(Lp+Lq/2)/((2L)^p p! L^q q!)"""
    Z = [Fraction(1)] + [Fraction(0)] * nmax
    for L in range(1, 2 * nmax + 1):
        F = [Fraction(0)] * (nmax + 1)
        for p in range(nmax // L + 1):
            for q in [0] if L % 2 else range((nmax - L * p) // (L // 2) + 1):
                F[L * p + L * q // 2] += Fraction(N(L, p, q, mirror), (2 * L) ** p * factorial(p) * L ** q * factorial(q))
        Z = [sum(Z[i] * F[k - i] for i in range(k + 1)) for k in range(nmax + 1)]
    assert all(z.denominator == 1 for z in Z)
    return [int(z) for z in Z]


if __name__ == "__main__":
    nmax = int(sys.argv[1]) if len(sys.argv) > 1 else 12
    for mirror in (False, True):
        one, two = patterns(nmax, mirror), patterns(min(nmax, 8), mirror, N2)
        assert one[:len(two)] == two
        assert [len(direct(n, mirror)) for n in range(1, 7)][:nmax] == one[1:7]
        print("rules 1+2+3:" if mirror else "rules 1+2:  ", one[1:])
    print("direct listing (up to 6 couples), closed formula and plain count (up to 8 couples) agree")
