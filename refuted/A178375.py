#!/usr/bin/env python3
"""A178375: The greatest common prime divisor of A000032(n)-1 and A001608(n), or 1 if no such divisor exists (n >= 2).
Conjecture (verbatim, Vladimir Shevelev, May 26 2010): "Conjecture: Records of the sequence are consecutive primes."
Result: DISPROVED. a(411) = 1231 while all earlier terms are <= 409; so the record after 409 is 1231, not 419."""
from math import gcd
DATA = [2,3,2,5,1,7,2,3,1,11,1,13,1,1,2,17,1,19,1,1,2,23,1,5,1,3,1,29,1,31,2,7,1,3,1,37,1,7,1,41,1,43,2,1,2,47]
def gpf(n):
    b, p = 1, 2
    while p * p <= n:
        while n % p == 0: b = p; n //= p
        p += 1
    return n if n > 1 else b
L, P = [2, 1], [3, 0, 2]
while len(L) < 500: L.append(L[-1] + L[-2])
while len(P) < 500: P.append(P[-2] + P[-3])
a = {n: gpf(gcd(L[n] - 1, P[n])) for n in range(2, 500)}
assert [a[n] for n in range(2, 2 + len(DATA))] == DATA
rec, records = 0, []
for n in range(2, 500):
    if a[n] > rec: rec = a[n]; records.append((n, rec))
print("last records (n, a(n)):", records[-5:])
primes = [p for p in range(2, 1300) if all(p % q for q in range(2, int(p**.5) + 1))]
assert [r for _, r in records[:-1]] == primes[:len(records) - 1] and records[-1] == (411, 1231)
assert (L[411] - 1) % 1231 == 0 and P[411] % 1231 == 0
print("first deviation: n = 411, a(411) = 1231, expected record", primes[len(records) - 1])
