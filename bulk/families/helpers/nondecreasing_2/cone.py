# Quasi-polynomial method for sorted 0/1 lines with UNBOUNDED cross sums (METHOD.md, section 3).
#   A matrix with t lines (0/1 vectors of length k) in nondecreasing lexicographic order is given by the multiplicities m_v (v=0..2^k-1, sum m_v = t).
#   Cross order (lexicographically nondecreasing): for every adjacent pair of positions the first present v whose bits differ there has bits (0,1).
#   Line sums monotone: popcount monotone over the present v in increasing order.  Cross sums monotone: g_j = gdir*(s_{j+1}-s_j) >= 0, s_j = sum m_v*bit_j(v).
import sys,json
import numpy as np
from math import gcd
from itertools import combinations
sys.argv=[sys.argv[0]]+sys.argv[1:]
from importlib.util import spec_from_file_location,module_from_spec
_sp=spec_from_file_location('quasi','/workdir/tm/fam/nondecreasing_2/quasi.py'); Q=module_from_spec(_sp); _sp.loader.exec_module(Q)
def bits(v,k): return [v>>(k-1-j)&1 for j in range(k)]
def rays(k,gdir): # extreme rays of {m>=0, g_j(m)>=0}: supports of size s with s-1 active g's whose restriction to the support has a one-dimensional kernel spanned by a positive vector
    V=range(1<<k); g=[[gdir*(bits(v,k)[j+1]-bits(v,k)[j]) for v in V] for j in range(k-1)]; R=set()
    for s in range(1,k+1):
        for sup in combinations(V,s):
            for act in combinations(range(k-1),s-1):
                M=[[g[j][v] for v in sup] for j in act]; ker=kernel1(M,s)
                if ker is None: continue
                if all(x<0 for x in ker): ker=[-x for x in ker]
                if not all(x>0 for x in ker): continue
                if any(sum(g[j][v]*x for v,x in zip(sup,ker))<0 for j in range(k-1)): continue
                u=[0]*(1<<k)
                for v,x in zip(sup,ker): u[v]=x
                R.add(tuple(u))
    return R
def kernel1(M,s): # primitive integer vector spanning the kernel if it is one-dimensional, else None (s<=4, minors)
    from fractions import Fraction
    A=[[Fraction(x) for x in r] for r in M]; piv=[]; r=0
    for c in range(s):
        p=next((i for i in range(r,len(A)) if A[i][c]!=0),None)
        if p is None: continue
        A[r],A[p]=A[p],A[r]; A[r]=[x/A[r][c] for x in A[r]]
        for i in range(len(A)):
            if i!=r and A[i][c]!=0: A[i]=[x-A[i][c]*y for x,y in zip(A[i],A[r])]
        piv.append(c); r+=1
    if s-r!=1: return None
    f=next(c for c in range(s) if c not in piv); x=[Fraction(0)]*s; x[f]=Fraction(1)
    for i,c in enumerate(piv): x[c]=-A[i][f]
    d=1
    for y in x: d=d*y.denominator//gcd(d,y.denominator)
    z=[int(y*d) for y in x]; h=0
    for y in z: h=gcd(h,y)
    return [y//h for y in z]
def count(k,N,popdir,lex,gdir): # exact numbers of matrices with t=0..N lines; numpy int64, total <= binomial(N+2^k-1,2^k-1) < 2^63
    from math import comb
    assert comb(N+2**k-1,2**k-1)<2**62
    shape=(N+1,)+(2*N+1,)*(k-1); z=np.zeros(shape,np.int64); z[(0,)+(N,)*(k-1)]=1; st={(0,None):z} # key: decided pairs, popcount of the last present line; index: t, s_{j+1}-s_j + N
    for v in range(1<<k):
        b=bits(v,k); pc=sum(b); de=[b[j+1]-b[j] for j in range(k-1)]; add={}
        for (tie,last),f in st.items():
            if popdir and last is not None and (pc-last)*popdir<0: continue
            t2=tie; ok=True
            if lex:
                for j in range(k-1):
                    if not tie>>j&1 and de[j]:
                        if de[j]<0: ok=False
                        t2|=1<<j
            if not ok: continue
            key=(t2,pc if popdir else 0); add[key]=add[key]+f if key in add else f.copy()
        def shift(x): # one more line v: index t+1, differences + de
            y=np.zeros_like(x[0]); src=[slice(None)]*(k-1); dst=[slice(None)]*(k-1)
            for j,d in enumerate(de):
                if d==1: src[j]=slice(0,-1); dst[j]=slice(1,None)
                elif d==-1: src[j]=slice(1,None); dst[j]=slice(0,-1)
            return y,tuple(src),tuple(dst)
        for key,f in add.items():
            h=np.zeros(shape,np.int64); y,src,dst=shift(f)
            for t in range(1,N+1): h[t][dst]=f[t-1][src]+h[t-1][src]
            st[key]=st[key]+h if key in st else h
    cut=(slice(N,None) if gdir>0 else slice(0,N+1),)*(k-1); tot=sum(f for f in st.values()); return [int(tot[t][cut].sum()) for t in range(N+1)]
J={'A266357':(3,1,1,1,0),'A266423':(3,0,1,1,0),'A266465':(3,0,1,-1,0),'A266542':(3,-1,1,-1,0),'A266930':(3,1,1,-1,0),'A266936':(3,-1,1,1,0),'A233302':(3,0,0,1,1),
   'A266543':(4,-1,1,-1,0),'A266931':(4,1,1,-1,0),'A266937':(4,-1,1,1,0)} # id: k, line sum direction, cross lex order?, cross sum direction, shift (t=n+shift)
if __name__=='__main__':
    out=sys.argv[2]
    for a in sys.argv[3:]:
        k,pd,lex,gd,sh=J[a]; R=rays(k,gd); pts=[(sum(u),tuple(u)) for u in R]; D,mu=Q.degree_bound(pts,1<<k); cl=Q.claims(a); r=max(len(c[1]) for c in cl); N=max(D+r+2,max(c[0] for c in cl)+D+1)+sh; print(a,'rays',len(R),'mu',mu,'D',D,'r',r,'N',N,flush=True)
        if sys.argv[1]=='dry': continue
        c=count(k,N,pd,lex,gd); L={t-sh:c[t] for t in range(1,N+1)} # valid for t>=1
        Q.finish(a,'sorted_lines_cone',L,1-sh,D,f'lines sorted, multiplicities m_v of the {2**k} possible lines; signed sum of Ehrhart functions of faces of the cone m>=0, cross sum inequalities; quasi-polynomial for t>=1 lines annihilated by a polynomial of degree {D} read off the extreme rays (METHOD.md section 3)',out)
