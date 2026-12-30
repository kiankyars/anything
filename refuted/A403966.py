#!/usr/bin/env python3
"""A403966: a(n) = n# * Sum_{k=0..n-1} k# * Bernoulli(k, 1), k# = primorial (product of primes <= k).
Conjecture in the entry (Peter Luschny, Dec 20 2026): "a(n) is squarefree (n >= 7)."
Result: DISPROVED.  a(1589) = a(1590) is divisible by 1709^2 (1709 is prime).

Exact integer arithmetic; only the Python standard library.  Bernoulli numbers come from the
tangent numbers (Knuth-Buckholtz / Brent-Harvey), all divisions are checked to be exact."""
import sys
sys.set_int_max_str_digits(0)
N = 1590
P = 1709
def isprime(n): return n > 1 and all(n % d for d in range(2, int(n**.5) + 1))
prim = [1]
for k in range(1, N + 1): prim.append(prim[-1] * k if isprime(k) else prim[-1])
# tangent numbers T[1..K]
K = N // 2 + 1
T = [0, 1] + [0] * (K - 1)
for k in range(2, K + 1): T[k] = (k - 1) * T[k - 1]
for k in range(2, K + 1):
    for j in range(k, K + 1): T[j] = (j - k) * T[j - 1] + (j - k + 2) * T[j]
def term(n, k):
    """n# * k# * B_k(1) as an exact integer"""
    if k == 0: return prim[n]
    if k == 1: num, den = 1, 2                       # B_1(1) = +1/2
    elif k % 2: return 0
    else:
        m = k // 2
        num, den = (-1) ** (m - 1) * k * T[m], 4 ** m * (4 ** m - 1)
    q, r = divmod(prim[n] * prim[k] * num, den)
    assert r == 0
    return q
def a(n): return sum(term(n, k) for k in range(n))
data = [0,1,3,11,11,49,49,493,493,-977,-977,26003,26003,-17220271,-17220271,1034880779,1034880779,
 -91134155267,-91134155267,270474111126277,270474111126277,-49511643756225593,-49511643756225593,
 12260563728762927911,12260563728762927911,-4296875745911250153319]
assert [a(n) for n in range(len(data))] == data
for n in (1589, 1590):
    v = a(n)
    print("n =", n, " digits of a(n):", len(str(abs(v))), "  a(n) mod 1709^2 =", v % P**2, "  1709 prime:", isprime(P))
    assert v % P**2 == 0 and v != 0
print("a(1589) is not squarefree: conjecture refuted")
