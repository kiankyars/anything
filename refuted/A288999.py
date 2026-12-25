#!/usr/bin/env python3
"""A288999: Positions of 1 in A288997 (fixed point of the mapping 00->0010, 01->001, 10->001, starting with 00).
Conjectured formula (verbatim, Chai Wah Wu, Feb 06 2025): "a(n) = 2n+round(n*sqrt(2)) (conjectured)."
Result: DISPROVED. a(11) = 37 (already in the published data), the formula gives 38; smallest counterexample.
It is no isolated exception: the formula fails for about 8.6 % of all n.
Correct on the whole tested range: a(n) = 2n - 1 + floor((n+1)*sqrt(2))."""
from math import isqrt
DATA = [3,7,10,14,17,20,24,27,31,34,37,41,44,48,51,55,58,61,65,68,72,75,78]
M = {"00": "0010", "01": "001", "10": "001"}
w = "00"
while len(w) < 3_000_000: w = "".join(M[w[i:i+2]] for i in range(0, len(w) - 1, 2))
a = [i + 1 for i, c in enumerate(w) if c == "1"]
assert a[:len(DATA)] == DATA
rnd = lambda n: (isqrt(8 * n * n) + 1) // 2            # round(n*sqrt(2)), exact integer arithmetic
bad = [n for n in range(1, len(a) + 1) if a[n-1] != 2 * n + rnd(n)]
print("terms:", len(a), " first failures n:", bad[:10], " share:", len(bad) / len(a))
print("n = 11: a(11) =", a[10], " formula:", 22 + rnd(11))
assert bad[0] == 11
assert all(a[n-1] == 2 * n - 1 + isqrt(2 * (n + 1) ** 2) for n in range(1, len(a) + 1))
print("a(n) = 2n-1+floor((n+1)*sqrt(2)) holds for all tested n")
