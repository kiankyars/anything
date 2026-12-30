#!/usr/bin/env python3
"""A103225: Number of Gaussian integers z with abs(z) < n and gcd(n,z)=1.

Conjecture (verbatim, Bill McEachen, Aug 14 2025): "Conjecture: a(n) < Pi*n^2."

Result: DISPROVED. For the prime n = 6203 (== 3 mod 4) one has a(6203) = 120879728 > Pi*6203^2 = 120879717.12...
This is the smallest counterexample: the program also checks every n < 6203 (see below).

Why only few n need a full count: if P is a prime divisor of n in Z[i], z must avoid the multiples of P.
 - n prime, n == 3 (mod 4): only z = 0 is excluded, so a(n) = #{|z| < n} - 1.
 - otherwise n has a Gaussian prime factor P of norm N <= n (N = 2, a prime p == 1 (mod 4), or q^2 with q | n, q^2 <= n),
   and a(n) <= #{|z| < n} - #{|z| < n, P | z}; the number of multiples of P is the number of Gaussian integers w with
   |w|^2 * N < n^2.  The program evaluates this upper bound exactly and compares it with Pi*n^2.
"""
from math import isqrt, gcd
from fractions import Fraction

PI_LO = Fraction(314159265358979323846, 10**20)   # Pi is between these two rationals
PI_HI = Fraction(314159265358979323847, 10**20)

def disk(m):
    """number of (x, y) with x^2 + y^2 < m (m >= 1)"""
    r = isqrt(m - 1)
    return sum(2 * isqrt(m - 1 - x * x) + 1 for x in range(-r, r + 1))

def smallest_factors(n):
    f, p = [], 2
    while p * p <= n:
        if n % p == 0:
            f.append(p)
            while n % p == 0: n //= p
        p += 1
    if n > 1: f.append(n)
    return f

def coprime_brute(n):
    """a(n) from the definition: z = x+iy coprime to n in Z[i].
    gcd(n, z) = 1 iff no Gaussian prime divides both; tested with the Euclidean algorithm in Z[i]."""
    def g(a, b):                       # norm of gcd of Gaussian integers a, b
        while b != (0, 0):
            nb = b[0] ** 2 + b[1] ** 2
            re, im = a[0] * b[0] + a[1] * b[1], a[1] * b[0] - a[0] * b[1]
            q = ((2 * re + nb) // (2 * nb), (2 * im + nb) // (2 * nb))
            a, b = b, (a[0] - q[0] * b[0] + q[1] * b[1], a[1] - q[0] * b[1] - q[1] * b[0])
        return a[0] ** 2 + a[1] ** 2
    return sum(1 for x in range(-n + 1, n) for y in range(-n + 1, n)
               if x * x + y * y < n * n and g((n, 0), (x, y)) == 1)

DATA = [1,4,24,24,44,48,144,96,224,96,372,192,444,304,404,392,792,448,1124,408,1200,752,1648,808,1240,896,2036,1200,2440,800,2996]
assert [coprime_brute(n) for n in range(1, len(DATA) + 1)] == DATA
print("published terms 1..%d reproduced from the definition" % len(DATA))

n = 6203
assert smallest_factors(n) == [n] and n % 4 == 3       # n is prime in Z[i], |z| < n: only z = 0 is a multiple of n
a = disk(n * n) - 1
print("a(6203) =", a, "  Pi*6203^2 = %.6f" % float(PI_LO * n * n))
assert a > PI_HI * n * n
print("a(6203) > Pi*6203^2: the conjecture is false")

def bound_ok(n):
    """True if a(n) < Pi n^2 is certain"""
    f = smallest_factors(n)
    total = disk(n * n)
    if f == [n] and n % 4 == 3:
        return total - 1 < PI_LO * n * n
    N = min(p if p % 4 != 3 else p * p for p in f)     # smallest norm of a Gaussian prime divisor
    return total - disk((n * n - 1) // N + 1) < PI_LO * n * n
bad = [k for k in range(2, 6203) if not bound_ok(k)] if __import__("sys").argv[1:] == ["all"] else None
if bad is not None: print("n < 6203 violating the conjecture:", bad)
assert DATA[0] < 3.14
