"""OEIS A285127: Positions of 1 in A285125 (0-limiting word of the morphism 0->10, 1->0000; even number of iterations).
Conjecture (verbatim, Clark Kimberling, Apr 19 2017): "Conjecture: -3 < n*r - a(n) < 0 for n>=1, where r = 3.5621..."
Result: DISPROVED, for every real number r.  a(1) = 5 forces r < 5, a(4) = 23 forces 4r > 20, i.e. r > 5.
It is not repairable by other constants: the matrix of the morphism has eigenvalues (1 +- sqrt(17))/2 and the second one,
-1.5616, is larger than 1 in absolute value, so n*r - a(n) is unbounded (also for the true r = (3+sqrt(17))/2 = 3.56155...)."""
from math import sqrt
s = "0"
for _ in range(14): s = "".join("10" if c == "0" else "0000" for c in s)
a = [i + 1 for i, c in enumerate(s) if c == "1"]
DATA = [5,11,17,23,25,27,29,31,37,43,49,55,61,63,65,67,69,75,81,87,93,99,101,103,105,107,113,119,125,131,137,139,141,143,145,
        151,153,155,157,159,165,167,169,171,173,179,181,183,185,187,193,195,197,199,201,207]
assert a[:len(DATA)] == DATA
assert a[0] == 5 and a[3] == 23          # r < 5 and 4r - 23 > -3 are incompatible
r = (3 + sqrt(17)) / 2
print("terms:", len(a), " terms violating -3 < n*r - a(n) < 0 for r = 3.56155...:",
      sum(not -3 < n * r - p < 0 for n, p in enumerate(a, 1)))
N = 10
while N <= len(a):
    d = [n * r - p for n, p in enumerate(a[:N], 1)]
    print("n <= %6d: n*r - a(n) ranges over [%.2f, %.2f]" % (N, min(d), max(d))); N *= 10
