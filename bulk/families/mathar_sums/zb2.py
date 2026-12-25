from zb import *
from zb import P as Parser
def introots(p):
    if p==0 or p.degree()<=0: return []
    z=ZP([int(x) for x in (p*p.denom()).coeffs()]) if True else None
    r=[]
    for f,e in z.factor()[1]:
        if f.degree()==1:
            c0,c1=int(f[0]),int(f[1])
            if c0%c1==0: r.append(-c0//c1)
    return r
def maxroot(p): return max(introots(p),default=-10**9)
class RF:
    __slots__=('a','b')
    def __init__(s,a,b=ONE,red=True):
        if red:
            if a==0: b=ONE
            elif b.degree()>0:
                g=a.gcd(b)
                if g.degree()>0: a=a//g; b=b//g
            if b.degree()==0 and b!=1: a=a/b[0]; b=ONE
        s.a=a; s.b=b
    def __add__(s,o):
        if s.b==o.b: return RF(s.a+o.a,s.b)
        return RF(s.a*o.b+o.a*s.b,s.b*o.b)
    def __sub__(s,o): return s+RF(-o.a,o.b,False)
    def __mul__(s,o): return RF(s.a*o.a,s.b*o.b)
    def __truediv__(s,o): return RF(s.a*o.b,s.b*o.a)
    def iz(s): return s.a==0
    def sh(s,i): l=lin(1,-i); return RF(s.a(l),s.b(l),False)
R0=RF(ZERO); R1=RF(ONE)
def primes(b):
    """Fraction>0 -> {p:e}"""
    o={}
    for x,s in((b.numerator,1),(b.denominator,-1)):
        p=2
        while x>1:
            while x%p==0: o[p]=o.get(p,0)+s; x//=p
            p+=1
            if p*p>x and x>1: o[x]=o.get(x,0)+s; break
    return o
class U:   # hypergeometric term in n: R(n) * prod (A n)!^e * prod p^(A n) * (-1)^(s n)
    __slots__=('R','f','w','s')
    def __init__(s,R,f,w,sg): s.R=R; s.f=f; s.w=w; s.s=sg%2
    def key(s): return (tuple(sorted(s.f.items())),tuple(sorted(s.w.items())),s.s)
    def sh(u,i): # value at n-i, i may be negative
        R=u.R.sh(i)
        for A,e in u.f.items(): R=R*rfpow(facq(A,-A*i),e)
        c=Fr(1)
        for p,a in u.w.items(): c*=Fr(p)**(-a*i)
        if u.s and i%2: c=-c
        return U(R*RF(QP([q(c)])),u.f,u.w,u.s)
def facq(A,C): # (A n + C)!/(A n)! as RF
    r=ONE
    if C>=0:
        for s in range(1,C+1): r=r*lin(A,s)
        return RF(r)
    for s in range(C+1,1): r=r*lin(A,s)
    return RF(ONE,r)
def rfpow(x,e):
    if e<0: x=RF(x.b,x.a); e=-e
    r=R1
    for _ in range(e): r=r*x
    return r
class Reg:
    def __init__(s): s.n0=-10**9
    def ge(s,A,C,m): # require A n + C >= m for all n>=n0 (A>0)
        s.n0=max(s.n0,-((C-m)//A)) if A>0 else s.n0
    def nz(s,p): 
        s.n0=max(s.n0,maxroot(p)+1)
def subst(poly,rd,lins,facs,pws,K,reg,const=Fr(1)):
    """value at k=K(n)+eps, eps->0. K=(k1,k0) ints. returns U or None (=0)."""
    k1,k0=K; o=0; R=RF(ONE,rd); reg.nz(rd); f={}; w={}; sg=0; c=Fr(const)
    for (a,b,cc,e) in lins:
        A=a+b*k1; C=cc+b*k0
        if A==0:
            if C==0:
                if b==0: raise Fail('zero lin')
                o+=e; c*=Fr(b)**e
            else: c*=Fr(C)**e
        else:
            R=R*rfpow(RF(lin(A,C)),e); reg.nz(lin(A,C))
    for (a,b,cc,e) in facs:
        A=a+b*k1; C=cc+b*k0
        if A==0:
            if C>=0: c*=Fr(math.factorial(C))**e
            else:
                if b==0: raise Fail('const pole')
                o-=e; c*=(Fr((-1)**(-C-1),math.factorial(-C-1))/b)**e
        elif A>0:
            reg.ge(A,C,0); f[A]=f.get(A,0)+e; R=R*rfpow(facq(A,C),e); reg.ge(A,C,0); reg.n0=max(reg.n0,0)
            for s in range(min(C,0),max(C,0)+1): reg.nz(lin(A,s))
        else:
            if b==0: raise Fail('neg fac in n')
            # A n + C <= -1
            B=-A; D=-C-1   # (B n + D)!
            reg.ge(B,D,0); o-=e
            f[B]=f.get(B,0)-e; R=R*rfpow(facq(B,D),-e); reg.n0=max(reg.n0,0)
            for s in range(min(D,0),max(D,0)+1): reg.nz(lin(B,s))
            if e%2: sg+=B; c*=(-1)**(D%2)
            c*=Fr(1,b)**e
    for base,(a,b,cc) in pws:
        A=a+b*k1; C=cc+b*k0
        if base==-1:
            sg+=A; c*=(-1)**(C%2)
        else:
            for p,e in primes(base).items():
                w[p]=w.get(p,0)+e*A; c*=Fr(p)**(e*C)
    if o>0: return None
    T=btaylor(poly,lin(k1,k0))
    for j in range(0,-o):
        if j<len(T) and T[j]!=0: raise Fail('G has a pole at the boundary')
    v=T[-o] if -o<len(T) else ZERO
    if v==0: return None
    f={a:e for a,e in f.items() if e}; w={a:e for a,e in w.items() if e}
    return U(R*RF(v)*RF(QP([q(c)])),f,w,sg)
def prop(f,g):
    """f(k)=mu*g(k+j) for forms -> (mu,j) or None"""
    if f[0]*g[1]!=g[0]*f[1]: return None
    j=Fr(f[2],f[1])-Fr(g[2],g[1])
    if j.denominator!=1: return None
    return Fr(f[1],g[1]),int(j)
def nullvec(M,ncols,nu):
    """rows of QP; returns nullspace vector with some nonzero entry among first nu columns, columns ordered so that
    unknowns are eliminated from the last to the first."""
    rows=[]
    for r in M:
        if all(x==0 for x in r): continue
        rows.append(r)
    piv=[]; rr=0; order=list(range(ncols-1,-1,-1))
    Z=[]
    for r in rows:
        d=1
        for x in r: d=math.lcm(d,int(x.denom()))
        Z.append([ZP([int(c) for c in (x*d).coeffs()]) for x in r])
    def prim(r):
        g=ZP([0])
        for x in r:
            if x!=0: g=g.gcd(x)
            if g==1: return r
        if g==0 or g==1: return r
        return [x//g if x!=0 else x for x in r]
    Z=[prim(r) for r in Z]
    for c in order:
        best=None
        for i in range(rr,len(Z)):
            if Z[i][c]!=0 and (best is None or Z[i][c].degree()<Z[best][c].degree()): best=i
        if best is None: continue
        Z[rr],Z[best]=Z[best],Z[rr]
        pr=Z[rr]; pv=pr[c]
        for i in range(len(Z)):
            if i!=rr and Z[i][c]!=0:
                x=Z[i][c]; g=pv.gcd(x); s=pv//g; t=x//g
                Z[i]=prim([s*u-t*v for u,v in zip(Z[i],pr)])
        piv.append(c); rr+=1
        if rr==len(Z): break
    free=[c for c in range(nu) if c not in piv]
    if not free: return None
    # choose the free column with the smallest index (0..nu-1); set it 1, the other free ones 0
    fc=free[0]
    v=[R0]*ncols; v[fc]=R1
    for i,c in enumerate(piv):
        if Z[i][fc]!=0: v[c]=RF(QP(-Z[i][fc]),QP(Z[i][c]))
    return v
PR=2**31-1
def zeil(h,J,quick=True):
    """h normalised HT.  returns (c list QP, G data) or None"""
    H=[]
    for (a,b,c),e in h.f.items():
        cm=min(c,c-a*J) if e>0 else max(c,c-a*J)
        H.append((a,b,cm,e))
    ps=[]
    for i in range(J+1):
        p=bshn(h.p,i); 
        for ((a,b,c),e),(_,_,cm,_) in zip(h.f.items(),H):
            ci=c-a*i
            rg=range(cm+1,ci+1) if e>0 else range(ci+1,cm+1)
            for s in rg:
                for _ in range(abs(e)): p=bmul(p,bfac(a,b,s))
        cst=Fr(1)
        for base,(a,b,c) in h.w.items(): cst*=base**(-a*i)
        ps.append(bscal(p,q(cst)))
    Q=[]; Rf=[]; x=Fr(1)
    for (a,b,c,e) in H:
        if b==0: continue
        up=[(a,b,c+s) for s in range(1,b+1)] if b>0 else []
        dn=[(a,b,c-s) for s in range(0,-b)] if b<0 else []
        if e>0: nu,de=up,dn
        else: nu,de=dn,up
        Q+=nu*abs(e); Rf+=[(a,b,c2-b) for (a,b,c2) in de]*abs(e)
    for base,(a,b,c) in h.w.items(): x*=base**b
    cf=[]
    while True:
        best=None
        for i,f in enumerate(Q):
            for j,g in enumerate(Rf):
                r=prop(f,g)
                if r and r[1]>=1 and (best is None or r[1]<best[0]): best=(r[1],i,j,r[0])
        if best is None: break
        jj,i,j,mu=best; g=Rf[j]; x*=mu
        for t in range(1,jj): cf.append((g[0],g[1],g[2]+g[1]*(jj-t)))
        del Q[i]; del Rf[j]
    cp=[ONE]
    for l in cf: cp=bmul(cp,bfac(*l))
    Ps=[bmul(p,cp) for p in ps]
    qk=[QP([q(x)])]
    for l in Q: qk=bmul(qk,bfac(*l))
    rk=[ONE]
    for l in Rf: rk=bmul(rk,bfac(*l))
    D=max(len(p) for p in Ps)-1; dq=len(qk)-1; dr=len(rk)-1
    if dq!=dr or qk[-1]!=rk[-1]: e=D-max(dq,dr)
    else:
        e=D-dq+1
        A=qk[dq-1] if dq>=1 else ZERO; B=rk[dq-1] if dq>=1 else ZERO
        d=RF(B-A,qk[-1])
        if d.b==1 and d.a.degree()<=0:
            v=d.a[0] if d.a!=0 else fmpq(0)
            if int(v.denom())==1 and int(v)>=0: e=max(e,int(v))
    if e<0: e=-1
    if e>60: raise Fail('deg X too big')
    # unknowns u_0..u_J, X_0..X_e
    cols=[p for p in Ps]
    for m in range(e+1):
        mon=[ZERO]*m+[ONE]
        cols.append(bscal(badd(bmul(qk,bshk(mon,1)),bscal(bmul(rk,mon),-1)),-1))
    nr=max(len(c) for c in cols); nc=len(cols)
    M=[[c[r] if r<len(c) else ZERO for c in cols] for r in range(nr)]
    if quick:
        t=random.randrange(10**6,PR-1); 
        def mv(x):
            s=0
            for c in reversed(x.coeffs()): s=(s*t+int(c.numer())*pow(int(c.denom()),-1,PR))%PR
            return s
        mm=[[mv(x) for x in r] for r in M]
        full=nmod_mat(nr,nc,[y for r in mm for y in r],PR).rank()
        sub=nmod_mat(nr,nc-J-1,[y for r in mm for y in r[J+1:]],PR).rank() if nc>J+1 else 0
        if nc-full<=(nc-J-1)-sub: return None
    v=nullvec(M,nc,J+1)
    if v is None: return None
    u=v[:J+1]; X=v[J+1:]
    # c_i = u_i*rd(n-i); clear denominators
    ci=[u[i]*RF(h.rd(lin(1,-i))) for i in range(J+1)]
    den=ONE
    for y in ci+X:
        g=den.gcd(y.b); den=den*(y.b//g)
    g=ZERO
    ci=[ (y*RF(den)).a for y in ci]; X=[(y*RF(den)).a for y in X]
    g=ZERO
    for y in ci+X: g=g.gcd(y) if g!=0 else y
    if g!=0 and g.degree()>0: ci=[y//g for y in ci]; X=[y//g for y in X]
    X=btrim(list(X))
    # exact verification of the telescoping identity: sum c_i/rd(n-i) P_i(k) = q X(k+1) - r X(k)
    RD=ONE
    for i in range(J+1): RD=RD*h.rd(lin(1,-i))
    lhs=[]
    for i in range(J+1): lhs=badd(lhs,bscal(Ps[i],ci[i]*(RD//h.rd(lin(1,-i)))))
    rhs=bscal(badd(bmul(qk,bshk(X,1)),bscal(bmul(rk,X),-1)),RD)
    if badd(lhs,bscal(rhs,-1)): raise Fail('certificate check failed')
    if all(y==0 for y in ci): return None
    G=dict(X=X,lins=[(a,b,c,1) for a,b,c in Rf]+[(a,b,c,-1) for a,b,c in cf],facs=H,pws=list(h.w.items()))
    return ci,G
def Gval(G,K,reg): return subst(G['X'],ONE,G['lins'],G['facs'],G['pws'],K,reg)
def Fval(h,i,K,reg):
    """F(n-i,k) at k=K(n)"""
    s=lin(1,-i)
    return subst([x(s) for x in h.p],h.rd(s),[],[(a,b,c-a*i,e) for (a,b,c),e in h.f.items()],[(B,(a,b,c-a*i)) for B,(a,b,c) in h.w.items()],K,reg)
def addU(d,u,m):
    if u is None: return
    k=u.key(); v=u.R*m
    if k in d:
        v=d[k].R+v
        if v.iz(): del d[k]; return
        d[k]=U(v,u.f,u.w,u.s)
    elif not v.iz(): d[k]=U(v,u.f,u.w,u.s)
def constfix(h):
    """remove constant factorials"""
    f={}; c=Fr(1)
    for (a,b,cc),e in h.f.items():
        if a==0 and b==0:
            if cc<0:
                if e<0: return None
                raise Fail('const pole')
            c*=Fr(math.factorial(cc))**e
        else: f[(a,b,cc)]=e
    w={}
    for B,(a,b,cc) in h.w.items():
        if cc!=0: c*=B**cc
        if a or b: w[B]=(a,b,0)
    return HT(bscal(h.p,q(c)),h.rd,f,w)
def sumcomp(rng,h,maxJ,tl):
    """component for sum_{k=lo(n)}^{hi(n)} h.  returns dict(L=[c_i], inh={key:U}, n0)"""
    lo,hi,cons=rng
    h=constfix(h)
    if h is None: return None
    h=normf(h); h2=constfix(h); h=h2
    if hi[0].denominator==1 and hi[2].denominator==1: classes=[(1,0)]
    else:
        d=math.lcm(hi[0].denominator,hi[2].denominator); classes=[(d,r) for r in range(d)]
    if lo[1] or hi[1]: raise Fail('range')
    for J in range(0,maxJ+1):
        r=zeil(h,J)
        if r: break
    else: raise Fail('no telescoper up to order %d'%maxJ)
    ci,G=r
    inh={}; n0=-10**9
    for (d,r0) in classes:
        reg=Reg(); acc={}
        if d==1:
            hh=h; g=G; Hi=lambda i:(int(hi[0]),int(hi[2]-hi[0]*i)); Lo=lambda i:(lo[0],lo[2]-lo[0]*i)
            CI=ci
            sf=lambda i:h
            for i in range(J+1):
                pass
        else:
            # n = d m + r0
            def cl(l): return (l[0]*d,l[1],l[2]+l[0]*r0)
            s=lin(d,r0)
            g=dict(X=[x(s) for x in G['X']],lins=[cl(l[:3])+(l[3],) for l in G['lins']],facs=[cl(l[:3])+(l[3],) for l in G['facs']],pws=[(B,cl(l)) for B,l in G['pws']])
            def Hi(i):
                v=hi[0]*(r0-i)+hi[2]; return (int(hi[0]*d),math.floor(v))
            def Lo(i): return (lo[0]*d,lo[2]+lo[0]*(r0-i))
            CI=[c(s) for c in ci]
        K1=max(Lo(i) for i in range(J+1)); K2=min(Hi(i) for i in range(J+1))
        if any(Lo(i)[0]!=K1[0] for i in range(J+1)): raise Fail('lo slope')
        # K2-K1 >= -1 for n>=n0
        if K2[0]-K1[0]>0: reg.ge(K2[0]-K1[0],K2[1]-K1[1],-1)
        elif K2[0]==K1[0]:
            if K2[1]-K1[1]<-1: raise Fail('empty range')
        else: raise Fail('range slope')
        addU(acc,Gval(g,(K2[0],K2[1]+1),reg),R1); addU(acc,Gval(g,K1,reg),RF(QP([-1])))
        # constraints: must hold at both ends of the range for n' = n-i
        for i in range(J+1):
            for (l,mn) in cons:
                for K in (Lo(i),Hi(i)):
                    a,b,c=l; c=c-a*i
                    if d>1: c=c+a*r0; a=a*d
                    A=a+b*K[0]; C=c+b*K[1]
                    if A==0:
                        if C<mn: raise Fail('constraint %s>=%d at %s'%(l,mn,K))
                    elif A<0: raise Fail('constraint slope %s'%(l,))
                    else: reg.ge(A,C,mn)
        def FV(i,K):
            if d==1: return Fval(h,i,K,reg)
            s=lin(d,r0-i)
            return subst([x(s) for x in h.p],h.rd(s),[],[(a*d,b,c+a*(r0-i),e) for (a,b,c),e in h.f.items()],[(B,(a*d,b,c+a*(r0-i))) for B,(a,b,c) in h.w.items()],K,reg)
        for i in range(J+1):
            for t in range(K2[1]+1,Hi(i)[1]+1): addU(acc,FV(i,(K2[0],t)),RF(CI[i]))
            for t in range(Lo(i)[1],K1[1]): addU(acc,FV(i,(K1[0],t)),RF(CI[i]))
        if d>1:
            if acc: raise Fail('nonzero boundary in floor case')
            n0=max(n0,d*reg.n0+r0)
        else:
            inh=acc; n0=reg.n0
    for u in inh.values(): n0=max(n0,maxroot(u.R.b)+1)
    return dict(L=ci,inh=inh,n0=n0,J=J)
def plaincomp(h):
    h=constfix(h)
    if h is None: return None
    h=normf(h); h=constfix(h)
    reg=Reg()
    u=subst(h.p,h.rd,[],[(a,b,c,e) for (a,b,c),e in h.f.items()],list(h.w.items()),(0,0),reg)
    if u is None: return None
    return u,reg.n0
# ---------- general decision: P a = 0 ?
def reduce_(co,c,win,nb):
    """co: dict idx(j -> coefficient of a(n-j), j may be negative); reduce to window j in win-J+1..win using L. returns (dict, inh dict)"""
    J=c['J']; L=c['L']; inh={}
    co=dict(co)
    while True:
        js=[j for j in co if not co[j].iz() and j<win-J+1]
        if not js: break
        j=min(js); x=co.pop(j)
        l=lin(1,-j); d=L[0](l); f=x/RF(d)
        for t in range(1,J+1):
            co[j+t]=co.get(j+t,R0)-f*RF(L[t](l))
        for u in c['inh'].values(): addU(inh,u.sh(j),f)
        nb[0]=max(nb[0],maxroot(d)+1,c['n0']+j)
    return co,inh
def decide(Pc,comps,plain,cap=12):
    """Pc dict shift i->QP (i=0..N). returns (R, m list, nb) : sum m_r(n) b(n+r)=0 for n>=nb, b=P a."""
    PP=[c.get('P',Pc) for c in comps]; QQ=[x[2] if len(x)>2 else Pc for x in plain]
    N=max([max(p) for p in PP+QQ if p]+[0]); nb=[max([c['n0'] for c in comps]+[x[1] for x in plain]+[0])+N]
    win=max([N]+[c['J']-1 for c in comps])
    rows=[]; keys=[]
    def row(r):
        l=lin(1,r); vec={}; inh={}
        for ci,c in enumerate(comps):
            co={i-r:RF(p(l)) for i,p in PP[ci].items()}
            co,ih=reduce_(co,c,win,nb)
            for j,x in co.items():
                if not x.iz(): vec[('s',ci,j)]=x
            for u in ih.values(): addU(inh,u,R1)
        for pi,x in enumerate(plain):
            u=x[0]
            for i,p in QQ[pi].items(): addU(inh,u.sh(i-r),RF(p(l)))
        for k,u in inh.items(): vec[k]=u.R; nb[0]=max(nb[0],maxroot(u.R.b)+1)
        return vec
    E=[]   # echelon rows: (pivotkey, vec, comb)
    for r in range(cap+1):
        v=row(r); comb={r:R1}
        for pk,pv,pc in E:
            if pk in v:
                x=v[pk]/pv[pk]
                for k,y in pv.items():
                    z=v.get(k,R0)-x*y
                    if z.iz(): v.pop(k,None)
                    else: v[k]=z
                for k,y in pc.items(): comb[k]=comb.get(k,R0)-x*y
        if not v:
            den=ONE
            for y in comb.values():
                g=den.gcd(y.b); den=den*(y.b//g)
            m=[(comb.get(i,R0)*RF(den)).a for i in range(r+1)]
            for y in comb.values(): nb[0]=max(nb[0],maxroot(y.b)+1)
            return r,m,nb[0]
        pk=min(v,key=lambda k:v[k].a.degree()+v[k].b.degree())
        E.append((pk,v,comb))
    raise Fail('no dependency')
