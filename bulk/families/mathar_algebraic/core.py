# Exact arithmetic in  R = K[g1^(Q), g2, ...]  where K = Q(x)[t1]/(..)[t2]/(..)... is a tower of algebraic
# extensions of Q(x), and the g_j are generators whose derivative is given (exp, log, Bessel, pFq chains).
from flint import fmpz_poly, fmpq_poly, fmpz, fmpq
from fractions import Fraction as Fr
Z0=fmpz_poly([0]); Z1=fmpz_poly([1])
class Fail(Exception): pass
class RF:
    __slots__=('n','d')
    def __init__(s,n,d): s.n=n; s.d=d
    def iszero(s): return s.n==0
def mk(n,d):
    if n==0: return RF(Z0,Z1)
    if d==0: raise ZeroDivisionError
    g=n.gcd(d)
    if g!=1: n=n//g; d=d//g
    if d[d.degree()]<0: n=-n; d=-d
    return RF(n,d)
def rf_c(q):
    q=Fr(q); return RF(fmpz_poly([q.numerator]),fmpz_poly([q.denominator]))
def rf_add(a,b):
    if a.n==0: return b
    if b.n==0: return a
    if a.d==b.d: return mk(a.n+b.n,a.d)
    return mk(a.n*b.d+b.n*a.d,a.d*b.d)
def rf_neg(a): return RF(-a.n,a.d)
def rf_mul(a,b):
    if a.n==0 or b.n==0: return RF(Z0,Z1)
    return mk(a.n*b.n,a.d*b.d)
def rf_inv(a):
    if a.n==0: raise ZeroDivisionError
    return mk(a.d,a.n)
def rf_der(a):
    return mk(a.n.derivative()*a.d-a.n*a.d.derivative(),a.d*a.d)

class Tower:
    def __init__(s):
        s.m=[None]; s.rel=[None]; s.dt=[None]; s.rad=[None]; s.key=[None]
    @property
    def top(s): return len(s.m)-1
T=Tower()
def reset():
    global T,GEN,GKEY
    T.__init__(); GEN.clear(); GKEY.clear()
class El:
    __slots__=('l','c')
    def __init__(s,l,c): s.l=l; s.c=c
    def iszero(s):
        return s.c.n==0 if s.l==0 else all(e.iszero() for e in s.c)
    def lift(s,l):
        a=s
        while a.l<l:
            k=a.l+1; a=El(k,[a]+[ezero(k-1)]*(T.m[k]-1))
        return a
    def low(s):   # drop to the lowest level
        a=s
        while a.l>0 and all(e.iszero() for e in a.c[1:]): a=a.c[0]
        return a
    def __add__(a,b):
        l=max(a.l,b.l)
        if a.l<l:
            a,b=b,a
        if b.l<l:
            c=list(a.c); c[0]=c[0]+b; return El(l,c)
        if l==0: return El(0,rf_add(a.c,b.c))
        return El(l,[p+q for p,q in zip(a.c,b.c)])
    def __neg__(a):
        return El(0,rf_neg(a.c)) if a.l==0 else El(a.l,[-e for e in a.c])
    def __sub__(a,b): return a+(-b)
    def __mul__(a,b):
        l=max(a.l,b.l)
        if a.l<l: a,b=b,a
        if l==0: return El(0,rf_mul(a.c,b.c))
        if b.l<l: return El(l,[e*b for e in a.c])
        m=T.m[l]
        r=[None]*(2*m-1)
        for i,p in enumerate(a.c):
            if p.iszero(): continue
            for j,q in enumerate(b.c):
                if q.iszero(): continue
                t=p*q
                r[i+j]=t if r[i+j] is None else r[i+j]+t
        z=ezero(l-1); r=[z if e is None else e for e in r]
        return El(l,reduce_(r,l))
    def inv(a):
        if a.l==0: return El(0,rf_inv(a.c))
        if all(e.iszero() for e in a.c[1:]): return a.c[0].inv()
        l=a.l; m=T.m[l]
        if m==2:
            # norm: (p+q t)(p+q(tr-t)), t^2=r0+r1 t
            r0,r1=T.rel[l]; p,q=a.c
            N=p*p+p*q*r1-q*q*r0
            if N.iszero(): raise Fail('zero divisor')
            Ni=N.inv()
            return El(l,[((p+q*r1)*Ni).lift(l-1),((-q)*Ni).lift(l-1)])
        # extended Euclid with modulus t^m - rel
        M=[-e for e in T.rel[l]]+[eone()]
        r0,r1=M,ptrim(list(a.c)); s0,s1=[],[eone()]
        while len(r1)>1:
            q,r=pdivmod(r0,r1)
            r0,r1=r1,r
            s0,s1=s1,psub(s0,pmul(q,s1))
            if not r1: raise Fail('zero divisor')
        c=r1[0].inv()
        v=[(e*c).lift(l-1) for e in s1]
        v=v+[ezero(l-1)]*(m-len(v)) if len(v)<m else reduce_(v,l)
        return El(l,v)
    def __truediv__(a,b): return a*b.inv()
    def der(a):
        if a.l==0: return El(0,rf_der(a.c))
        l=a.l
        r=El(l,[e.der().lift(l-1) for e in a.c])
        m=T.m[l]
        s=[a.c[i]*ec(i) for i in range(1,m)]+[ezero(l-1)]
        s=El(l,[e.lift(l-1) for e in s])
        if not s.iszero(): r=r+s*T.dt[l]
        return r
    def __pow__(a,k):
        if k<0: return (a.inv())**(-k)
        r=eone(); b=a
        while k:
            if k&1: r=r*b
            k>>=1
            if k: b=b*b
        return r
def ezero(l=0):
    return El(0,RF(Z0,Z1)).lift(l)
def eone(): return El(0,RF(Z1,Z1))
def ec(q): return El(0,rf_c(q))
def ex(): return El(0,RF(fmpz_poly([0,1]),Z1))
def reduce_(r,l):
    m=T.m[l]; rel=T.rel[l]; r=list(r)
    for i in range(len(r)-1,m-1,-1):
        c=r[i]
        if c.iszero(): continue
        for j in range(m):
            if not rel[j].iszero(): r[i-m+j]=r[i-m+j]+c*rel[j]
    r=[e.lift(l-1) for e in r[:m]]
    return r
def ptrim(p):
    while p and p[-1].iszero(): p.pop()
    return p
def pmul(a,b):
    if not a or not b: return []
    r=[ezero()]*(len(a)+len(b)-1)
    for i,p in enumerate(a):
        if p.iszero(): continue
        for j,q in enumerate(b): r[i+j]=r[i+j]+p*q
    return ptrim(r)
def padd(a,b):
    n=max(len(a),len(b)); z=ezero()
    return ptrim([(a[i] if i<len(a) else z)+(b[i] if i<len(b) else z) for i in range(n)])
def psub(a,b): return padd(a,[-e for e in b])
def pdivmod(a,b):
    a=list(a); q=[ezero()]*max(0,len(a)-len(b)+1); li=b[-1].inv()
    while len(a)>=len(b):
        c=a[-1]*li; k=len(a)-len(b); q[k]=c
        for i in range(len(b)-1): a[k+i]=a[k+i]-c*b[i]
        a.pop(); ptrim(a)
    return ptrim(q),a
def pder(p): return ptrim([p[i]*ec(i) for i in range(1,len(p))])
def add_level(rel,key=None,rad=None):
    # new algebraic element t with t^m = sum rel[i] t^i ; derivative from the relation
    l=T.top+1; m=len(rel)
    rel=[e.lift(l-1) for e in rel]
    T.m.append(m); T.rel.append(rel); T.dt.append(None); T.rad.append(rad); T.key.append(key)
    if rad is not None:           # t^m = c : t' = c'/(m c) t
        c=rel[0]; d=c.der()*c.inv()*ec(Fr(1,m))
        T.dt[l]=El(l,[ezero(l-1),d.lift(l-1)]+[ezero(l-1)]*(m-2))
    else:                         # P(t)=t^m-sum rel t^i: t' = (sum rel_i' t^i)/P_t(t)
        num=El(l,[e.der().lift(l-1) for e in rel])
        Pt=[(-rel[i]*ec(i)) for i in range(1,m)]+[ec(m)]
        Pt=El(l,[e.lift(l-1) for e in Pt])
        T.dt[l]=num*Pt.inv()
    return gen(l)
def gen(l):
    return El(l,[ezero(l-1),eone().lift(l-1)]+[ezero(l-1)]*(T.m[l]-2))

# ---------- transcendental generators
GEN=[]; GKEY={}     # GEN[j]=dict(kind,dg,arg)
class Tr:
    __slots__=('d',)
    def __init__(s,d): s.d={k:v for k,v in d.items() if not v.iszero()}
    def iszero(s): return not s.d
    def __add__(a,b):
        d=dict(a.d)
        for k,v in b.d.items(): d[k]=d[k]+v if k in d else v
        return Tr(d)
    def __neg__(a): return Tr({k:-v for k,v in a.d.items()})
    def __sub__(a,b): return a+(-b)
    def __mul__(a,b):
        d={}
        for k,v in a.d.items():
            for k2,v2 in b.d.items():
                kk=mmul(k,k2); w=v*v2
                d[kk]=d[kk]+w if kk in d else w
        return Tr(d)
    def inv(a):
        if not a.d: raise ZeroDivisionError
        if len(a.d)>1: raise Fail('division by non-monomial')
        (k,v),=a.d.items()
        for j,e in k:
            if GEN[j]['kind']!='exp': raise Fail('division by non-unit')
        return Tr({tuple((j,-e) for j,e in k):v.inv()})
    def __truediv__(a,b): return a*b.inv()
    def __pow__(a,k):
        if k<0: return a.inv()**(-k)
        r=tr(eone()); b=a
        while k:
            if k&1: r=r*b
            k>>=1
            if k: b=b*b
        return r
    def der(a):
        r=Tr({k:v.der() for k,v in a.d.items()})
        for k,v in a.d.items():
            for i,(j,e) in enumerate(k):
                g=GEN[j]
                if g['kind']=='exp':      # g' = u' g
                    r=r+Tr({k:v*ec(e)})*g['du']
                else:
                    k2=list(k)
                    if e==1: k2.pop(i)
                    else: k2[i]=(j,e-1)
                    r=r+Tr({tuple(k2):v*ec(e)})*g['dg']
        return r
    def K(a):        # element of K or Fail
        if not a.d: return ezero()
        if len(a.d)==1 and () in a.d: return a.d[()]
        raise Fail('not algebraic')
def mmul(k,k2):
    if not k: return k2
    if not k2: return k
    d=dict(k)
    for j,e in k2: d[j]=d.get(j,0)+e
    return tuple(sorted((j,e) for j,e in d.items() if e!=0))
def tr(e): return Tr({():e})
def newgen(kind,**kw):
    GEN.append(dict(kind=kind,**kw)); return len(GEN)-1
def elkey(e):
    e=e.low()
    if e.l==0: return (0,str(e.c.n),str(e.c.d))
    return (e.l,)+tuple(elkey(c) for c in e.c)
