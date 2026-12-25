import re,subprocess
from fractions import Fraction
# independent transfer count of a(n) for |p(i)-p(i+1)| in {2,3}: brute-force Hamiltonian path DP for small n, then OEIS terms
def brute(n):
    adj=[[j for j in range(n) if abs(i-j) in (2,3)] for i in range(n)]
    from functools import lru_cache
    full=(1<<n)-1
    @lru_cache(None)
    def f(v,mask):
        if mask==full: return 1
        return sum(f(w,mask|1<<w) for w in adj[v] if not mask>>w&1)
    return sum(f(v,1<<v) for v in range(n))
b=[None]+[brute(n) for n in range(1,23)]
print(b[1:])
c=[2,-1,1,-1,4,-6,1,-2,1,-5,5,1,3,1,3,-1,0,-1,-1,-1]
for n in (21,22):
    print(n,b[n],sum(c[i]*b[n-1-i] for i in range(20)))
