#!/usr/bin/env python3
"""Exact number of legal Secret Santa draws for a party of n couples and s single guests.

Rules:  (i)   nobody draws themselves or their partner;
        (ii)  if A draws B then B does not draw A;
        (iii) [optional] if A draws B then A's partner does not draw B's partner ("no mirror couples").
A367537(n) = legal(n, 0, False),   A367538(n) = legal(n, 0, True).

Why the formulas are true: see proofs.txt.  Everything here is exact integer arithmetic.
"""
from math import comb, factorial


def subfactorials(m):
    """!0, !1, ..., !m : permutations with no fixed point."""
    d = [1, 0]
    while len(d) <= m:
        d.append((len(d) - 1) * (d[-1] + d[-2]))
    return d


# ---------------------------------------------------------------- 1. "glue" formula, rules (i)+(ii)
def W(p, q, sub):
    """Permutations of p singles and q glued pairs: nothing fixed, no two *singles* swapped."""
    return sum((-1) ** i * (factorial(p) // (2 ** i * factorial(i) * factorial(p - 2 * i))) * sub[p + q - 2 * i]
               for i in range(p // 2 + 1))


def legal_two_rules(n, s=0):
    """Inclusion-exclusion over the couples in which somebody does draw their partner."""
    sub = subfactorials(2 * n + s)
    return sum((-2) ** j * comb(n, j) * W(2 * n - 2 * j + s, j, sub) for j in range(n + 1))


# ---------------------------------------------------------------- 2. umbral formula, rules (i)+(ii)+(iii)
def _mul(a, b):
    r = [0] * (len(a) + len(b) - 1)
    for i, x in enumerate(a):
        if x:
            for j, y in enumerate(b):
                r[i + j] += x * y
    return r


def _add(a, b, k=1):
    r = [0] * max(len(a), len(b))
    for i, x in enumerate(a):
        r[i] += x
    for i, y in enumerate(b):
        r[i] += k * y
    return r


def hermite(m):
    """He_0..He_m as coefficient lists in u: He_{k+1} = u He_k - k He_{k-1}."""
    h = [[1], [0, 1]]
    for k in range(1, m):
        h.append(_add([0] + h[k], h[k - 1], -k))
    return h[:m + 1]


def mirror_polys(n):
    """K_0..K_n, polynomials in t:  sum K_k x^k/k! = exp(2x - 3x^2 + 4t x^2 - 2 t^2 x^2/(1+2x)) / (1+2x)."""
    K = [[1]]
    for k in range(n):
        r = _mul([-4 * k], K[k])
        if k >= 1:
            r = _add(r, _mul([-4 * k * (k - 1)], K[k - 1]))
            r = _add(r, _mul([-2 * k, 8 * k, -4 * k], K[k - 1]))
        if k >= 2:
            c = k * (k - 1)
            r = _add(r, _mul([-16 * c, 32 * c, -4 * c], K[k - 2]))
        if k >= 3:
            c = k * (k - 1) * (k - 2)
            r = _add(r, _mul([-24 * c, 32 * c], K[k - 3]))
        K.append(r)
    return K


def legal(n, s=0, mirror_rule=False):
    """Umbral formula: expand in u = t-1, then replace u^m by the subfactorial !m."""
    sub = subfactorials(2 * n + s + 2)
    he = hermite(2 * n + s + 1)
    total = [0]
    K = mirror_polys(n) if mirror_rule else [[1]]
    for k, Kk in enumerate(K):
        shifted = [0]                                   # K_k(t) with t = u+1
        for c in reversed(Kk):
            shifted = _add(_mul(shifted, [1, 1]), [c])
        inner = [0]
        for i in range(n - k + 1):                      # (U^2-2u)^(n-k) U^s ,  U^m -> He_m(u)
            inner = _add(inner, [0] * i + he[s + 2 * (n - k - i)], comb(n - k, i) * (-2) ** i)
        total = _add(total, _mul(shifted, inner), comb(n, k))
    return sum(c * sub[m] for m, c in enumerate(total))


# ---------------------------------------------------------------- 2b. bonus: households of any size, rules (i)+(ii)
def _mul2(a, b):
    r = {}
    for (i, j), x in a.items():
        for (k, m), y in b.items():
            r[i + k, j + m] = r.get((i + k, j + m), 0) + x * y
    return r


def household_poly(k):
    """Polynomial {(power of U, power of u): coefficient} of one household of k people (see proofs.txt, section 9):
    V_1 = U, V_2 = U^2-2u, V_3 = U^3-6uU+6u+4, ..."""
    def power(base, m):
        r = {(0, 0): 1}
        for _ in range(m):
            r = _mul2(r, base)
        return r
    out = {}
    for m in range(k + 1):                              # m members take part in swaps with other households
        left, right = {}, {}
        for j in range(m // 2 + 1):
            for key, c in power({(1, 0): 1, (0, 1): -1}, m - 2 * j).items():
                left[key] = left.get(key, 0) + c * factorial(m) // (2 ** j * factorial(j) * factorial(m - 2 * j))
        for q in range(k - m + 1):
            for key, c in power({(0, 1): 1, (0, 0): 1}, k - m - q).items():
                right[key] = right.get(key, 0) + (-1) ** q * factorial(q) * comb(k - m, q) ** 2 * c
        for key, c in _mul2(left, right).items():
            out[key] = out.get(key, 0) + comb(k, m) * c
    return {key: c for key, c in out.items() if c}


def legal_households(sizes):
    """Draws in which nobody draws inside their own household and nobody swaps.  sizes = [2, 2, 4, 1], say."""
    total = {(0, 0): 1}
    for k in sizes:
        total = _mul2(total, household_poly(k))
    N = sum(sizes)
    sub, he = subfactorials(2 * N + 2), hermite(N + 1)
    return sum(c * sum(h * sub[i + j] for i, h in enumerate(he[U])) for (U, j), c in total.items())


# ---------------------------------------------------------------- 3. one-step recurrences, hundreds of terms at once
def falling(n, k):
    r = 1
    for i in range(k):
        r *= n - i
    return r


def table_two_rules(N):
    """A367537(0..N) from  4x^2 A' = (1-2x-12x^2-16x^3)(A-E),  (1+2x)^2 E' = (2x+8x^2) E."""
    e, a = [1], [1]
    for n in range(N):
        v = -4 * n * e[n]
        if n >= 1:
            v += (2 * n - 4 * n * (n - 1)) * e[n - 1]
        if n >= 2:
            v += 8 * n * (n - 1) * e[n - 2]
        e.append(v)
    for n in range(1, N + 1):
        def co(seq, i):
            return falling(n, i) * seq[n - i] if n >= i else 0
        h = -e[n] + 2 * co(e, 1) + 12 * co(e, 2) + 16 * co(e, 3)
        a.append(2 * n * (2 * n - 1) * a[n - 1] + 12 * co(a, 2) + 16 * co(a, 3) - h)
    return a


def table_three_rules(N):
    """A367538(0..N) from  4x^2(1-4x^2)^2 B' = N(x) B - M(x) E, (1+2x)^2 E' = (4+8x-8x^2-24x^3) E,
    N = 1-2x-32x^2-64x^3+48x^4+64x^5-448x^6-384x^7+768x^8,  M = 1-6x-12x^2+16x^3-96x^5."""
    e, b = [1], [1]
    for n in range(N):
        v = (4 - 4 * n) * e[n]
        if n >= 1:
            v += (8 * n - 4 * n * (n - 1)) * e[n - 1]
        if n >= 2:
            v -= 8 * n * (n - 1) * e[n - 2]
        if n >= 3:
            v -= 24 * n * (n - 1) * (n - 2) * e[n - 3]
        e.append(v)
    for n in range(1, N + 1):
        def E(i):
            return falling(n, i) * e[n - i] if n >= i else 0

        def B(i, k):
            return falling(n, k) * b[n - i] if n >= k else 0
        m = E(0) - 6 * E(1) - 12 * E(2) + 16 * E(3) - 96 * E(5)
        b.append(2 * n * (2 * n - 1) * b[n - 1] + 32 * B(2, 2) + 64 * B(3, 3) - 32 * B(3, 4) - 48 * B(4, 4)
                 - 64 * B(5, 5) + 64 * B(5, 6) + 448 * B(6, 6) + 384 * B(7, 7) - 768 * B(8, 8) + m)
    return b


if __name__ == "__main__":
    a, b = table_two_rules(300), table_three_rules(300)
    print("A367537:", a[1:13])
    print("A367538:", b[1:13])
    assert all(a[n] == legal_two_rules(n) == legal(n) for n in range(41))
    assert all(b[n] == legal(n, 0, True) for n in range(31))
    print("three formulas agree; 300 couples:", str(a[300])[:20] + "...", len(str(a[300])), "digits")
    assert all(legal_households([2] * n + [1] * s) == legal(n, s) for n in range(8) for s in range(6))

    def brute(home, g=()):                              # home[i] = household of person i
        i = len(g)
        return 1 if i == len(home) else sum(brute(home, g + (j,)) for j in range(len(home))
                                            if j not in g and home[j] != home[i] and not (j < i and g[j] == i))

    def partitions(n, top):
        return [[]] if n == 0 else [[k] + r for k in range(min(n, top), 0, -1) for r in partitions(n - k, k)]
    tests = [q for n in range(1, 9) for q in partitions(n, n)]
    assert all(legal_households(q) == brute([i for i, k in enumerate(q) for _ in range(k)]) for q in tests)
    print("household formula = brute force for all", len(tests), "ways to split up to 8 people into households")
