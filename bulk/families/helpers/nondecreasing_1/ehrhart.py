import sys,json,re,math
from fractions import Fraction as Fr
from itertools import combinations,product
import numpy as np
def phi(n): return sum(1 for i in range(1,n+1) if math.gcd(i,n)==1)
def multis(dens,dim):  # e -> bound for the multiplicity of the primitive e-th roots of unity
    r={}
    for D in set(dens):
        for e in range(1,D+1):
            if D%e==0: r[e]=min(dim+1,sum(1 for x in dens if x%e==0))
    return r
def lub(*ms):
    r={}
    for m in ms:
        for e,v in m.items(): r[e]=max(r.get(e,0),v)
    return r
def deg(m): return sum(phi(e)*v for e,v in m.items())
def chain_vertices(weights_chains,signs=None,lo=-1):
    # chains: list of lists of weights (a chain x1<=x2<=...); box [lo,1]; sum w x = 0. A vertex: every block of equal neighbours is at lo or 1 except at most one free block
    opts=[]
    for ch in weights_chains:
        n=len(ch); o=[]
        for i in range(n+1):
            for j in range(i,n+1): # x[0..i)=lo, x[i..j) free common value, x[j..n)=1
                o.append((lo*sum(ch[:i])+sum(ch[j:]),sum(ch[i:j]),(i,j)))
        opts.append(o)
    V=set()
    for c in product(*opts):
        fr=[t for t in c if t[2][0]<t[2][1]]
        if len(fr)>1: continue
        S=sum(t[0] for t in c)
        if not fr:
            if S==0: V.add((tuple(t[2] for t in c),Fr(0),1))
        else:
            if fr[0][1]==0: continue
            v=Fr(-S,fr[0][1])
            if lo<=v<=1:
                if v==lo or v==1: continue # already listed without a free block
                V.add((tuple(t[2] for t in c),v,v.denominator))
    return [x[2] for x in V]
def alt_vertices(k):
    V={}
    for cut in product([0,1],repeat=k-1):
        bl=[]; s=0
        for i in range(k):
            if i==k-1 or cut[i]: bl.append((s,i+1)); s=i+1
        for free in [None]+list(range(len(bl))):
            for vals in product([-1,1],repeat=len(bl)-(free is not None)):
                it=iter(vals); x=[None]*k; S=0
                for b,(a,c) in enumerate(bl):
                    if b!=free:
                        v=next(it); S+=v*(c-a)
                        for i in range(a,c): x[i]=Fr(v)
                if free is None:
                    if S: continue
                else:
                    a,c=bl[free]; v=Fr(-S,c-a)
                    for i in range(a,c): x[i]=v
                if any(abs(v)>1 for v in x): continue
                if all((x[i]<=x[i+1]) if i%2==0 else (x[i]>=x[i+1]) for i in range(k-1)):
                    V[tuple(x)]=math.lcm(*[v.denominator for v in x])
    return list(V.values())
def bfs_vertices(cols,b): # basic feasible solutions of sum c_j cols[j] = b, c>=0
    m=len(b); V={}
    def solve(M,b):
        n=len(M[0]); A=[list(map(Fr,r))+[Fr(t)] for r,t in zip(M,b)]; piv=[]; r=0
        for c in range(n):
            p=next((i for i in range(r,len(A)) if A[i][c]!=0),None)
            if p is None: return None
            A[r],A[p]=A[p],A[r]; q=A[r][c]; A[r]=[v/q for v in A[r]]
            for i in range(len(A)):
                if i!=r and A[i][c]!=0: f=A[i][c]; A[i]=[u-f*v for u,v in zip(A[i],A[r])]
            r+=1
        if any(A[i][n]!=0 for i in range(r,len(A))): return None
        return [A[i][n] for i in range(n)]
    for s in range(1,m+1):
        for S in combinations(range(len(cols)),s):
            x=solve([[cols[j][i] for j in S] for i in range(m)],b)
            if x and all(v>0 for v in x): V[tuple(zip(S,x))]=math.lcm(*[v.denominator for v in x])
    return list(V.values())
def rank(M):
    A=[list(map(Fr,r)) for r in M]; r=0
    for c in range(len(A[0])):
        p=next((i for i in range(r,len(A)) if A[i][c]!=0),None)
        if p is None: continue
        A[r],A[p]=A[p],A[r]
        for i in range(r+1,len(A)):
            f=A[i][c]/A[r][c]; A[i]=[u-f*v for u,v in zip(A[i],A[r])]
        r+=1
    return r
# ---- direct counts, straight from the definitions
def multiset_counts(k,Nmax,maxmult,nonzero): # number of multisets of k integers in -N..N, sum 0, each value at most maxmult times; N=0..Nmax
    R=k*Nmax; DT=np.int64 if math.comb(2*Nmax+k,k)<2**60 else object; f=[np.zeros(2*R+1,dtype=DT) for _ in range(k+1)]; f[0][R]=1 # int64 is safe: every entry is at most C(2N+k,k)
    def add(v):
        nonlocal f
        g=[a.copy() for a in f]
        for t in range(1,min(maxmult,k)+1):
            sh=t*v
            for j in range(t,k+1):
                s=np.zeros(2*R+1,dtype=DT)
                if abs(sh)<=2*R:
                    if sh>=0: s[sh:]=f[j-t][:2*R+1-sh]
                    else: s[:sh]=f[j-t][-sh:]
                g[j]=g[j]+s
        f=g
    if not nonzero: add(0)
    out=[int(f[k][R])]
    for N in range(1,Nmax+1): add(N); add(-N); out.append(int(f[k][R]))
    return out
def alternating(k,n,gap): # sequences in -n..n, sum 0, x0<x1>x2<... with |difference|>=gap; times 2 for the other start
    R=k*n; W=2*n+1; f=np.zeros((W,2*R+1),dtype=np.int64)
    for i in range(W): f[i,i-n+R]=1
    for p in range(1,k):
        g=np.zeros_like(f)
        if p%2: c=np.cumsum(f,axis=0); src=lambda i:c[i-gap] if i-gap>=0 else None
        else: c=np.cumsum(f[::-1],axis=0)[::-1]; src=lambda i:c[i+gap] if i+gap<W else None
        for i in range(W):
            s=src(i)
            if s is None: continue
            v=i-n
            if v>=0: g[i,v:]=s[:2*R+1-v]
            else: g[i,:v]=s[-v:]
        f=g
    return 2*int(f[:,R].sum())
def poly_vertices(eqs,ineqs,nv): # {x: eqs = 0, a.x+b>=0 for (a,b) in ineqs}: all vertices by brute force; returns denominators
    V={}; m=nv-rank(eqs) if eqs else nv
    for S in combinations(range(len(ineqs)),m):
        A=[list(map(Fr,e))+[Fr(0)] for e in eqs]+[list(map(Fr,ineqs[i][0]))+[Fr(-ineqs[i][1])] for i in S]; r=0; ok=True
        for c in range(nv):
            p=next((i for i in range(r,len(A)) if A[i][c]!=0),None)
            if p is None: ok=False; break
            A[r],A[p]=A[p],A[r]; q=A[r][c]; A[r]=[v/q for v in A[r]]
            for i in range(len(A)):
                if i!=r and A[i][c]!=0: f=A[i][c]; A[i]=[u-f*v for u,v in zip(A[i],A[r])]
            r+=1
        if not ok or any(A[i][nv]!=0 for i in range(r,len(A))): continue
        x=[A[i][nv] for i in range(nv)]
        if all(sum(a*v for a,v in zip(h[0],x))+h[1]>=0 for h in ineqs): V[tuple(x)]=math.lcm(*[v.denominator for v in x])
    return list(V.values()),m
def averages(k,n): # x_0..x_{k-1} in 0..n with nondecreasing running average: i*x_i >= x_0+...+x_{i-1}
    f={x:1 for x in range(n+1)}
    for i in range(1,k):
        g={}
        for S,c in f.items():
            for x in range(-(-S//i),n+1): g[S+x]=g.get(S+x,0)+c
        f=g
    return sum(f.values())
def size_counts(vals,wt,nmax,ok=None,extra=None): # multisets of n elements of vals with sum wt = 0; extra=(weights,limit per element,strict)
    from collections import defaultdict
    L=nmax; f={ (0,0,0):1 }
    out=[0]*(nmax+1)
    # generating function in (size, sum, square sum)
    cur={}; cur[(0,0)]=np.array([1]+[0]*0,dtype=object)
    return None
specs={}
for l in open('../../slices/nondecreasing_1.txt'):
    p=l.rstrip('\n').split('|'); cl=[]
    for q in p[3].split(';'):
        h=q.index(':'); N=int(q[:h]); r=q[h+1:]; vals=[]
        if '@' in r: r,v=r.split('@'); vals=[tuple(map(int,t.split('='))) for t in v.split(',')]
        cl.append((N,list(map(int,r.split(','))),vals))
    specs[p[0]]=(int(p[1]),list(map(int,p[2].split(','))),cl)
names=dict(l.rstrip('\n').split('\t') for l in open('../../slices/nondecreasing_1.names'))
OUT='/workdir/out/mass/nondecreasing_1.jsonl'
def finish(id,fam,a,first,ndom,B,method,out):
    # a(n) for n>=first given by the list a (direct count); quasi-polynomial with annihilator of degree B for n>=ndom
    off,terms,claims=specs[id]; val=lambda n:a[n-first]; last=first+len(a)-1
    chk=[(n,t) for n,t in enumerate(terms,off) if first<=n<=last]; mt=sum(val(n)==t for n,t in chk)
    rec=dict(id=id,family=fam,terms_checked=len(chk),terms_matched=mt)
    if mt!=len(chk) or len(chk)<4:
        rec['first_mismatch']=next((n for n,t in chk if val(n)!=t),None); rec['status']='MODEL_MISMATCH'
    else:
        cs=[]
        for i,(N,c,vals) in enumerate(claims):
            r=len(c); end=max(N,ndom+r)+B-1; st='PROVED'; how='quasi-polynomial for n>=%d, annihilator of degree <= %d; defect 0 for n=%d..%d'%(ndom,B,N,end); fa=None
            if end>last: st='UNDECIDED'; how='not enough terms computed'
            else:
                for n in range(N,end+1):
                    if n-r<first: st='FALSE'; how='recurrence reaches before the first term'; fa=n; break
                    if val(n)!=sum(c[j]*val(n-1-j) for j in range(r)): st='FALSE'; how='defect is not 0'; fa=n; break
                for n,v in vals:
                    if st=='PROVED' and val(n)!=v: st='FALSE'; how='initial value'; fa=n
            d=dict(claim=i,order=r,**{'from':N},status=st,how=how)
            if fa is not None: d['fails_at']=fa
            cs.append(d)
        rec['claims']=cs; rec['method']=method; rec['status']='PROVED' if all(c['status']=='PROVED' for c in cs) else 'PARTIAL'
    s=json.dumps(rec,separators=(',',':')); print(s[:400],flush=True)
    if out: open(OUT,'a').write(s+'\n')
def need(id,B,ndom): return max([max(N,ndom+len(c))+B+2 for N,c,_ in specs[id][2]]+[specs[id][0]+len(specs[id][1])-1])
def U(k): # multiplicities for U_k(m)=#{c>=0: sum c=m, sum (2j-k)c_j=0}
    d=[]
    for i in range(k+1):
        for j in range(i,k+1):
            if i==j and 2*i==k: d.append(1)
            if 2*i<k<2*j: d.append((2*j-2*i)//math.gcd(2*j-k,k-2*i))
    return multis(d,k-1)
def half(m): # subsequence of even step: the root z goes to z^2
    r={}
    for e,v in m.items(): f=e if e%2 else e//2; r[f]=max(r.get(f,0),v)
    return r
def run(id,out):
    nm=names[id]
    m=re.match(r'Number of (nondecreasing|strictly increasing) arrangements of (\d+) (nonzero )?numbers in -\(n\+(\d+)\)\.\.\(n\+(\d+)\) with sum zero( and not more than two numbers equal)?\.?$',nm)
    if m:
        k=int(m[2]); e=int(m[4]); strict=m[1][0]=='s'; nz=bool(m[3]); two=bool(m[6])
        ms=[half(U(k))]
        if nz: ms=[half(U(j)) for j in range(1 if strict else k-1,k+1)]
        if two:
            ms.append(multis(chain_vertices([[3],[1]*(k-3)]),k-3))
            if k>=6: ms.append(multis(chain_vertices([[3,3],[1]*(k-6)]),k-5)); ms.append(multis(chain_vertices([[6],[1]*(k-6)]),k-6))
        B=deg(lub(*ms)); first=specs[id][0]; ndom=max(first,(k-1+1)//2-e if strict else -e); n1=need(id,B,ndom)
        a=multiset_counts(k,n1+e,1 if strict else 2 if two else k,nz)
        return finish(id,'sum_zero_fixed_size',a[first+e:],first,ndom,B,'Ehrhart quasi-polynomial, see METHOD.md section 1',out)
    m=re.match(r'Number of -n\.\.n arrays x\(0\.\.(\d+)\) of (\d+) elements with zero sum(, adjacent elements differing by more than one,)? and elements alternately (strictly )?increasing and (strictly )?decreasing\.?$',nm)
    if m:
        k=int(m[2]); gap=2 if m[3] else 1; B=deg(multis(alt_vertices(k),k-1)); first=specs[id][0]; ndom=0 if gap==1 else 1 if k%2==0 else 3; ndom=max(first,ndom); n1=need(id,B,ndom)
        a=[alternating(k,n,gap) for n in range(first,n1+1)]
        return finish(id,'alternating_zero_sum',a,first,ndom,B,'Ehrhart quasi-polynomial, see METHOD.md section 2',out)
    m=re.match(r'Number of arrays of (\d+) nondecreasing integers in -n\.\.n with sum zero and equal numbers greater than zero and less than zero\.?$',nm)
    if m:
        k=int(m[1]); h=k//2; ms=[{1:1}]+[multis(chain_vertices([[1]*p,[-1]*p],lo=0),2*p-1) for p in range(1,h+1)]; B=deg(lub(*ms)); first=1; n1=need(id,B,1)
        # f[p][s] = number of p-multisets of 1..n with sum s
        f=[dict() for _ in range(h+1)]; f=[np.zeros(h*n1+1,dtype=object) for _ in range(h+1)]; f[0][0]=1; a=[]
        for n in range(1,n1+1):
            for p in range(1,h+1): f[p][n:]=f[p][n:]+f[p-1][:h*n1+1-n]
            a.append(int(sum((f[p]*f[p]).sum() for p in range(h+1))))
        return finish(id,'equal_signs_fixed_size',a,1,1,B,'Ehrhart quasi-polynomial, see METHOD.md section 3',out)
    m=re.match(r'Number of arrays of 2n nondecreasing integers in -(\d+)\.\.(\d+) with sum zero and equal numbers greater than zero and less than zero\.?$',nm)
    if m:
        q=int(m[1]); cols=[(1,0,i) for i in range(q)]+[(0,1,-i) for i in range(q)]; dim=2*q-rank([[c[i] for c in cols] for i in range(3)]); mm=multis(bfs_vertices(cols,(1,1,0)),dim); mm[1]+=1; B=deg(mm); n1=need(id,B,1)
        f=[np.zeros(q*n1+1,dtype=object) for _ in range(n1+1)]; f[0][0]=1
        for v in range(1,q+1):
            for p in range(1,n1+1): f[p][v:]=f[p][v:]+f[p-1][:q*n1+1-v]
        b=[int((x*x).sum()) for x in f]; a=[]; s=b[0]
        for n in range(1,n1+1): s+=b[n]; a.append(s)
        return finish(id,'equal_signs_growing',a,1,1,B,'Ehrhart quasi-polynomial, see METHOD.md section 4',out)
    m=re.match(r'Number of nondecreasing (?:arrangements of n numbers|strings of numbers \(x\(i\), i=1\.\.n\)|strings of numbers x\(i=1\.\.n\)) in -(\d+)\.\.(\d+) with (sum zero|sum x\(i\)\^3 equal to 0)( and sum of squares (not greater|less) than (?:n\*(\d+)/(\d+)|(\d+)n))?\.?$',nm)
    if m:
        q=int(m[1]); V=list(range(-q,q+1)); w=[v**3 if 'x(i)^3' in m[3] else v for v in V]; first=1
        if m[4]:
            T=int(m[8]) if m[8] else Fr(int(m[6]),int(m[7])); assert T==int(T); T=int(T); less=m[5]=='less'
            cols=[(1,w[i],V[i]**2) for i in range(len(V))]+[(0,0,1)]; b=(1,0,T)
        else: cols=[(1,x) for x in w]; b=(1,0); T=None
        dim=len(cols)-rank([[c[i] for c in cols] for i in range(len(b))]); B=deg(multis(bfs_vertices(cols,b),dim)); n1=need(id,B,1)
        # f[n] = dict (sum, squares) -> number
        S=max(abs(x) for x in w)*n1; Q=(T*n1 if T is not None else 0)
        DT=np.int64 if math.comb(n1+len(V),len(V))<2**60 else object; f=[np.zeros((2*S+1,Q+1),dtype=DT) for _ in range(n1+1)]; f[0][S,0]=1 # an entry is at most the number of multisets
        for x,v in zip(w,V):
            sq=v*v if T is not None else 0
            for n in range(1,n1+1):
                g=f[n-1]; h=np.zeros_like(g)
                gs=g[:,:Q+1-sq] if sq<=Q else None
                if gs is None: continue
                if x>=0: h[x:,sq:]=gs[:2*S+1-x]
                else: h[:x,sq:]=gs[-x:]
                f[n]=f[n]+h
        a=[int(sum(f[n][S,s] for s in range(Q+1) if T is None or (s<T*n if less else s<=T*n))) for n in range(1,n1+1)]
        return finish(id,'growing_multisets_sum_zero',a,1,1,B,'Ehrhart quasi-polynomial, see METHOD.md section 5',out)
    m=re.match(r'Number of 0\.\.n arrays x\(0\.\.(\d+)\) of (\d+) elements with nondecreasing average value\.?$',nm)
    if m:
        k=int(m[2]); I=[([1]+[0]*(k-1),0)]+[([-(j==i) for j in range(k)],1) for i in range(k)]+[([-1]*i+[i]+[0]*(k-1-i),0) for i in range(1,k)]
        dens,dim=poly_vertices([],I,k); B=deg(multis(dens,dim)); first=specs[id][0]; n1=need(id,B,first); a=[averages(k,n) for n in range(first,n1+1)]
        return finish(id,'averages_fixed_size',a,first,first,B,'Ehrhart quasi-polynomial, see METHOD.md section 6',out)
    m=re.match(r'Number of (\d) ?X \?\d ?X ?\d triangular 0\.\.n arrays with every horizontal row nondecreasing(, first elements of rows nonincreasing, last elements of rows nondecreasing,)? and (?:every row )?having the same average value\.?$'.replace(' \\?',' ?'),nm)
    if m:
        L=int(m[1]); more=bool(m[2]); pos={}; 
        for r in range(1,L+1):
            for c in range(r): pos[r,c]=len(pos)
        nv=len(pos); e=lambda *t:[sum(w for p,w in t if pos[p]==i) for i in range(nv)]
        E=[e(*([((r,c),1) for c in range(r)]+[((1,0),-r)])) for r in range(2,L+1)]
        I=[(e(((r,c+1),1),((r,c),-1)),0) for r in range(2,L+1) for c in range(r-1)]
        if more: I+=[(e(((r,0),1),((r+1,0),-1)),0) for r in range(2,L)]+[(e(((r+1,r),1),((r,r-1),-1)),0) for r in range(2,L)]+[(e(((L,0),1)),0),(e(((L,L-1),-1)),1)]
        else: I+=[(e(((r,0),1)),0) for r in range(2,L+1)]+[(e(((r,r-1),-1)),1) for r in range(2,L+1)]
        dens,dim=poly_vertices(E,I,nv); B=deg(multis(dens,dim)); first=specs[id][0]; n1=need(id,B,first); a=[]
        for n in range(first,n1+1):
            g=[None,None]+[np.zeros(r*n+1,dtype=object) for r in range(2,L+1)]
            G=[np.zeros(L*n+1,dtype=np.int64) for _ in range(L+1)]; G[0][0]=1
            if not more:
                for v in range(n+1):
                    for j in range(1,L+1):
                        G[j][v:]=G[j][v:]+G[j-1][:L*n+1-v]
                a.append(sum(math.prod(int(G[r][r*x]) for r in range(2,L+1)) for x in range(n+1)))
            else:
                t=0
                if L==4: # rows (x),(y1,2x-y1),(z1,z2,z3),(w1,..,w4): z1<=y1<=x, 2x-y1<=z3, w1<=z1, w4>=z3, everything in 0..n
                    i=np.arange(n+1); lo,hi=np.meshgrid(i,i,indexing='ij')
                    for x in range(n+1):
                        rest=4*x-lo-hi; w=np.minimum(hi,rest//2)-np.maximum(lo,rest-hi)+1; w=np.where((lo<=hi)&(w>0),w,0) # number of w2 in w1..w4 with w2<=w3=rest-w2<=w4
                        W=np.cumsum(np.cumsum(w,axis=0)[:,::-1],axis=1)[:,::-1]; z2=3*x-lo-hi; Y=x-np.maximum(np.maximum(lo,2*x-hi),0)+1
                        t+=int((W*np.where((lo<=z2)&(z2<=hi)&(Y>0),Y,0)).sum())
                    a.append(t); continue
                for x in range(n+1):
                    for y1 in range(max(0,2*x-n),x+1):
                        y2=2*x-y1
                        for z1 in range(0,y1+1): # z1<=z2<=z3, z2=3x-z1-z3, y2<=z3<=n
                            s=3*x-z1; lo=max(y2,(s+1)//2); hi=min(n,s-z1)
                            if hi>=lo: t+=hi-lo+1
                a.append(t)
        return finish(id,'triangular_same_average',a,first,first,B,'Ehrhart quasi-polynomial, see METHOD.md section 7',out)
    m=re.match(r'Number of n ?X ?(\d+) zero-sum -(\d+)\.\.(\d+) arrays with rows and columns lexicographically nondecreasing\.?$',nm)
    if m:
        k=int(m[1]); q=int(m[2]); rows=list(product(range(-q,q+1),repeat=k)); w=[sum(r) for r in rows]; dens=[1 for x in w if x==0]+[(y-x)//math.gcd(x,y) for x in w for y in w if x<0<y]
        B=deg(multis(dens,len(rows)-2)); n1=need(id,B,1); S=k*q*n1
        # the rows are a multiset of row types in lexicographic order; flags[j]: columns j,j+1 already strictly ordered. The first use of a type may set flags, every further use of the same type changes nothing.
        st={(0,)*(k-1):np.zeros((n1+1,2*S+1),dtype=object)}; st[(0,)*(k-1)][0,S]=1
        for r,x in zip(rows,w):
            new={}
            for fl,g in st.items():
                nf=[]
                for j in range(k-1):
                    if fl[j]: nf.append(1)
                    elif r[j]>r[j+1]: nf=None; break
                    else: nf.append(int(r[j]<r[j+1]))
                if nf is None: continue
                h=np.zeros_like(g) # h = arrays that use the type at least once
                for n in range(1,n1+1):
                    p=g[n-1]+h[n-1]
                    if x>=0: h[n,x:]=p[:2*S+1-x]
                    else: h[n,:x]=p[-x:]
                nf=tuple(nf); new[nf]=new[nf]+h if nf in new else h
            for nf,h in new.items(): st[nf]=st[nf]+h if nf in st else h
        a=[int(sum(g[n,S] for g in st.values())) for n in range(1,n1+1)]
        return finish(id,'zero_sum_sorted_rows',a,1,1,B,'Ehrhart quasi-polynomial, see METHOD.md section 8',out)
    print(id,'no model')
if __name__=='__main__':
    out=sys.argv[1]=='write'
    for id in sys.argv[2:]:
        try: run(id,out)
        except Exception as ex: print(id,'ERROR',repr(ex))
