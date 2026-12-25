#!/usr/bin/env python3
"""Derives the order-6 homogeneous recurrence of A367537 by eliminating the helper sequence e(n).  Needs sympy, ~2 s."""
from sympy import symbols, Matrix, factor, cancel, together, lcm, denom, expand, gcd, Poly, S
n=symbols('n')
# e(m+1) = -4m e(m) - 2m(2m-3) e(m-1) + 8m(m-1) e(m-2)
# express e(n+j) in basis (e(n), e(n-1), e(n-2)) ; also need e(n-3) for g(n): solve backwards
def step(m): return (-4*m, -2*m*(2*m-3), 8*m*(m-1))
vec={0:(S(1),S(0),S(0)),-1:(S(0),S(1),S(0)),-2:(S(0),S(0),S(1))}
for j in range(0,3):
    m=n+j; c=step(m)
    vec[j+1]=tuple(expand(c[0]*vec[j][k]+c[1]*vec[j-1][k]+c[2]*vec[j-2][k]) for k in range(3))
# e(n-3) from e(n) = step(n-1)
m=n-1; c=step(m)
vec[-3]=tuple(cancel(((1 if k==0 else 0)-c[0]*vec[-1][k]-c[1]*vec[-2][k])/c[2]) for k in range(3))
def g(j):  # g(n+j) = e(N)-2N e(N-1)-12N(N-1)e(N-2)-16N(N-1)(N-2)e(N-3), N=n+j
    N=n+j; co=(1,-2*N,-12*N*(N-1),-16*N*(N-1)*(N-2))
    return [cancel(sum(co[i]*vec[j-i][k] for i in range(4))) for k in range(3)]
G=[g(j) for j in range(4)]
M=Matrix([[G[j][k] for j in range(4)] for k in range(3)])
ns=M.nullspace()[0]
ns=[cancel(x) for x in ns]; L=1
for x in ns: L=lcm(L,denom(together(x)))
c=[cancel(x*L) for x in ns]; gg=0
for x in c: gg=gcd(gg,x)
c=[factor(cancel(x/gg)) for x in c]
print('g recurrence (coeffs of g(n),g(n+1),g(n+2),g(n+3)):',c)
# homogeneous recurrence for a: sum_i c_i(n) [a(N)-2N(2N-1)a(N-1)-12N(N-1)a(N-2)-16N(N-1)(N-2)a(N-3)], N=n+i
co={}
for i in range(4):
    N=n+i
    for sh,v in ((0,1),(1,-2*N*(2*N-1)),(2,-12*N*(N-1)),(3,-16*N*(N-1)*(N-2))):
        co[i-sh]=expand(co.get(i-sh,0)+c[i]*v)
for k in sorted(co,reverse=True): print('a(n%+d):'%k, factor(co[k].subs(n,n+3)),'  [shifted n->n+3 => a(n+%d)]'%(k+3))
