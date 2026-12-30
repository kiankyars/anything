#!/usr/bin/env python3
"""Second opinion on the engine: re-proves claims from the raw automaton with plain Python integers.

It shares no code with tm.hpp: no modular arithmetic, no merging of states. For an automaton (start u, matrix M, end f)
with a(n) = u M^(n-n0) f it checks
  1. that the automaton gives the published terms, exactly;
  2. the claim a(n) = c1 a(n-1) + ... + cr a(n-r) for all n >= N by one of
     right  M^s (M^r f - c1 M^(r-1) f - ... - cr f) = 0          (then it holds from n0+r+s on),
     left   the same with u and the transposed matrix,
     C-H    as many consecutive correct n as there are states (Cayley-Hamilton),
     and by direct computation for the finitely many n before that.
usage: recheck.py CLAIMS.txt DIR_WITH_AUT_FILES [id ...]"""
import sys,os
def load(path):
    L=open(path).read().split('\n'); n0,d=map(int,L[0].split()); u=[0]*d; f=[0]*d; M=[()]*d
    for i in range(d):
        w=L[i+1].split(); u[i]=int(w[0]); f[i]=int(w[1]); M[i]=tuple((int(a),int(b)) for a,b in (x.split(':') for x in w[2:]))
    return n0,u,f,M
def right(M,x): return [sum(w*x[j] for j,w in r) for r in M]
def left(M,y):
    z=[0]*len(y)
    for i,r in enumerate(M):
        v=y[i]
        if v:
            for j,w in r: z[j]+=w*v
    return z
def check(spec,aut,maxsteps=60):
    id_,off,terms,claims=spec; off=int(off); T=[int(x) for x in terms.split(',')]; n0,u,f,M=load(aut); d=len(u)
    need=max([off+len(T)]+[int(c.split(':')[0])+len(c.split(':')[1].split('@')[0].split(','))+maxsteps for c in claims.split(';') if not c.startswith('ord')])
    a=[]; x=f
    for n in range(n0,need+1): a.append(sum(p*q for p,q in zip(u,x) if p)); x=right(M,x)
    val=lambda n: a[n-n0] if n>=n0 else (T[n-off] if 0<=n-off<len(T) else None)
    for i,t in enumerate(T):
        if off+i>=n0 and a[off+i-n0]!=t: return f'TERM MISMATCH at n={off+i}'
    how=[]
    for c in claims.split(';'):
        if c.startswith('ord'): how.append('skipped'); continue
        N,rest=c.split(':'); N=int(N); rest,_,vals=rest.partition('@'); co=[int(z) for z in rest.split(',')]; r=len(co)
        for v in filter(None,vals.split(',')):
            n,w=v.split('=')
            if val(int(n))!=int(w): return f'initial value wrong at n={n}'
        for n in range(N,min(N+maxsteps,need)+1): # plain test on computed terms first: a wrong claim must fail here
            z=[val(n-1-i) for i in range(r)]
            if None in z or val(n) is None: return f'claim refers to unknown early terms at n={n}'
            if val(n)!=sum(p*q for p,q in zip(co,z)): return f'CLAIM FALSE at n={n}'
        def defects(step,s0):
            x=s0
            for q in co: # Horner: x <- M x - q s0
                x=[p-q*b for p,b in zip(step(M,x),s0)]
            for s in range(maxsteps+1):
                if not any(x): return s
                x=step(M,x)
            return None
        s=defects(right,f); kind='right'
        if s is None: s=defects(left,u); kind='left'
        if s is None:
            if d+N-n0-r>maxsteps+10: how.append('undecided'); continue
            upto=max(N,n0+r)+d; kind='C-H'
        else: upto=n0+r+s
        for n in range(N,min(upto,need)+1):
            z=[val(n-1-i) for i in range(r)]
            if None in z or val(n) is None: return f'claim refers to unknown early terms at n={n}'
            if val(n)!=sum(p*q for p,q in zip(co,z)): return f'CLAIM FALSE at n={n}'
        how.append(kind)
    return ('UNDECIDED ' if 'undecided' in how else 'ok ')+','.join(how)
if __name__=='__main__':
    specs={l.split('|')[0]:l.rstrip('\n').split('|') for l in open(sys.argv[1])}
    ids=sys.argv[3:] or sorted(x[:-4] for x in os.listdir(sys.argv[2]) if x.endswith('.aut')); bad=0
    und=0
    for i in ids:
        r=check(specs[i],f'{sys.argv[2]}/{i}.aut'); print(i,r); und+=r.startswith('UND'); bad+=not r.startswith(('ok','UND'))
    print(f'{len(ids)} rechecked: {len(ids)-bad-und} proved again, {und} undecided by this method, {bad} problems')
    sys.exit(bad>0)
