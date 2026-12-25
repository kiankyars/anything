#!/usr/bin/env python3
"""Side results next to A376360 (disproof of A376360 itself: out/lean/A376360_refuted.lean).
A376357..A376360: positions of the numbers in A007961 (n written in the base of the positive squares) that end in 0,1,2,3.
A376359 (Clark Kimberling): "Conjecture: {a(n+1) - a(n) : n >= 1} = {3,4,5,6,7,8,9,10}."  FALSE: 274332960 and 274332971
   are consecutive terms, difference 11 (smallest difference outside the set; all terms up to 4*10^8 were scanned).
A376358 (Clark Kimberling): "Conjecture: {a(n+1) - a(n) : n >= 1} = {2,3,4,5,6,7}."  FALSE: 7789633076174397 and
   7789633076174405 are consecutive terms, difference 8 (perhaps not the smallest).
Reason: for m >= 3 the last digit of n in [m^2,(m+1)^2) is the last digit of n-m^2. If p < q are consecutive terms for digit
r, q odd, q = 2m+1, then m^2+p and (m+1)^2+r are consecutive terms with difference (q-p)+r. So for r = 1,2,3 long gaps
breed longer gaps."""
from math import isqrt
def last(n):
    for k in range(isqrt(n), 1, -1): n %= k * k      # straight from the definition (greedy digits), fine for n < 10^9
    return n
def last_fast(n):
    while n >= 4: n -= (n // isqrt(n) ** 2) * isqrt(n) ** 2
    return n
assert all(last(n) == last_fast(n) for n in range(1, 5000))
assert [n for n in range(1, 60) if last(n) == 3] == [3,7,12,19,23,28,32,39,43,48,52,56]
assert [n for n in range(274332960, 274332972) if last(n) == 2] == [274332960, 274332971]
assert [n for n in range(336391, 336404) if last(n) == 3] == [336391, 336403]
assert [n for n in range(1830598, 1830613) if last(n) == 3] == [1830598, 1830612]
P = 7789633076174397
assert [n for n in range(P, P + 9) if last_fast(n) == 1] == [P, P + 8]
print("all checks passed")
