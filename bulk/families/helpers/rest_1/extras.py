# extras.py - the few sequences of the slice that are not a finite automaton of small size; the proofs are in METHOD.md. Exact integer arithmetic only.
import json,sys
from itertools import product
T='/workdir/tm/slices/rest_1.txt'; OUT=sys.argv[1]
spec={}
for l in open(T):
    p=l.rstrip('\n').split('|')
    if len(p)>=4:
        cl=[]
        for q in p[3].split(';'):
            h,rest=q.split(':'); vals=[]
            if '@' in rest:
                rest,v=rest.split('@'); vals=[(int(a.split('=')[0]),int(a.split('=')[1])) for a in v.split(',')]
            cl.append((int(h),[int(x) for x in rest.split(',')],vals))
        spec[p[0]]=(int(p[1]),[int(x) for x in p[2].split(',')],cl)
def finish(id,fam,a,upto,method,need):
    """a: dict n -> exact value for offset..upto; need: number of consecutive zero defects that suffices, counted from index 'first' on"""
    off,terms,cl=spec[id]; m=sum(1 for i,t in enumerate(terms) if a.get(off+i)==t); out=[]; ok=m==len(terms)
    first,zeros=need
    for k,(N,c,vals) in enumerate(cl):
        r=len(c); lo=max(N,off+r); bad=[n for n in range(N,upto+1) if n-r<off or a[n]!=sum(c[i]*a[n-1-i] for i in range(r))]
        good=not bad and all(a.get(n)==v for n,v in vals) and upto>=max(N,first+r)+zeros
        out.append({"claim":k,"order":r,"from":N,"status":"PROVED" if good else "FALSE" if bad else "UNDECIDED","how":"%d zero defects in a row, %d suffice"%(upto-max(N,first+r)+1,zeros)}); ok&=good
        if bad: out[-1]["fails_at"]=bad[0]
    line=json.dumps({"id":id,"family":fam,"method":method,"terms_checked":len(terms),"terms_matched":m,"claims":out,"status":"PROVED" if ok else "PARTIAL"},separators=(',',':'))
    print(line); open(OUT,'a').write(line+'\n')
# --- necklaces of prime length k: rotations other than the identity (and, for odd k, all reflections) fix no proper colouring, so a(n) = ((n-1)^k-(n-1))/(k or 2k): polynomial of degree k
for id,k,g in (("A208536",5,5),("A208537",7,7),("A208545",7,14)):
    a={}
    for n in range(1,60):
        x=(n-1)**k-(n-1); assert x%g==0; a[n]=x//g
    finish(id,"rest_1/necklaces",a,59,"Burnside: a(n)=((n-1)^%d-(n-1))/%d, a polynomial of degree %d"%(k,g,k),(1,k+1))
# --- A212802: a(n) = (1/5) prod_{h=1..4} (z_h^n - 1), z_h = 2 - zeta_5^h: roots of the recurrence are the 16 subset products of the z_h
def mul(x,y): # Z[zeta_5], basis 1,z,z^2,z^3
    t=[0]*7
    for i in range(4):
        for j in range(4): t[i+j]+=x[i]*y[j]
    for d in (6,5,4):
        c=t[d]; t[d]=0
        for e in range(1,5): t[d-e]-=c
    return tuple(t[:4])
def zpow(h):
    v=[0]*5; v[h%5]+=1; return tuple(v[i]-v[4] for i in range(4))
one=(1,0,0,0); z=[tuple(2*o-q for o,q in zip(one,zpow(h))) for h in range(1,5)]
a={}; pw=[one]*4
for n in range(1,70):
    pw=[mul(pw[i],z[i]) for i in range(4)]; t=one
    for w in pw: t=mul(t,tuple(p-o for p,o in zip(w,one)))
    assert t[1:]==(0,0,0) and t[0]%5==0; a[n]=t[0]//5
finish("A212802","rest_1/torus_eulerian_circuits",a,69,"BEST theorem and discrete Fourier transform: a(n)=(1/5)*prod_{h=1..4}((2-zeta_5^h)^n-1), a sum of 16 exponentials",(1,16))
# --- proportioned right triangles p:q in the (n+1)x(n+1) grid
for id,p,q in (("A190099",1,2),("A190102",1,3),("A189884",1,4),("A190112",2,3)):
    degD=4+2*q+q*q+2*(p*p+q*q); r=len(spec[id][2][0][1]); upto=2*degD+2*r+10; a={}
    for n in range(1,upto+1):
        R=n+1; s=0
        for x in range(1,R//p+1):
            if q*x>=R: break
            for y in range(0,R//q+1):
                W=p*x+q*y; H=max(p*y,q*x)
                if W<R and H<R: s+=(R-W)*(R-H)
        a[n]=8*s
    finish(id,"rest_1/proportioned_triangles",a,upto,"a(n)=8*sum_{x>=1,y>=0}(R-%dx-%dy)+(R-max(%dy,%dx))+, R=n+1; lattice points of rational cones, denominator of the generating function divides (1-t)^4(1-t^%d)^2(1-t^%d)(1-t^%d)^2, degree %d"%(p,q,p,q,q,q*q,p*p+q*q,degD),(degD+r,degD))
# --- A167238: partitions of a 2n x 2 grid into 4 connected regions of area n, counted by types (sequences of runs of equal rows) and run lengths
def a167238(top):
    types=[]
    def rec(seq,used,dead): # row = (left label, right label); labels in order of first appearance, left before right; dead = labels of finished regions
        if used==4: types.append(tuple(seq))
        l,r=seq[-1]
        for nl in range(min(used,3)+1):
            for nr in range(min(max(used,nl+1),3)+1):
                if (nl,nr)==(l,r) or nl in dead or nr in dead: continue
                if any(not((nl==g and l==g) or (nr==g and r==g)) for g in {nl,nr}&{l,r}): continue # a region present in both rows must share a column
                rec(seq+[(nl,nr)],max(used,nl+1,nr+1),dead|({l,r}-{nl,nr}))
    rec([(0,0)],1,frozenset()); rec([(0,1)],2,frozenset())
    def count(t,n): # positive integers y_i with sum_i y_i*(cells of region g in a row of run i) = n for every g
        A=[[(a==g)+(b==g) for (a,b) in t] for g in range(4)]; m=len(t); last=[max(i for i in range(m) if A[g][i]) for g in range(4)]
        def go(i,rem):
            if i==m: return int(not any(rem))
            gs=set(t[i]); mx=min(rem[g]//A[g][i] for g in gs); f=[g for g in gs if last[g]==i]
            if f:
                y,q=divmod(rem[f[0]],A[f[0]][i]); return go(i+1,[rem[h]-y*A[h][i] for h in range(4)]) if q==0 and 1<=y<=mx else 0
            return sum(go(i+1,[rem[h]-y*A[h][i] for h in range(4)]) for y in range(1,mx+1))
        return go(0,[n]*4)
    return max(map(len,types)),len(types),{n:sum(count(t,n) for t in types) for n in range(1,top+1)}
L,nt,a=a167238(37); assert L==7
finish("A167238","rest_1/ladder_partitions",a,37,"%d types of run sequences, at most 7 runs; for each type the run lengths are the interior lattice points of a dilated polytope with half-integral vertices: quasi-polynomial of degree <=6 and period 2 for n>=1"%nt,(1,14))
# --- A189894: isosceles right triangles in a 2n x (n+1) grid of points
a={}; degD=11
for n in range(1,61):
    s=0
    for x in range(1,2*n+1):
        for y in range(0,2*n+1-x):
            W=x+y; H=max(x,y)
            if W<2*n and H<n+1: s+=(2*n-W)*(n+1-H)
            if H<2*n and W<n+1: s+=(2*n-H)*(n+1-W)
    a[n]=2*s
if "A189894" in spec:
    r=len(spec["A189894"][2][0][1]); finish("A189894","rest_1/isosceles_right_triangles",a,60,"a(n)=2*sum_{x>=1,y>=0}((2n-x-y)+(n+1-max(x,y))+ + (2n-max(x,y))+(n+1-x-y)+); lattice points of rational cones, denominator of the generating function divides (1-t)^7(1-t^2)^2",(degD+r,degD))
