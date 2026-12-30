# sequences from proven digit automata through unimodular cones
import json,re,sys,collections,os
from alg import *; from claims import *; from verify import load,W,C1,C2
from verify2 import ev,prove_equal
def lin(gens,shift): # forms for n,x,y : point = sum u_j gens[j] + shift
    return tuple((tuple(g[i] for g in gens),shift[i]) for i in range(3))
def cone_period(A,gens,get,box,Pmax=24):
    """find (P,K) for h(u)=Y(sum u_j g_j) from data and prove h(u+(K+P)e_j)=h(u+K e_j) for all u>=0 and all j"""
    import itertools
    d=len(gens); pts=list(itertools.product(range(box),repeat=d)); H={u:get(tuple(sum(u[j]*gens[j][i] for j in range(d)) for i in range(3))) for u in pts}
    for P in range(1,Pmax+1):
        k=0
        for u in pts:
            for j in range(d):
                if u[j]>=k and u[j]+P<box:
                    v=u[:j]+(u[j]+P,)+u[j+1:]
                    if H[u]!=H[v]: k=u[j]+1
            if k+2*P>box: break
        if k+2*P<=box:
            ok=True
            for j in range(d):
                s1=tuple((k+P)*gens[j][i] for i in range(3)); s2=tuple(k*gens[j][i] for i in range(3))
                if not prove_equal(A,lin(gens,s1),lin(gens,s2),d): ok=False; break
            if ok: return P,k
    return None
def farey(m):
    f={(0,1),(1,1)}
    for q in range(1,m+1):
        for p in range(0,q+1):
            if gcd(p,q)==1: f.add((p,q))
    s=sorted(f,key=lambda t:Fr(t[0],t[1])); return s
def lcm(a,b): return a*b//gcd(a,b)
