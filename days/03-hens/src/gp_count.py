# Count the trios (w, 1093w, 1093^2 w) of Poulet numbers by meet-in-the-middle over the prime factors of
# 2^1092-1, and check the rule against genuine Fermat tests.  (fac1092.py-style DP is the other method.)
# usage: python3 gp_count.py f1092.json
import json, math, numpy as np, sympy, itertools
import sys
d=json.load(open(sys.argv[1]))   # factordb answer for 2^1092-1
Q=sorted(int(p) for p,e in d['factors'] if int(p)!=1093)
L={q:int(sympy.n_order(2,q)) for q in Q}
# --- method 2: meet in the middle with explicit enumeration of all subsets of each half ---
def enum(half):
    R=np.array([1],dtype=np.int64); Lc=np.array([1],dtype=np.int64); S=np.array([0],dtype=np.int64)
    for q in half:
        R=np.concatenate([R,(R*(q%1092))%1092]); Lc=np.concatenate([Lc,np.lcm(Lc,L[q])]); S=np.concatenate([S,np.minimum(S+1,2)])
    return R,Lc,S
A=Q[0::2]; B=Q[1::2]
RA,LA,SA=enum(A); RB,LB,SB=enum(B)
print("subsets per half:",len(RA),len(RB))
divs=sorted(set(LA.tolist())|set(LB.tolist()))
def hist(R,Lc,S):
    H={}
    for l in divs:
        for s in range(3):
            m=(Lc==l)&(S==s)
            if m.any(): H[(l,s)]=np.bincount(R[m],minlength=1092)
    return H
HA=hist(RA,LA,SA); HB=hist(RB,LB,SB)
tot=0
for (la,sa),ha in HA.items():
    for (lb,sb),hb in HB.items():
        if sa+sb<2: continue
        m=math.lcm(364,la,lb)
        fa=np.bincount(np.arange(1092)%m,weights=ha,minlength=m); fb=np.bincount(np.arange(1092)%m,weights=hb,minlength=m)
        for x in range(m):
            if fa[x]==0 or math.gcd(x,m)!=1: continue
            tot+=int(fa[x])*int(fb[pow(x,-1,m)])
print("method 2 (meet-in-the-middle) count:",tot)
# --- brute force with genuine Fermat tests on the 16 smallest primes (checks the characterisation) ---
def psp(n): return n>3 and n%2 and pow(2,n-1,n)==1 and not sympy.isprime(n)
small=Q[:16]; cnt_bf=0; cnt_rule=0
for k in range(2,len(small)+1):
    for S in itertools.combinations(small,k):
        w=math.prod(S)
        bf = psp(w) and psp(1093*w) and psp(1093*1093*w)
        m=math.lcm(364,*[L[q] for q in S]); rule = (w%m==1)
        assert bf==rule, S
        cnt_bf+=bf
print("brute force on 16 smallest primes: triples =",cnt_bf," (rule agrees on all",2**16-17,"subsets)")
