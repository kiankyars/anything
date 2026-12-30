#!/usr/bin/env python3
"""A225577: Least integer m>1 such that 1^2,2^2,...,n^2 are pairwise incongruent modulo 2^m-1.
Conjecture (verbatim, Zhi-Wei Sun, May 10 2013): "Conjecture: a(n) is the least prime p such that 2^p-1 is a Mersenne
prime greater than 2n-1."
Result: DISPROVED. n = 2^30 = 1073741824 is the smallest counterexample: a(n) = 49, but the least Mersenne prime greater
than 2n-1 = 2^31-1 is 2^61-1, so the conjecture predicts 61.  (2^49-1 = 127 * 4432676798593 works for all n <= 2216338399359.)
Second conjecture in the entry: "Zhi-Wei Sun also conjectured that for each n>17 the least Fibonacci number modulo which
1^2,2^2,...,n^2 are pairwise incongruent is just the first Fibonacci prime greater than 2n-1."  Also DISPROVED:
n = 1485607537 is the smallest counterexample: F(65) = 17167680177565 = 5*233*14736206161 works (n <= 7368103662), while the first Fibonacci
prime greater than 2n-1 is F(83).
Method: for a modulus M let y(M) be the least y such that x^2 == y^2 (mod M) for some 1 <= x < y; then 1^2..n^2 are pairwise
incongruent iff n < y(M).  x^2 == y^2 means M | (y-x)(y+x), i.e. y-x = u*s, y+x = v*t with u*v = M; the least y has s = t = 1
when u, v have the same parity (M odd: always); for u = v or mixed parity s, t <= 4 suffice (checked against brute force for M < 400)."""
def is_prime(n):
    if n < 2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37,41):
        if n % p == 0: return n == p
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37,41):     # deterministic below 3.3e24
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
def factor(n):
    from math import gcd
    f = {}
    for p in range(2, 1000):
        while n % p == 0: f[p] = f.get(p, 0) + 1; n //= p
    st = [n] if n > 1 else []
    while st:
        m = st.pop()
        if is_prime(m): f[m] = f.get(m, 0) + 1; continue
        c = 1
        while True:                                     # Pollard rho
            x = y = 2; d = 1
            while d == 1:
                x = (x * x + c) % m; y = (y * y + c) % m; y = (y * y + c) % m; d = gcd(abs(x - y), m)
            if d != m: break
            c += 1
        st += [d, m // d]
    return f
def y_min(M):
    ds = [1]
    for p, e in factor(M).items(): ds = [d * p**k for d in ds for k in range(e + 1)]
    best = None
    for u in ds:
        v = M // u
        for s in (1, 2, 3, 4):
            for t in (1, 2, 3, 4):
                a, b = sorted((u * s, v * t))           # a = y-x or multiple pair, b = y+x
                if a < b and (a + b) % 2 == 0 and (best is None or (a + b) // 2 < best): best = (a + b) // 2
    return best
def y_brute(M):
    seen = {}
    y = 1
    while True:
        r = y * y % M
        if r in seen: return y
        seen[r] = y; y += 1
for M in list(range(3, 400)): assert y_min(M) == y_brute(M), M
def least_index(n, term, start):
    i = start
    while not y_min_cached(term, i) > n: i += 1
    return i
cache = {}
def y_min_cached(term, i):
    if (term, i) not in cache: cache[term, i] = y_min(term(i))
    return cache[term, i]
mers = lambda m: 2**m - 1
def fib(k):
    a, b = 0, 1
    for _ in range(k): a, b = b, a + b
    return a
DATA = [2,3,3] + [5]*12 + [7]*48 + [13]*7
assert [least_index(n, mers, 2) for n in range(1, len(DATA) + 1)] == DATA
# scan all n: a(n) only changes when n reaches y_min of the current modulus
n = 1
while True:
    m = least_index(n, mers, 2)
    p = 2
    while not (is_prime(p) and is_prime(mers(p)) and mers(p) > 2 * n - 1): p += 1
    if m != p: print("Mersenne: smallest counterexample n = %d: a(n) = %d, predicted %d" % (n, m, p)); break
    n = min(cache[mers, m], mers(p) // 2 + 1)
assert (n, m, p) == (2**30, 49, 61)
n = 18
while True:
    k = least_index(n, fib, 4); q = 4
    while not (is_prime(fib(q)) and fib(q) > 2 * n - 1): q += 1
    if k != q: print("Fibonacci: smallest counterexample n = %d > 17: least is F(%d) = %d, predicted F(%d)" % (n, k, fib(k), q)); break
    n = min(cache[fib, k], fib(q) // 2 + 1)
