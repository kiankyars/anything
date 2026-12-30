# A104863: a(n) = floor(sqrt(a(n-1)^2 + a(n-2)^2)), a(1)=10, a(2)=30.
# Conjecture (R. Stephan, Nov 15 2010): for n>=17, a(n) = a(n-2) + a(n-4) + 1; then for m>5,
# a(2m+1) = 4F(m)+25F(m+1)+1, a(2m+2) = 8F(m)+30F(m+1)+1.
# Verifies: literal recurrence fails at n=17; the "-1" recurrence (which the Fibonacci
# formulas actually satisfy) and the Fibonacci formula fail at n=33 (a(33)=43873, formula 43874).
from math import isqrt
from decimal import Decimal, getcontext
getcontext().prec = 60
a = {1: 10, 2: 30}
for n in range(3, 34):
    s = a[n-1]**2 + a[n-2]**2
    q = isqrt(s)
    assert q*q <= s < (q+1)**2
    # second, independent method: high-precision decimal sqrt
    assert int(Decimal(s).sqrt()) == q
    a[n] = q
data = [10,30,31,43,53,68,86,109,138,175,222,282,358,455,578,735,935,1189,1512,1923,2446,3111,3957,5033,6402,8143,10358,13175,16759,21317,27116,34491,43873]
assert [a[n] for n in range(1, 34)] == data
F = [0, 1]
for _ in range(40): F.append(F[-1] + F[-2])
print("n=17: a =", a[17], " a(15)+a(13)+1 =", a[15] + a[13] + 1)
print("n=33: a =", a[33], " a(31)+a(29)-1 =", a[31] + a[29] - 1, " 4F(16)+25F(17)+1 =", 4*F[16] + 25*F[17] + 1)
assert a[17] != a[15] + a[13] + 1
assert a[33] != a[31] + a[29] - 1 and a[33] != 4*F[16] + 25*F[17] + 1
assert all(a[n] == a[n-2] + a[n-4] - 1 for n in range(17, 33))  # corrected form holds up to n=32
print("DISPROVED")
