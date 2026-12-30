#!/usr/bin/env python3
"""
A046960: "Bessel function J_0(n) is a monotonically decreasing positive sequence."
  1,2,6,12,21,37,40,84,128,172,882,1592,...  (offset 0; greedy: the next n with 0 < J_0(n) < J_0(all earlier terms))
A046961: the same with Y_0:  1,10,26,29,70,73,117,161,183,893,1603,...

Conjectures by Chai Wah Wu, Mar 05 2021 (both entries), verbatim:
  A046960: "a(n) = 2*a(n-1) - a(n-2) for n > 10."   (i.e. a(n) = 172 + 710*(n-9) for all n >= 9)
  A046961: "a(n) = 2*a(n-1) - a(n-2) for n > 9."    (i.e. a(n) = 183 + 710*(n-8) for all n >= 8)
Result: both DISPROVED.
  A046960: the pattern ends at a(45) = 25732; J_0(26442) is NEGATIVE, and a(46) = 129725.
  A046961: the pattern ends at a(44) = 25743; a(45) = 26431, not 26453, because 0 < Y_0(26431) < Y_0(25743).
Reason: 710 = 113*(2*Pi) + 0.0000602..., so the phase slowly drifts.

Method: 60-digit decimals and Hankel's asymptotic expansion.  For real x > 0 and order 0 the error of the truncated
series P and Q is smaller than the first omitted term (Watson, Treatise on Bessel functions, 7.32), which is < 1e-40 for x >= 100.
Cross-check for J_0: the convergent power series in exact integer (fixed point) arithmetic, for the decisive arguments.
No packages needed; run time a few seconds.
"""
from decimal import Decimal as D, getcontext
from math import isqrt
getcontext().prec = 60

def arctan_inv(k, one):                       # arctan(1/k) in fixed point
    s = t = one // k; n = 3; sg = -1
    while t:
        t //= k * k; s += sg * (t // n); sg = -sg; n += 2
    return s
ONE = 10**80
PI = D(4 * (4 * arctan_inv(5, ONE) - arctan_inv(239, ONE))) / D(ONE)

def sincos(x):                                # x Decimal; reduce mod 2*Pi, then Taylor
    x = x % (2 * PI)
    s = t = x; c = u = D(1); k = 1
    while abs(t) > D(10)**-58 or abs(u) > D(10)**-58:
        u = -u * x * x / ((2 * k - 1) * (2 * k)); t = -t * x * x / ((2 * k) * (2 * k + 1))
        c += u; s += t; k += 1
    return s, c

def bessel(n):                                # returns (J_0(n), Y_0(n)) for integer n >= 100
    x = D(n); P = D(0); Q = D(0); term = D(1); k = 0; sign = [1, -1, -1, 1]
    # a_k = (1^2*3^2*...*(2k-1)^2)/(k! 8^k x^k);  P = a0 - a2 + a4 ...,  Q = -(a1 - a3 + a5 ...)
    while term > D(10)**-45:
        if k % 2 == 0: P += (term if k % 4 == 0 else -term)
        else:          Q -= (term if k % 4 == 1 else -term)
        k += 1; new = term * (2 * k - 1)**2 / (8 * k * x)
        assert new < term; term = new
    s, c = sincos(x - PI / 4); f = (2 / (PI * x)).sqrt()
    return f * (P * c - Q * s), f * (P * s + Q * c)

def J0_series(n):                             # exact fixed-point power series, sign and leading digits
    B = 3 * n + 400; t = 1 << B; s = 0; k = 0; m = n * n
    while t:
        s += t if k % 2 == 0 else -t
        k += 1; t = t * m // (4 * k * k)
    return D(s >> (B - 200)) / D(1 << 200)

def small(n, y):                              # n < 100: plain double precision by the integral representation / library-free
    import math
    if not y:
        N = 400; return sum(math.cos(n * math.sin(math.pi * (i + .5) / N)) for i in range(N)) / N
    # Y_0 through J_0 and Neumann's series: Y0 = 2/pi (ln(x/2)+gamma) J0 + 4/pi sum (-1)^(k+1) J_2k / k
    N = 2000
    J = lambda v: sum(math.cos(v * th - n * math.sin(th)) for th in (math.pi * (i + .5) / N for i in range(N))) / N
    g = 0.5772156649015329
    return 2 / math.pi * (math.log(n / 2) + g) * J(0) - 4 / math.pi * sum((-1)**k * J(2 * k) / k for k in range(1, n + 30))

def fast(n):                                  # double-precision version for the scan (n >= 100)
    import math
    x = float(n); z = 1 / (8 * x); P = 1 - 4.5 * z * z; Q = -z + 37.5 * z**3
    c = x - math.pi / 4; f = math.sqrt(2 / (math.pi * x))
    return f * (P * math.cos(c) - Q * math.sin(c)), f * (P * math.sin(c) + Q * math.cos(c))

def greedy(y, limit):                         # greedy sequence; decisions with tiny margins are repeated with 60 digits
    out = []; best = None
    for n in range(1, limit):
        v = small(n, y) if n < 100 else fast(n)[y]
        if v <= -1e-9: continue
        if best is not None and v >= best + 1e-9: continue
        if n >= 100:
            V = bessel(n)[y]
            if V > 0 and V < (Bexact if Bexact is not None else D(best)):
                out.append(n); best = float(V); Bexact = V
        elif v > 0 and (best is None or v < best):
            out.append(n); best = v; Bexact = None
    return out

if __name__ == "__main__":
    a = greedy(0, 130000); b = greedy(1, 27200)
    dataJ = [1,2,6,12,21,37,40,84,128,172,882,1592,2302,3012,3722,4432,5142,5852,6562,7272,7982,8692,9402,10112,10822,11532,12242,12952,13662,14372,15082,15792,16502,17212,17922,18632,19342,20052,20762,21472]
    dataY = [1,10,26,29,70,73,117,161,183,893,1603,2313,3023,3733,4443,5153,5863,6573,7283,7993,8703,9413,10123,10833,11543,12253,12963,13673,14383,15093,15803,16513,17223,17933,18643,19353,20063,20773,21483]
    assert a[:len(dataJ)] == dataJ and b[:len(dataY)] == dataY; print("published terms reproduced")
    i = next(n for n in range(11, len(a)) if a[n] != 2 * a[n-1] - a[n-2])
    print("A046960: recurrence first fails at n =", i, ": a(n) =", a[i], "but 2a(n-1)-a(n-2) =", 2*a[i-1]-a[i-2])
    j = next(n for n in range(10, len(b)) if b[n] != 2 * b[n-1] - b[n-2])
    print("A046961: recurrence first fails at n =", j, ": a(n) =", b[j], "but 2a(n-1)-a(n-2) =", 2*b[j-1]-b[j-2])
    print("J_0(25732) =", +bessel(25732)[0].quantize(D(10)**-20), " J_0(26442) =", +bessel(26442)[0].quantize(D(10)**-20), " J_0(129725) =", bessel(129725)[0].quantize(D(10)**-20))
    print("Y_0(25743) =", bessel(25743)[1].quantize(D(10)**-20), " Y_0(26431) =", bessel(26431)[1].quantize(D(10)**-20), " Y_0(26453) =", bessel(26453)[1].quantize(D(10)**-20))
    assert bessel(26442)[0] < 0 and 0 < bessel(26431)[1] < bessel(25743)[1]
    for n in (882, 25732, 26442):
        s = J0_series(n); assert abs(s - bessel(n)[0]) < D(10)**-35; print("power series J_0(%d) = %s agrees" % (n, s.quantize(D(10)**-20)))
    assert i == 46 and a[i] == 129725 and j == 45 and b[j] == 26431
    print("OK: both conjectures are false")
