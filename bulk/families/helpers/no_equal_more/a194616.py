# denominators of the vertices of P_I = {x in [0,1]^6 : hyperplanes of I}, I a subset of the six "average" equations of the lower triangle of a 3X3 array
from fractions import Fraction as Fr
from itertools import product,combinations
from math import lcm
# cells: e=(0,0) a=(1,0) b=(1,1) c=(2,0) d=(2,1) f=(2,2); edges e-a, a-b, a-c, b-d, c-d, d-f
idx=dict(e=0,a=1,b=2,c=3,d=4,f=5); ed=[('e','a'),('a','b'),('a','c'),('b','d'),('c','d'),('d','f')]
nb=[[] for _ in range(6)]
for u,v in ed: nb[idx[u]].append(idx[v]); nb[idx[v]].append(idx[u])
H=[]
for i in range(6):
    h=[0]*6; h[i]=len(nb[i])
    for j in nb[i]: h[j]-=1
    H.append(h)
def solve(rows,rhs,n):
    M=[[Fr(x) for x in r]+[Fr(b)] for r,b in zip(rows,rhs)]; r=0; piv=[]
    for c in range(n):
        p=next((i for i in range(r,len(M)) if M[i][c]!=0),None)
        if p is None: return None
        M[r],M[p]=M[p],M[r]; q=M[r][c]; M[r]=[x/q for x in M[r]]
        for i in range(len(M)):
            if i!=r and M[i][c]!=0:
                t=M[i][c]; M[i]=[x-t*y for x,y in zip(M[i],M[r])]
        r+=1
    if any(M[i][n]!=0 for i in range(r,len(M))): return None
    return [M[i][n] for i in range(n)]
L=1; per={}
for m in range(64):
    I=[i for i in range(6) if m>>i&1]; l=1
    for s in product((None,0,1),repeat=6): # some coordinates fixed to 0 or 1, the others free
        free=[i for i in range(6) if s[i] is None]
        if len(free)>len(I): continue
        if not free: 
            continue
        rows=[[H[i][j] for j in free] for i in I]; rhs=[-sum(H[i][j]*s[j] for j in range(6) if s[j] is not None) for i in I]
        x=solve(rows,rhs,len(free))
        if x is None or any(v<0 or v>1 for v in x): continue
        for v in x: l=lcm(l,v.denominator)
    per[m]=l; L=lcm(L,l)
print('lcm of all vertex denominators',L,sorted(set(per.values())))
