# First count of the ratio-1093 trios: dynamic programming over (product mod 1092, lcm of orders, size).
# usage: python3 gp_dp.py f1092.json
import json, sympy, math
from functools import reduce
import sys
d=json.load(open(sys.argv[1]))   # factordb answer for 2^1092-1
F=[(int(p),e) for p,e in d['factors']]
prod=1
for p,e in F: prod*=p**e
print("product == 2^1092-1:", prod==2**1092-1, " #distinct primes:",len(F))
SW=3317044064679887385961981
def mr(n,bases):
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in bases:
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
B13=[2,3,5,7,11,13,17,19,23,29,31,37,41]
big=[]
for p,e in F:
    if p<SW: assert mr(p,B13) or p in B13, p
    else: big.append(p); assert sympy.isprime(p)
print("primes beyond the deterministic Miller-Rabin range (BPSW-checked only):",big)
# orders
Q=[p for p,e in F if p not in (1093,)]
L={p:sympy.n_order(2,p) for p in Q}
print("orders all divide 1092:", all(1092%L[p]==0 for p in Q))
# DP: count subsets S (|S|>=2) of Q with prod S == 1 mod lcm(364, l_q (q in S))
divs=sympy.divisors(1092)
from collections import defaultdict
dp=defaultdict(int); dp[(1,1,0)]=1   # (w mod 1092, lcm, size capped at 2)
for q in Q:
    nd=defaultdict(int)
    for (r,l,s),c in dp.items():
        nd[(r,l,s)]+=c
        nd[(r*q%1092, l*L[q]//math.gcd(l,L[q]), min(s+1,2))]+=c
    dp=nd
tot=0
for (r,l,s),c in dp.items():
    if s>=2:
        m=364*l//math.gcd(364,l)
        if r%m==1%m: tot+=c
print("number of w (hence of geometric triples with ratio 1093):",tot)
print("number of subsets total 2^%d"%len(Q))
