import re, itertools
from core import *
import core, ser
from ser import S, SFail
from parse import *
from flint import fmpz_poly, fmpq_poly, fmpz, fmpq, fmpz_mpoly_ctx, Ordering
NA=0
RADS=[]      # quadratic radicals over Q(x): (set of primes, El, S)
RADM={}      # other radicals: key -> (El,S)
LOGS={}
def fresh():
    core.reset(); RADS.clear(); RADM.clear(); LOGS.clear()
class V:
    __slots__=('s','k')
    def __init__(s,a,b): s.s=a; s.k=b
def vc(q): return V(ser.const(q),tr(ec(q)))
def vx(): return V(ser.var(),tr(ex()))
def lead(s):
    if s.n<=0: raise SFail('zero lead')
    return s.v,s.c[0]
def fix_sign(target,val,m=2):
    """target: S of the wanted root; val: V with val^m = the same function. multiply by +-1"""
    a,b=lead(target),lead(val.s)
    if a==b: return val
    if a[0]==b[0] and a[1]==-b[1]: return V(-val.s,-val.k)
    raise Fail('branch')
def polyS(p):
    return S(0,[fmpq(int(c)) for c in p.coeffs()],ser.CAP)
def vroot(u,m):
    """u^(1/m), principal branch (positive leading coefficient)"""
    target=ser.spow(u.s,Fr(1,m))
    e=u.k.K().low()
    if e.l==0:
        n,d=e.c.n,e.c.d
        P=n*d**(m-1)                      # u = P/d^m
        c,fs=P.factor()
        out=fmpz(1); outp=Z1; core_=[]
        cc=int(c)
        if cc<0: core_.append((-1,1)); cc=-cc
        for p,k in fmpz(cc).factor():
            out=out*p**(k//m)
            if k%m: core_.append((int(p),k%m))
        for f,k in fs:
            outp=outp*f**(k//m)
            if k%m: core_.append((f,k%m))
        r=El(0,mk(outp*fmpz_poly([out]),d))
        rs=polyS(outp)*ser.const(int(out))*polyS(d).inv()
        if not core_: return fix_sign(target,V(rs,tr(r)))
        if m==2:
            key={str(f):f for f,_ in core_}
            for L in range(1,len(RADS)+1):
                for sub in itertools.combinations(RADS,L):
                    cnt={}
                    for (st,_,_,) in sub:
                        for a,b in st.items(): cnt.setdefault(a,[0,b]); cnt[a][0]+=1
                    odd={a for a,(k,b) in cnt.items() if k%2}
                    if odd==set(key):
                        v=V(rs,tr(r))
                        for (_,e2,s2) in sub: v=V(v.s*s2,v.k*tr(e2))
                        for a,(k,b) in cnt.items():
                            for _ in range(k//2):
                                q=fmpz_poly([b]) if isinstance(b,int) else b
                                v=V(v.s*polyS(q).inv(),v.k*tr(El(0,mk(Z1,q))))
                        return fix_sign(target,v)
            cp=Z1
            for f,_ in core_: cp=cp*(fmpz_poly([f]) if isinstance(f,int) else f)
            t=add_level([El(0,RF(cp,Z1)),ezero()],rad=True)
            ts=target*rs.inv()           # series of sqrt(core) consistent with the target
            RADS.append((key,t,ts))
            return V(rs*ts,tr(r)*tr(t))
        key=(m,tuple(sorted((str(f),k) for f,k in core_)))
        if key not in RADM:
            cp=Z1
            for f,k in core_: cp=cp*(fmpz_poly([f]) if isinstance(f,int) else f)**k
            t=add_level([El(0,RF(cp,Z1))]+[ezero()]*(m-1),rad=True)
            RADM[key]=(t,target*rs.inv())
        t,ts=RADM[key]
        v=V(rs*ts,tr(r)*tr(t))
        if m%2: return v if lead(v.s)==lead(target) else (_ for _ in ()).throw(Fail('branch'))
        return fix_sign(target,v)
    key=(m,elkey(e))
    if key not in RADM:
        t=add_level([e]+[ezero()]*(m-1),rad=True)
        RADM[key]=(t,target)
    t,ts=RADM[key]
    return V(ts,tr(t))
def vpow(u,r):
    r=Fr(r)
    if r.denominator==1:
        k=r.numerator
        return V(u.s.ipow(k),u.k**k)
    # monomials of exponentials: distribute
    if len(u.k.d)==1 and () not in u.k.d:
        (mon,e),=u.k.d.items()
        if all(GEN[j]['kind']=='exp' for j,_ in mon):
            ms=GEN_S(mon); w=vpow(V(u.s*ms.inv(),tr(e)),r)
            return V(w.s*GEN_S(tuple((j,ex_*r) for j,ex_ in mon)),w.k*Tr({tuple((j,ex_*r) for j,ex_ in mon):eone()}))
    w=vroot(u,r.denominator)
    return V(w.s.ipow(r.numerator),w.k**r.numerator)
def GEN_S(mon):
    r=ser.const(1)
    for j,e in mon: r=r*ser.sexp(GEN[j]['us']*ser.const(e))
    return r
def vlog(u):
    s=ser.slog(u.s); e=u.k.K().low()
    if e.l==0:
        res=tr(ezero())
        P=[(f,k) for f,k in e.c.n.factor()[1]]+[(f,-k) for f,k in e.c.d.factor()[1]]
        for f,k in P:
            if f[0]==0: raise Fail('log pole')
            key=('log',str(f))
            if key not in GKEY: GKEY[key]=newgen('prim',dg=tr(El(0,mk(f.derivative(),f))))
            res=res+Tr({((GKEY[key],1),):ec(k)})
        return V(s,res)
    key=('log',elkey(e))
    if key not in GKEY: GKEY[key]=newgen('prim',dg=tr(e.der()*e.inv()),logarg=(e,u.s))
    return V(s,Tr({((GKEY[key],1),):eone()}))
def vexp(u):
    s=ser.sexp(u.s)
    # split into pieces: K part by monomials, logs handled as powers
    out=V(ser.const(1),tr(eone()))
    rest=u.k
    kpart=rest.d.get((),ezero())
    others={k:v for k,v in rest.d.items() if k!=()}
    res=tr(eone())
    for mon,c in others.items():
        c=c.low()
        ok=False
        if len(mon)==1 and mon[0][1]==1 and c.l==0 and c.c.n.degree()<=0 and c.c.d.degree()<=0 and GEN[mon[0][0]].get('logarg'):
            q=Fr(int(c.c.n[0]),int(c.c.d[0])); e,us=GEN[mon[0][0]]['logarg']
            w=vpow(V(us,tr(e)),q); res=res*w.k; ok=True
        if not ok:
            # generic: g=exp(c*mon), g'=(c*mon)' g
            t=Tr({mon:c}); key=('expT',str(mon),elkey(c))
            if key not in GKEY: GKEY[key]=newgen('exp',du=t.der(),us=None)
            res=res*Tr({((GKEY[key],1),):eone()})
            raise Fail('exp of a transcendental element')
    e=kpart.low()
    if not e.iszero():
        if e.l==0:
            q,r=e.c.n.__divmod__(e.c.d) if False else (None,None)
            n,d=fmpq_poly(e.c.n.coeffs()),fmpq_poly(e.c.d.coeffs())
            q=n//d; r=n-q*d
            for i,c in enumerate(q.coeffs()):
                if i and c!=0:
                    key=('expx',i)
                    if key not in GKEY:
                        GKEY[key]=newgen('exp',du=tr(El(0,RF(fmpz_poly([0]*(i-1)+[i]),Z1))),us=S(i,[fmpq(1)],ser.CAP))
                    res=res*Tr({((GKEY[key],Fr(int(c.p),int(c.q))),):eone()})
            c0=q[0]
            if r!=0:
                rf=mk(fmpz_poly([int(x) for x in r.numer().coeffs()])*Z1,e.c.d*fmpz_poly([r.denom()]))
                cont=rf.n.content(); n1=fmpz_poly([int(a)//int(cont) for a in rf.n.coeffs()]); dc=rf.d.content(); d1=fmpz_poly([int(a)//int(dc) for a in rf.d.coeffs()])
                sc=Fr(int(cont),int(dc))
                if n1[n1.degree()]<0: n1=-n1; sc=-sc
                key=('expr',str(n1),str(d1))
                el=El(0,mk(n1,d1)); v0=S(0,[],0)
                val=polyS(n1)*polyS(d1).inv()
                const0=val.coeff(0) if val.v<=0 else fmpq(0)
                if val.v<0: raise Fail('pole in exp')
                # normalise the generator as exp(n1/d1 - its value at 0)
                if key not in GKEY: GKEY[key]=newgen('exp',du=tr(el.der()),us=val-ser.const(Fr(int(const0.p),int(const0.q))))
                res=res*Tr({((GKEY[key],sc),):eone()})
                c0=c0+const0*fmpq(sc.numerator,sc.denominator)
            if c0!=0: raise Fail('exp constant')
        else:
            key=('expK',elkey(e))
            if key not in GKEY: GKEY[key]=newgen('exp',du=tr(e.der()),us=u.s)
            res=res*Tr({((GKEY[key],1),):eone()})
    return V(s,res)
def pair(kind,u):
    e=u.k.K(); key=(kind,elkey(e))
    if key not in GKEY:
        d=e.der(); i=newgen('prim',dg=None); j=newgen('prim',dg=None)
        g0=Tr({((i,1),):eone()}); g1=Tr({((j,1),):eone()})
        if kind=='I': GEN[i]['dg']=g1*tr(d); GEN[j]['dg']=(g0-g1*tr(e.inv()))*tr(d)
        else: GEN[i]['dg']=-(g1*tr(d)); GEN[j]['dg']=(g0-g1*tr(e.inv()))*tr(d)
        GKEY[key]=(g0,g1)
    return GKEY[key]
def vbessel(kind,nu,u):
    if nu<0: nu=-nu; sg=(-1)**nu if kind=='J' else 1
    else: sg=1
    a,b=pair(kind,u); ui=tr(u.k.K().inv())
    if nu==0: r=a
    else:
        k=1
        while k<nu:
            if kind=='I': a,b=b,a-b*ui*tr(ec(2*k))
            else: a,b=b,b*ui*tr(ec(2*k))-a
            k+=1
        r=b
    import math
    z=u.s*u.s*ser.const(Fr(1 if kind=='I' else -1,4))
    s=ser.compose_coeffs(lambda k:Fr(1,math.factorial(k)*math.factorial(k+nu)),z)*(u.s*ser.const(Fr(1,2))).ipow(nu)
    return V(s*ser.const(sg),r*tr(ec(sg)))
def vhyper(a,b,z):
    a=[Fr(t) for t in a]; b=[Fr(t) for t in b]
    for t in list(a):
        if t in b: a.remove(t); b.remove(t)
    def co():
        c=[Fr(1)]
        def f(k):
            while len(c)<=k:
                n=len(c)-1; t=c[-1]
                for q in a: t*=q+n
                for q in b: t/=q+n
                c.append(t/(n+1))
            return c[k]
        return f
    s=ser.compose_coeffs(co(),z.s)
    if len(a)==1 and not b:
        return V(s,vpow(V(ser.const(1)-z.s,tr(eone())-z.k),-a[0]).k)
    e=z.k.K(); m=max(len(a),len(b)+1)
    import math as _m
    one_=False
    NB=3
    a0=sorted(t-(_m.ceil(t)-1)-(NA if t.denominator>1 else 0) for t in a); b0=sorted(t-(_m.ceil(t)-1)+NB for t in b)
    if any(t<=0 for t in b) or any(t<q for t,q in zip(sorted(a),a0)) or any(t>NB+1 for t in b): a0,b0=sorted(a),sorted(b); base=False
    else: base=True
    key=('pFq',tuple(a0),tuple(b0),elkey(e))
    # a parameter 1 cancels n!: prod(theta+b_j-1) F = z prod_{i}(theta+a_i) F + prod(b_j-1)  (one a_i=1 left out)
    if Fr(1) in a0 and max(len(a)-1,len(b))>=1:
        one_=True; m=max(len(a)-1,len(b)); key=key+('one',)
    if key not in GKEY:
        B=[Fr(1)] if one_ else [Fr(0),Fr(1)]
        for q in b0: B=[ (B[i-1] if i else 0)+(B[i]*(q-1) if i<len(B) else 0) for i in range(len(B)+1)]
        A=[Fr(1)]; a1=list(a0)
        if one_: a1.remove(Fr(1))
        for q in a1: A=[ (A[i-1] if i else 0)+(A[i]*q if i<len(A) else 0) for i in range(len(A)+1)]
        co_=[ec(B[i] if i<len(B) else 0)-e*ec(A[i] if i<len(A) else 0) for i in range(m+1)]
        g=[newgen('prim',dg=None) for _ in range(m)]
        w=e.der()*e.inv(); li=co_[m].inv()
        G=[Tr({((j,1),):eone()}) for j in g]
        for i in range(m-1): GEN[g[i]]['dg']=G[i+1]*tr(w)
        tpt=Tr({})
        if one_:
            c1=Fr(1)
            for q in b0: c1*=q-1
            tpt=tr(ec(c1)*li)
        for i in range(m): tpt=tpt-G[i]*tr(co_[i]*li)
        GEN[g[m-1]]['dg']=tpt*tr(w)
        GKEY[key]=(G,w.inv())
    G,wi=GKEY[key]; r=G[0]
    if base:
        rest=list(a0)
        for q in sorted(a):          # F(a+1) = (theta+a)/a F(a)
            c=next(t for t in rest if (q-t).denominator==1); rest.remove(c)
            while c<q: r=(r.der()*tr(wi)+r*tr(ec(c)))*tr(ec(1/c)); c+=1
        rest=list(b0)
        for q in sorted(b):          # F(b-1) = (theta+b-1)/(b-1) F(b)
            c=next(t for t in rest if (q-t).denominator==1); rest.remove(c)
            while c>q: r=(r.der()*tr(wi)+r*tr(ec(c-1)))*tr(ec(1/(c-1))); c-=1
    return V(s,r)
def vI():
    key='I'
    if key not in RADM:
        for (st,t,ts) in RADS:
            pass
        t=add_level([ec(-1),ezero()],rad=True); RADM[key]=t
    return RADM[key]
def vsincos(u):
    I=vI(); e=u.k.K()
    key=('cis',elkey(e))
    if key not in GKEY: GKEY[key]=newgen('exp',du=tr(e.der()*I),us=None)
    j=GKEY[key]; E=Tr({((j,1),):eone()}); Ei=Tr({((j,-1),):eone()})
    from flint import fmpq_series
    p=ser.pser(u.s,u.s.abs()); n=u.s.abs()
    # sin, cos from their Taylor series
    import math
    c=ser.compose_coeffs(lambda k:Fr((-1)**k,math.factorial(2*k)),u.s*u.s)
    s=ser.compose_coeffs(lambda k:Fr((-1)**k,math.factorial(2*k+1)),u.s*u.s)*u.s
    h=tr(ec(Fr(1,2)))
    return V(s,(E-Ei)*h*tr(I.inv())),V(c,(E+Ei)*h)
def prim(name,u,ds):
    """antiderivative generator with g(0)=0; ds: derivative V"""
    key=(name,tuple(sorted((k,elkey(v)) for k,v in u.k.d.items())))
    if key not in GKEY: GKEY[key]=newgen('prim',dg=ds.k)
    s=ds.s
    if s.v<0: raise SFail('prim')
    c=[fmpq(0)]*(s.v+1)+[a/(s.v+i+1) for i,a in enumerate(s.c)]
    return V(S(0,c,s.abs()+1),Tr({((GKEY[key],1),):eone()}))
def sder(s):
    return S(s.v-1,[a*(s.v+i) for i,a in enumerate(s.c)],s.n)
def vder(u): return V(sder(u.s),u.k.der())
def add(a,b): return V(a.s+b.s,a.k+b.k)
def sub(a,b): return V(a.s-b.s,a.k-b.k)
def mul(a,b): return V(a.s*b.s,a.k*b.k)
def div(a,b): return V(a.s*b.s.inv(),a.k*b.k.inv())
def ratconst(ast):
    t=ast[0]
    if t=='num': return ast[1]
    if t=='neg': return -ratconst(ast[1])
    if t=='fact':
        import math
        q=ratconst(ast[1]); return Fr(math.factorial(int(q)))
    if t in '+-*/':
        a,b=ratconst(ast[1]),ratconst(ast[2])
        return a+b if t=='+' else a-b if t=='-' else a*b if t=='*' else a/b
    raise Fail('not const')
def ev(ast,env,defs,depth=0):
    if depth>300: raise Fail('depth')
    t=ast[0]; E=lambda a:ev(a,env,defs,depth+1)
    if t=='num': return vc(ast[1])
    if t=='sym':
        if ast[1] in env: return env[ast[1]]
        if ast[1]=='Pi': return vc(1)
        raise Fail('unknown '+ast[1])
    if t=='neg': a=E(ast[1]); return V(-a.s,-a.k)
    if t=='fact': return vc(ratconst(ast))
    if t=='+': return add(E(ast[1]),E(ast[2]))
    if t=='-': return sub(E(ast[1]),E(ast[2]))
    if t=='*': return mul(E(ast[1]),E(ast[2]))
    if t=='/': return div(E(ast[1]),E(ast[2]))
    if t=='^':
        return vpow(E(ast[1]),ratconst(ast[2]))
    if t=='ap':
        d=defs[ast[1]]
        if d[0]=='val': 
            if ast[2] is None or (len(ast[2])==1 and ast[2][0]==('sym',d[1])): return d[2]
            raise Fail('unknown at other argument')
        if d[0]=='imp':
            arg=env[env['__var__']] if ast[2] is None else E(ast[2][0])
            return imp_at(d[1],d[2],arg)
        par,body,dd=d
        if ast[2] is None: arg=env[env['__var__']]
        else: arg=E(ast[2][0])
        return ev(body,{par:arg,'__var__':par},dd,depth+1)
    if t=='dap':
        d=defs[ast[1]]; 
        if d[0]=='val' or not (len(ast[2])==1 and ast[2][0]==('sym',env['__var__'])): raise Fail('derivative at other argument')
        r=ev(('ap',ast[1],ast[2]),env,defs,depth+1)
        for _ in range(ast[3]): r=vder(r)
        return r
    if t=='fn':
        f,a=ast[1],ast[2]
        if f=='sqrt': return vpow(E(a[0]),Fr(1,2))
        if f=='exp': return vexp(E(a[0]))
        if f in('log','ln'): return vlog(E(a[0]))
        if f in('besseli','bessel_i','besselj','bessel_j'):
            return vbessel('I' if f[-1]=='i' else 'J',int(ratconst(a[0])),E(a[1]))
        if f in('hypergeom','hypergeometric','hypergeometricpfq') and len(a)==3 and a[0][0]=='list':
            return vhyper([ratconst(c) for c in a[0][1]],[ratconst(c) for c in a[1][1]],E(a[2]))
        if re.match(r'\dF\d$',f,re.I):
            p,q=int(f[0]),int(f[2])
            if len(a)==p+q+1: return vhyper([ratconst(c) for c in a[:p]],[ratconst(c) for c in a[p:p+q]],E(a[-1]))
            if len(a)==3 and a[0][0]=='list': return vhyper([ratconst(c) for c in a[0][1]],[ratconst(c) for c in a[1][1]],E(a[2]))
        if f in('sinh','cosh','tanh','sech','csch','coth'):
            u=E(a[0]); p=vexp(u); q=V(p.s.inv(),p.k.inv()); h=vc(Fr(1,2))
            sh=mul(sub(p,q),h); ch=mul(add(p,q),h)
            return {'sinh':lambda:sh,'cosh':lambda:ch,'tanh':lambda:div(sh,ch),'sech':lambda:div(vc(1),ch),'csch':lambda:div(vc(1),sh),'coth':lambda:div(ch,sh)}[f]()
        if f in('sin','cos','tan','sec','csc','cot'):
            sn,cs=vsincos(E(a[0]))
            return {'sin':lambda:sn,'cos':lambda:cs,'tan':lambda:div(sn,cs),'sec':lambda:div(vc(1),cs),'csc':lambda:div(vc(1),sn),'cot':lambda:div(cs,sn)}[f]()
        if f=='int':  # int_0^x
            return prim('int',E(a[0]),E(a[0]))
        if f=='diff': return vder(E(a[0]))
        if f=='erf':      # convention: Pi is replaced by 1 (only for formulas homogeneous of degree 0 in Pi)
            u=E(a[0]); u2=mul(u,u); g=vexp(V(-u2.s,-u2.k)); p=prim('erf',u,mul(g,vder(u))); return mul(vc(2),p)
        if f in('elliptick','elliptice'):   # K(k)=Pi/2 2F1(1/2,1/2;1;k^2), E(k)=Pi/2 2F1(-1/2,1/2;1;k^2), Pi->1 as above
            u=E(a[0]); return mul(vc(Fr(1,2)),vhyper([Fr(1,2) if f[-1]=='k' else Fr(-1,2),Fr(1,2)],[1],mul(u,u)))
        if f in('asinh','arcsinh'):
            u=E(a[0]); w=add(u,vpow(add(vc(1),mul(u,u)),Fr(1,2))); return vlog(w)
        if f in('atanh','arctanh'):
            u=E(a[0]); return mul(vc(Fr(1,2)),vlog(div(add(vc(1),u),sub(vc(1),u))))
        if f in('asin','arcsin'):
            u=E(a[0]); return prim('asin',u,div(vder(u),vpow(sub(vc(1),mul(u,u)),Fr(1,2))))
        if f in('atan','arctan'):
            u=E(a[0]); return prim('atan',u,div(vder(u),add(vc(1),mul(u,u))))
        if f in('serreverse','revert','reversion','series_reversion','seriesreversion'):
            if len(a)>1: raise Fail('rev args')
            return reversion(E(a[0]))
    raise Fail('no rule for '+str(ast[1]))
# ---------- algebraic equations
MC=fmpz_mpoly_ctx.get(('X','Y'),Ordering.lex)
MX,MY=MC.gens()
def minpoly_level0(e):
    """polynomial over Q(x) annihilating e in K (characteristic polynomial, built up the tower)"""
    e=e.low()
    if e.l==0: return [-e,eone()]
    l=e.l; m=T.m[l]
    # char poly over level l-1 by linear algebra (Faddeev-LeVerrier)
    cols=[]; b=eone(); g=gen(l)
    for i in range(m):
        cols.append((e*b).lift(l).c); b=b*g
    A=[[cols[j][i] for j in range(m)] for i in range(m)]
    M=[[ezero() for _ in range(m)] for _ in range(m)]; c=[eone()]
    I=lambda i,j: eone() if i==j else ezero()
    Mk=[[I(i,j) for j in range(m)] for i in range(m)]
    for k in range(1,m+1):
        AM=[[sum((A[i][r]*Mk[r][j] for r in range(m)),ezero()) for j in range(m)] for i in range(m)]
        ck=-(sum((AM[i][i] for i in range(m)),ezero())*ec(Fr(1,k)))
        c.append(ck)
        Mk=[[AM[i][j]+(ck if i==j else ezero()) for j in range(m)] for i in range(m)]
    p=[x.low() for x in reversed(c)]          # low degree first
    lv=max(x.l for x in p)
    if lv==0: return p
    # take norm down: product over conjugates of the coefficient tower -- resultant; only quadratic steps
    while lv>0:
        if T.m[lv]!=2: raise Fail('minpoly')
        r0,r1=T.rel[lv]
        a=[x.lift(lv).c[0] for x in p]; b=[x.lift(lv).c[1] for x in p]
        a=ptrim(list(a)); b=ptrim(list(b))
        # (a+b t)(a+b(r1-t)) = a^2 + a b r1 - b^2 r0
        p=psub(padd(pmul(a,a),[x*r1 for x in pmul(a,b)]),[x*r0 for x in pmul(b,b)])
        p=[x.low() for x in p]; lv=max(x.l for x in p)
    return p
def to_mpoly(p):
    """list of level-0 El (coefficients in Y) -> primitive integer polynomial in X,Y"""
    D=Z1
    for e in p:
        d=e.c.d; D=D*(d//d.gcd(D))
    r=MC.from_dict({})
    for i,e in enumerate(p):
        n=e.c.n*(D//e.c.d)
        r=r+MC.from_dict({(j,i):int(c) for j,c in enumerate(n.coeffs()) if c!=0})
    return r
def eval_mp(P,sx,sy):
    pw={}
    r=None
    dy=max((k[1] for k in P.to_dict()),default=0)
    ys=[ser.const(1)]
    for i in range(int(dy)): ys.append(ys[-1]*sy)
    co={}
    for (i,j),c in P.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(c)
    for j,d in co.items():
        c=[0]*(max(d)+1)
        for i,v in d.items(): c[i]=v
        t=S(0,[fmpq(v) for v in c],ser.CAP)*ys[j]
        r=t if r is None else r+t
    return r
def solve_level(P,sy):
    """P in Z[X,Y], sy: series known to be a root (or its initial terms). returns V"""
    c,fs=P.factor()
    good=[]
    for f,k in fs:
        if max(int(e[1]) for e in f.to_dict())==0: continue
        r=eval_mp(f,None,sy)
        if r.n<=0: good.append(f)
    if len(good)!=1: raise Fail('factor choice %d'%len(good))
    f=good[0]
    co={}
    for (i,j),v in f.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(v)
    m=max(co); pol=lambda j: fmpz_poly([co.get(j,{}).get(i,0) for i in range(max(co.get(j,{0:0}))+1)])
    lc=pol(m)
    if m==1: return V(sy,tr(El(0,mk(-pol(0),lc))))
    key=('lev',str(f),str(sy.c[:12]),sy.v)
    if key not in RADM: RADM[key]=add_level([El(0,mk(-pol(j),lc)) for j in range(m)])
    return V(sy,tr(RADM[key])),f,m
def series_roots(P):
    """power series roots Y(X) of the factors of P with a simple rational start; yields (factor, series)"""
    c,fs=P.factor(); res=[]
    for f,k in fs:
        co={}
        for (i,j),v in f.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(v)
        if max(co)==0: continue
        for sh in range(0,3):
            # Y = X^sh W
            c2={}
            for j,dd in co.items():
                for i,v in dd.items(): c2.setdefault(j,{})[i+sh*j]=v
            lo=min(i for dd in c2.values() for i in dd)
            c2={j:{i-lo:v for i,v in dd.items()} for j,dd in c2.items()}
            p0=fmpz_poly([c2.get(j,{}).get(0,0) for j in range(max(c2)+1)])
            if p0==0 or p0.degree()<1: continue
            dp=p0.derivative()
            for g,e in p0.factor()[1]:
                if g.degree()!=1 : continue
                r=fmpq(-int(g[0]),int(g[1]))
                if sh and r==0: continue
                if e!=1: continue
                w=S(0,[r],ser.CAP) if r!=0 else S(ser.CAP,[],0)
                for _ in range(12):
                    val=None; der=None; pw=ser.const(1)
                    ev0=S(ser.CAP,[],0); ev1=S(ser.CAP,[],0); pj=[ser.const(1)]
                    for j in range(1,max(c2)+1): pj.append(pj[-1]*w)
                    for j,dd in c2.items():
                        cc=[0]*(max(dd)+1)
                        for i,v in dd.items(): cc[i]=v
                        cs=S(0,[fmpq(v) for v in cc],ser.CAP)
                        ev0=ev0+cs*pj[j]
                        if j: ev1=ev1+cs*pj[j-1]*ser.const(j)
                    if ev0.n<=0: break
                    w=w-ev0*ev1.inv()
                res.append((f,w.shift(sh) if w.n>0 else w))
    return res
def imp_at(f,s0,arg):
    a=arg.k.K()
    if arg.s.v<1 and not (arg.s.v==0): raise SFail('composition')
    if arg.s.v<1: raise SFail('composition at nonzero point')
    st=ser.compose_coeffs(lambda k:Fr(int(s0.coeff(k).p),int(s0.coeff(k).q)) if k<s0.abs() else Fr(0),arg.s)
    co={}
    for (i,j),v in f.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(v)
    p=[]
    for j in range(max(co)+1):
        t=ezero()
        for i,v in co.get(j,{}).items(): t=t+ec(v)*a**i
        p.append(t.low())
    if max(e.l for e in p)==0:
        r=solve_level(to_mpoly(p),st); return r[0] if isinstance(r,tuple) else r
    key=('imp',tuple(elkey(e) for e in p),str(st.c[:12]),st.v)
    if key not in RADM:
        li=p[-1].inv(); RADM[key]=add_level([-(e*li) for e in p[:-1]])
    return V(st,tr(RADM[key]))
def srev(s):
    from flint import fmpq_series
    if s.v!=1: raise SFail('reversion')
    n=s.abs(); return S(0,ser.pser(s,n).reversion().coeffs(),n)
def reversion(u):
    p=minpoly_level0(u.k.K()); P=to_mpoly(p)     # P(x,u)=0  =>  P(rev, x)=0
    Q=MC.from_dict({(j,i):c for (i,j),c in P.to_dict().items()})
    r=solve_level(Q,srev(u.s))
    return r[0] if isinstance(r,tuple) else r
class RA:   # rational function in the unknown over K
    __slots__=('n','d')
    def __init__(s,n,d): s.n=n; s.d=d
def evA(ast,env,defs,name,var):
    t=ast[0]; E=lambda a:evA(a,env,defs,name,var)
    if t=='ap' and ast[1]==name:
        if ast[2] is None or (len(ast[2])==1 and ast[2][0]==('sym',var)): return RA([ezero(),eone()],[eone()])
        raise Fail('functional equation')
    if t=='neg': a=E(ast[1]); return RA([-e for e in a.n],a.d)
    if t in('+','-'):
        a,b=E(ast[1]),E(ast[2]); bn=b.n if t=='+' else [-e for e in b.n]
        if a.d==b.d or (len(a.d)==1 and len(b.d)==1 and (a.d[0]-b.d[0]).iszero()): return RA(padd(a.n,bn),a.d)
        return RA(padd(pmul(a.n,b.d),pmul(bn,a.d)),pmul(a.d,b.d))
    if t=='*': a,b=E(ast[1]),E(ast[2]); return RA(pmul(a.n,b.n),pmul(a.d,b.d))
    if t=='/':
        a,b=E(ast[1]),E(ast[2])
        if not b.n: raise ZeroDivisionError
        return RA(pmul(a.n,b.d),pmul(a.d,b.n))
    if t=='^':
        k=ratconst(ast[2])
        if k.denominator==1:
            a=E(ast[1]); k=int(k)
            if k<0: a=RA(a.d,a.n); k=-k
            n=[eone()]; d=[eone()]
            for _ in range(k): n=pmul(n,a.n); d=pmul(d,a.d)
            return RA(n,d)
    # anything else must not contain the unknown
    def has(a):
        return isinstance(a,(tuple,list)) and ((len(a)>1 and a[0]=='ap' and a[1]==name) or any(has(b) for b in a))
    if has(ast): raise Fail('unknown inside function')
    v=ev(ast,env,defs)
    return RA(ptrim([v.k.K()]),[eone()])
def algeq(lhs,rhs,env,defs,name,var,sy):
    a=evA(('-',lhs,rhs),env,defs,name,var)
    p=a.n
    if not p: raise Fail('trivial equation')
    p=[e.low() for e in p]
    if max(e.l for e in p)>0:
        # norm down to Q(x)
        lv=max(e.l for e in p)
        while lv>0:
            if T.m[lv]!=2: raise Fail('norm')
            r0,r1=T.rel[lv]
            A=ptrim([x.lift(lv).c[0] for x in p]); B=ptrim([x.lift(lv).c[1] for x in p])
            p=psub(padd(pmul(A,A),[x*r1 for x in pmul(A,B)]),[x*r0 for x in pmul(B,B)])
            p=[x.low() for x in p]; lv=max(x.l for x in p)
    P=to_mpoly(p)
    # drop denominators' common zeros: handled by factor choice
    r=solve_level(P,sy)
    return r[0] if isinstance(r,tuple) else r
