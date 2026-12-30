#!/usr/bin/env python3
"""A285140: Positions of 0 in A285139 (0-limiting word of the morphism 0->10, 1->0010).
Conjecture (verbatim, Clark Kimberling): "Conjecture: -1 < n*r - a(n) < 1 for n>=1, where r = (3 + sqrt(3))/3."
Result: DISPROVED. n = 2: a(2) = 2 and 2r - 2 = 1.1547 > 1. Not only a small exception: the bound fails for a positive
share of all n on both sides (for example near n = 10^6, printed below); observed range -1.323 .. 1.817."""
from math import isqrt
DATA = [1,2,4,6,7,8,10,12,14,16,17,18,20,22,23,24,26,28,30,32,33,34,36,38,39]
w = "0"
while len(w) < 3_000_000:
    for _ in range(2): w = "".join("10" if c == "0" else "0010" for c in w)
a = [i + 1 for i, c in enumerate(w) if c == "0"]
assert a[:len(DATA)] == DATA
def side(n, an):
    """+1 if n*r-a >= 1, -1 if n*r-a <= -1, else 0; exact: n*r - a = (3n + n*sqrt(3) - 3a)/3"""
    t = 3 * (an + 1) - 3 * n                    # n*sqrt(3) >= t ?
    if t <= 0 or 3 * n * n >= t * t: return 1
    t = 3 * (an - 1) - 3 * n                    # n*sqrt(3) <= t ?
    return -1 if t >= 0 and 3 * n * n <= t * t else 0
s = [side(n, a[n-1]) for n in range(1, len(a) + 1)]
up, lo = [n + 1 for n, x in enumerate(s) if x > 0], [n + 1 for n, x in enumerate(s) if x < 0]
print("terms:", len(a), " n*r-a(n) >= 1 for n =", up[:8], "share", len(up) / len(a))
print("n*r-a(n) <= -1 for n =", lo[:8], "share", len(lo) / len(a))
print("examples above 10^6:", next(n for n in up if n > 10**6), next(n for n in lo if n > 10**6))
assert up[0] == 2
