# eta-Laurent polynomials: dict {(qexp, ((k,e),...)) : coef},  [k] = eta(k*tau), q = exp(2 pi i tau)
import re, json, ast
from fractions import Fraction as Fr
from functools import lru_cache
class EP:
    def __init__(s,d): s.d={k:v for k,v in d.items() if v!=0}
    @staticmethod
    def const(c): return EP({(Fr(0),()):Fr(c)})
    @staticmethod
    def mono(c,qe,et):
        return EP({(Fr(qe),tuple(sorted((k,Fr(e)) for k,e in et.items() if e!=0))):Fr(c)})
    def __add__(a,b):
        b=lift(b); d=dict(a.d)
        for k,v in b.d.items(): d[k]=d.get(k,0)+v
        return EP(d)
    __radd__=__add__
    def __neg__(a): return EP({k:-v for k,v in a.d.items()})
    def __sub__(a,b): return a+(-lift(b))
    def __rsub__(a,b): return lift(b)+(-a)
    def __mul__(a,b):
        b=lift(b); d={}
        for (q1,e1),v1 in a.d.items():
            for (q2,e2),v2 in b.d.items():
                m=dict(e1)
                for k,e in e2: m[k]=m.get(k,0)+e
                key=(q1+q2,tuple(sorted((k,e) for k,e in m.items() if e!=0)))
                d[key]=d.get(key,0)+v1*v2
        return EP(d)
    __rmul__=__mul__
    def inv(a):
        if len(a.d)!=1: raise ValueError('inverse of a sum')
        ((q,e),v),=a.d.items()
        return EP({(-q,tuple((k,-x) for k,x in e)):1/v})
    def __truediv__(a,b): return a*lift(b).inv()
    def __rtruediv__(a,b): return lift(b)*a.inv()
    def __pow__(a,n):
        if isinstance(n,EP):
            assert len(n.d)<=1; n=n.d.get((Fr(0),()),Fr(0))
        n=Fr(n)
        if n.denominator==1 and n>=0:
            r=EP.const(1)
            for _ in range(int(n)): r=r*a
            return r
        if n.denominator==1: return a.inv()**(-n)
        if len(a.d)!=1: raise ValueError('root of a sum')
        ((q,e),v),=a.d.items()
        if v<=0: raise ValueError('root of negative')
        # rational root of coefficient
        num=v.numerator**abs(n.numerator); den=v.denominator**abs(n.numerator)
        def rt(x,m):
            r=round(x**(1.0/m))
            for t in (r-1,r,r+1):
                if t>=0 and t**m==x: return t
            raise ValueError('irrational root')
        c=Fr(rt(num,n.denominator),rt(den,n.denominator))
        if n<0: c=1/c
        return EP({(q*n,tuple((k,x*n) for k,x in e)):c})
def lift(x): return x if isinstance(x,EP) else EP.const(x)
Q=EP.mono(1,1,{})
def eta(k): return EP.mono(1,0,{k:1})
def eta_neg(k):  # q^(-k/24) eta at -q^k  = (−q)^k product; returned with q^(k/24) prefactor
    return EP.mono(1,0,{2*k:3,k:-1,4*k:-1})
def fm(k): return EP.mono(1,Fr(-k,24),{k:1})
def fp(k): return EP.mono(1,Fr(-k,24),{2*k:3,k:-1,4*k:-1})
def phi(k): return EP.mono(1,0,{2*k:5,k:-2,4*k:-2})
def phim(k): return EP.mono(1,0,{k:2,2*k:-1})
def psi(k): return EP.mono(1,Fr(-k,8),{2*k:2,k:-1})
def psim(k): return EP.mono(1,Fr(-k,8),{k:1,4*k:1,2*k:-1})
def chi(k): return EP.mono(1,Fr(k,24),{2*k:2,k:-1,4*k:-1})
def chim(k): return EP.mono(1,Fr(k,24),{k:1,2*k:-1})
def th2(k):
    k=Fr(k)
    if (2*k).denominator!=1: raise ValueError('theta2 arg')
    return EP.mono(2,0,{int(4*k):2,int(2*k):-1})
def th3(k): return phi(k)
def th4(k): return phim(k)
def cb(k): return EP.mono(1,0,{k:3,3*k:-1})
def cc(k): return EP.mono(3,0,{3*k:3,k:-1})
def ca(k): return phi(k)*phi(3*k)+th2(k)*th2(3*k)
def E4(k): a=th3(k)**4;b=th2(k)**4; return a*a+14*a*b+b*b
def E6(k): a=th3(k)**4;b=th2(k)**4; return (a+b)*(a*a-34*a*b+b*b)
def lam(k=1): return th2(k)**4/th3(k)**4
def negq(F):
    """substitute q -> -q (q^x -> exp(pi i x) q^x); returns EP up to a global constant phase, normalised by the caller"""
    out=EP({})
    base=None
    for (qe,et),v in F.d.items():
        tot=qe+sum(Fr(k)*e/24 for k,e in et)
        if base is None: base=tot
        df=tot-base
        assert df.denominator==1
        m=EP.const(v*(-1)**int(df))*EP.mono(1,qe,{})
        for k,e in et:
            m=m*((EP.mono(1,0,{2*k:3,k:-1,4*k:-1}) if k%2 else eta(k))**e)
        out=out+m
    return out
sig=[0]*3000
for d in range(1,3000):
    for m in range(d,3000,d): sig[m]+=d
@lru_cache(maxsize=None)
def prodser(et,n):
    c=[Fr(0)]*(n+1)
    for k,e in et:
        for j in range(1,n//k+1): c[j*k]-=e*k*sig[j]
    c=[int(x) if x.denominator==1 else x for x in c]
    a=[0]*(n+1); a[0]=1
    allint=all(isinstance(x,int) for x in c) and all(e.denominator==1 for _,e in et)
    for m in range(1,n+1):
        s=0
        for j in range(1,m+1):
            if c[j]: s+=c[j]*a[m-j]
        a[m]=s//m if allint else Fr(s)/m
    return a
def series(F,n):
    """returns (v0, coefs) with F = q^v0 * sum coefs[i] q^i, i<n"""
    ts=[(qe+sum(Fr(k)*e/24 for k,e in et),et,v) for (qe,et),v in F.d.items()]
    if not ts: return Fr(0),[0]*n
    v0=min(t[0] for t in ts); out=[Fr(0)]*n
    for t,et,v in ts:
        df=t-v0
        if df.denominator!=1: raise ValueError('nonintegral exponents')
        df=int(df)
        if df>=n: continue
        s=prodser(et,n-1-df)
        for i,x in enumerate(s): out[i+df]+=v*x
    return v0,out
# ---------- entries
ROOT='/tmp/claude-0/s/009328173979/scratchpad/oeis/seq/'
def entry(a):
    L=open(ROOT+a[:4]+'/'+a+'.seq').read().split('\n')
    D={}
    for l in L:
        m=re.match(r'%(\w) A\d+ ?(.*)',l)
        if m: D.setdefault(m.group(1),[]).append(m.group(2))
    t=''.join(x for tag in 'STU' for x in D.get(tag,[]))
    v=[int(x) for x in t.replace(' ','').split(',') if x!='']
    off=int(D['O'][0].split(',')[0])
    return D,v,off
def matches(F,a,strict=True):
    """published terms = coefficients of F (as power series in q, F itself, exponents = index n) or up to a pure shift.
       returns (ok, nterms, shift) with a(n) = [q^(n+shift)] F"""
    D,v,off=entry(a)
    n=len(v)
    v0,c=series(F,n+6)
    # leading published zeros
    z=0
    while z<n and v[z]==0: z+=1
    z2=0
    while z2<len(c) and c[z2]==0: z2+=1
    cc_=c[z2:]; w=v[z:]
    if len(cc_)<len(w): v0b,c=series(F,n+6+z2); cc_=c[z2:]
    ok=all(x==y for x,y in zip(w,cc_)) and len(cc_)>=len(w)
    # exponent of first nonzero term in F: v0+z2 ; index: off+z
    return ok,n,(v0+z2)-(off+z)
# ---------- parser of 'Expansion of ... in powers of q'
def conv(expr):
    s=expr.strip()
    s=s.replace('^','**').replace('[','(').replace(']',')')
    s=re.sub(r'\bx\b','q',s)
    return s
class P(ast.NodeVisitor):
    def __init__(s,ctx): s.ctx=ctx
    def arg(s,n):
        """argument of a function: +-q**k -> (sign,k)"""
        v=s.ev(n)
        if len(v.d)!=1: raise ValueError('arg')
        ((qe,et),c),=v.d.items()
        if et or abs(c)!=1: raise ValueError('arg')
        return (1 if c>0 else -1),qe
    def ev(s,n):
        if isinstance(n,ast.Expression): return s.ev(n.body)
        if isinstance(n,ast.Constant):
            if isinstance(n.value,int): return EP.const(n.value)
            raise ValueError('const')
        if isinstance(n,ast.UnaryOp):
            v=s.ev(n.operand)
            if isinstance(n.op,ast.USub): return -v
            return v
        if isinstance(n,ast.BinOp):
            a=s.ev(n.left); b=s.ev(n.right)
            o=n.op
            if isinstance(o,ast.Add): return a+b
            if isinstance(o,ast.Sub): return a-b
            if isinstance(o,ast.Mult): return a*b
            if isinstance(o,ast.Div): return a/b
            if isinstance(o,ast.Pow): return a**b
            raise ValueError('op')
        if isinstance(n,ast.Name):
            if n.id=='q': return Q
            if n.id in s.ctx: return s.ctx[n.id]
            raise ValueError('name '+n.id)
        if isinstance(n,ast.Call):
            fn=n.func.id if isinstance(n.func,ast.Name) else None
            if fn is None: raise ValueError('call')
            if fn=='f' and len(n.args)==2:
                a=s.arg(n.args[0]); b=s.arg(n.args[1]); return f2(a,b)
            if len(n.args)==2 and fn in('theta_2','theta_3','theta_4'): n.args=n.args[1:]
            sg,k=s.arg(n.args[0])
            if fn=='theta_2' and sg==1: return th2(k)
            if k.denominator!=1 or k<=0: raise ValueError('frac arg')
            k=int(k)
            T={'eta':(eta,None),'phi':(phi,phim),'psi':(psi,psim),'chi':(chi,chim),'f':(fp,fm),'theta_3':(phi,phim),'theta_4':(phim,phi),'b':(cb,lambda k:negq(cb(k)) if k%2 else None),'c':(cc,None),'a':(ca,lambda k:negq(ca(k))),'E_4':(E4,None),'E_6':(E6,None),'lambda':(lam,None)}
            if fn not in T: raise ValueError('fn '+fn)
            g=T[fn][0 if sg==1 else 1]
            if g is None: raise ValueError('neg '+fn)
            return g(k)
        raise ValueError('node')
def f2(a,b):
    (s1,k1),(s2,k2)=a,b
    if k1>k2: (s1,k1),(s2,k2)=(s2,k2),(s1,k1)
    if k1.denominator!=1 or k2.denominator!=1: raise ValueError('f2')
    k1=int(k1);k2=int(k2)
    r=Fr(k2,k1)
    if r==1 and s1==s2: return phi(k1) if s1==1 else phim(k1)
    if r==3 and s1==s2: return psi(k1) if s1==1 else psim(k1)
    if r==2 and s1==1 and s2==-1: return fp(k1)
    if r==2 and s1==-1 and s2==-1: return fm(k1)
    if r==2 and s1==1 and s2==1: return phim(3*k1)/chim(k1)
    if r==5 and s1==1 and s2==1: return chi(k1)*psim(3*k1)
    if r==5 and s1==-1 and s2==-1: return chim(k1)*psi(3*k1)
    raise ValueError('f2 case')
def parse(expr):
    t=ast.parse(conv(expr),mode='eval')
    return P({}).ev(t)
