# Quasi-polynomial method (METHOD.md, section 2): a(n) = number of lattice points of n*P, P a rational polytope, or a signed sum of such counts.
import sys,json,subprocess,time
from fractions import Fraction
from math import gcd,lcm
from itertools import combinations
import numpy as np
S='/workdir'
spec={l.split('|')[0]:l.rstrip('\n').split('|') for l in open(S+'/tm/slices/nondecreasing_2.txt')}
class Rank:  # exact rank over Q by integer (fraction free) elimination
    def __init__(s): s.rows=[]
    def add(s,v):
        v=list(v)
        for p,r in s.rows:
            if v[p]:
                a,b=r[p],v[p]; v=[a*x-b*y for x,y in zip(v,r)]; g=0
                for x in v: g=gcd(g,x)
                if g>1: v=[x//g for x in v]
        for i,x in enumerate(v):
            if x: s.rows.append((i,v)); return
def phi(n): return sum(1 for i in range(1,n+1) if gcd(i,n)==1)
def degree_bound(points,full): # points: (den, integer vector den*(v,1)); returns D=sum phi(e) mu(e), mu(e) = 1+dim of the affine span of the points with e | den
    dens=sorted({d for d,_ in points}); E=sorted({e for d in dens for e in range(1,d+1) if d%e==0}); by={}
    for d,v in points: by.setdefault(d,[]).append(v)
    mu={}
    for e in E:
        R=Rank()
        for d in dens:
            if d%e==0:
                for v in by[d]:
                    if len(R.rows)>=full: break
                    R.add(v)
        mu[e]=len(R.rows)
    return sum(phi(e)*mu[e] for e in E),mu
def claims(a):
    out=[]
    for c in spec[a][3].split(';'):
        N,rest=c.split(':'); rest,_,v=rest.partition('@'); out.append((int(N),[int(x) for x in rest.split(',')],[tuple(int(y) for y in q.split('=')) for q in v.split(',')] if v else []))
    return out
def finish(a,fam,L,lo,D,method,out): # L: dict n->a(n) (quasi-polynomial on a range of consecutive n containing window), lo = first n from which the quasi-polynomial is valid
    off=int(spec[a][1]); T=[int(x) for x in spec[a][2].split(',')]; chk=[n for n in range(off,off+len(T)) if n in L]; ok=sum(L[n]==T[n-off] for n in chk); res=[]
    for k,(N,c,vals) in enumerate(claims(a)):
        r=len(c); ns=[n for n in sorted(L) if n-r>=lo and n-r in L]; bad=[n for n in ns if L[n]!=sum(c[i]*L[n-1-i] for i in range(r))]
        if len(ns)<D: st,how='UNDECIDED',f'only {len(ns)} of {D} defects computed'
        elif bad: st,how='FALSE',f'defect not 0 at {[n for n in bad if n>=N][:3]}'
        elif N-r<lo: st,how='UNDECIDED','range'
        else:
            st,how='PROVED',f'{len(ns)} zero defects in a row (n={ns[0]}..{ns[-1]}), needed {D}'
            for n,v in vals:
                if L.get(n)!=v: st,how='FALSE',f'initial value at {n}'
        res.append(dict(claim=k,order=r,**{'from':N},status=st,how=how))
    status='MODEL_MISMATCH' if ok<len(chk) or len(chk)<4 else 'PROVED' if all(x['status']=='PROVED' for x in res) else 'PARTIAL'
    line=json.dumps(dict(id=a,family=fam,terms_checked=len(chk),terms_matched=ok,method=method,claims=res,status=status),separators=(',',':')); print(line[:700],flush=True); open(out,'a').write(line+'\n')
def galley(a,m,c,out):
    t=time.time(); T=Fraction(m*(m+1),4); H=Fraction(m,2); pts=set()
    for free in combinations(range(1,m+1),c):
        rest=[i for i in range(1,m+1) if i not in free]
        for mask in range(1<<len(rest)):
            on=[rest[j] for j in range(len(rest)) if mask>>j&1]; s=sum(on)
            if c==1: p={free[0]:(T-s)/free[0]}
            else:
                x,y=free; q=(T-s-x*(H-len(on)))/(y-x); p={y:q,x:H-len(on)-q}
            if all(0<=z<=1 for z in p.values()):
                d=1
                for z in p.values(): d=lcm(d,z.denominator)
                v=[0]*(m+1); v[m]=d
                for i in on: v[i-1]=d
                for i,z in p.items(): v[i-1]=int(z*d)
                pts.add((d,tuple(v)))
    D,mu=degree_bound(sorted(pts),m-c+1); r=max(len(x[1]) for x in claims(a)); K=(D+r)//2+2; print(a,'vertices',len(pts),'mu',mu,'D',D,'r',r,'K',K,round(time.time()-t,1),'s',flush=True)
    if len(sys.argv)>1 and sys.argv[1]=='dry': return
    A=[int(x) for x in subprocess.run([S+'/tm/fam/nondecreasing_2/ehr',str(m),str(c),str(K)],capture_output=True,text=True).stdout.split()]; assert len(A)==K+1
    d=m-c; L={n:A[n] for n in range(K+1)}; L[-1]=0
    for n in range(2,K+3): L[-n]=(-1)**d*A[n-2]   # reciprocity: L(-n)=(-1)^d #interior points of nP = (-1)^d L(n-2)
    finish(a,'galley_ehrhart',L,-10**9,D,f'a(n) = number of lattice points of nP, P = {{p in [0,1]^{m}: sum i p_i = {T}'+(f', sum p_i = {H}' if c==2 else '')+f'}}: quasi-polynomial for all integers n (Ehrhart; a(-n)=(-1)^{d} a(n-2) by reciprocity), annihilated by a polynomial of degree {D} read off the vertices (METHOD.md section 2)',out)
if __name__=='__main__':
    out=sys.argv[2] if len(sys.argv)>2 else 'test6.jsonl'; only=set(sys.argv[3:])
    G=[('A225311',4,1),('A225312',5,1),('A225313',6,1),('A225314',7,1),('A225315',8,1),('A225346',6,2),('A225347',7,2),('A225348',8,2),('A225349',9,2),('A225350',10,2),('A225351',11,2),('A225352',12,2)]
    for a,m,c in G:
        if not only or a in only: galley(a,m,c,out)
