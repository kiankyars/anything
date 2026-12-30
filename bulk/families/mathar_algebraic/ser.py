# Laurent series over Q, x^v*(p0+p1 x+...+O(x^n)); exact rational arithmetic (cross-check of the terms)
import flint
from flint import fmpq_series, fmpq
from fractions import Fraction as Fr
CAP=80
def setcap(n):
    global CAP; CAP=n; flint.ctx.cap=n
setcap(80)
def F(q):
    q=Fr(q); return fmpq(q.numerator,q.denominator)
class S:
    __slots__=('v','c','n')   # c: list of fmpq, n: number of known coefficients (relative precision)
    def __init__(s,v,c,n):
        c=list(c)[:n]
        i=0
        while i<len(c) and c[i]==0: i+=1
        if i==len(c): s.v=v+n; s.c=[]; s.n=0     # zero to known precision
        else: s.v=v+i; s.c=c[i:]; s.n=n-i
    def abs(s): return s.v+s.n
    def ser(s): return fmpq_series(s.c+[fmpq(0)]*0,prec=max(s.n,1))
    def coeff(s,k):
        if k>=s.abs(): raise IndexError
        i=k-s.v
        return s.c[i] if 0<=i<len(s.c) else fmpq(0)
    def __add__(a,b):
        ab=min(a.abs(),b.abs()); v=min(a.v,b.v)
        if ab<=v: return S(ab,[],0)
        c=[fmpq(0)]*(ab-v)
        for i,e in enumerate(a.c):
            if a.v+i<ab: c[a.v+i-v]+=e
        for i,e in enumerate(b.c):
            if b.v+i<ab: c[b.v+i-v]+=e
        return S(v,c,ab-v)
    def __neg__(a): return S(a.v,[-e for e in a.c],a.n)
    def __sub__(a,b): return a+(-b)
    def __mul__(a,b):
        n=min(a.n,b.n)
        if n<=0: return S(min(a.v+b.abs(),b.v+a.abs()),[],0) if (a.n<=0 or b.n<=0) else None
        return S(a.v+b.v,(fmpq_series(a.c[:n],prec=n)*fmpq_series(b.c[:n],prec=n)).coeffs(),n)
    def inv(a):
        if a.n<=0: raise ZeroDivisionError
        return S(-a.v,(fmpq_series([1],prec=a.n)/fmpq_series(a.c,prec=a.n)).coeffs(),a.n)
    def __truediv__(a,b): return a*b.inv()
    def ipow(a,k):
        if k<0: return a.inv().ipow(-k)
        r=const(1); b=a
        while k:
            if k&1: r=r*b
            k>>=1
            if k: b=b*b
        return r
    def shift(a,k): return S(a.v+k,a.c,a.n)
def const(q): return S(0,[F(q)],CAP)
def var(): return S(1,[fmpq(1)],CAP)
def iroot(q,m):
    # exact m-th root of a positive rational or None
    q=Fr(int(q.p),int(q.q))
    def r(n):
        if n<0: return None
        k=round(n**(1.0/m)) if n<2**900 else int(flint.fmpz(n).root(m))
        for t in (k-1,k,k+1):
            if t>=0 and t**m==n: return t
        k=int(flint.fmpz(n).root(m)); return k if k**m==n else None
    s=1
    if q<0:
        if m%2==0: return None
        s=-1; q=-q
    a,b=r(q.numerator),r(q.denominator)
    if a is None or b is None: return None
    return Fr(s*a,b)
class SFail(Exception): pass
def spow(a,r):
    r=Fr(r)
    if r.denominator==1: return a.ipow(r.numerator)
    if a.n<=0: raise SFail('zero base')
    q=r.denominator
    if a.v%q: raise SFail('Puiseux')
    c0=a.c[0]; root=iroot(c0,q)
    if root is None: raise SFail('irrational root')
    u=fmpq_series([e/c0 for e in a.c],prec=a.n)
    w=(u.log()*F(r)).exp()
    return S(a.v//q*r.numerator,w.coeffs(),a.n).__mul__(const(root**r.numerator))
def need0(a):
    if a.v<0 : raise SFail('pole in exp')
def pser(a,n):   # as ordinary power series
    c=[fmpq(0)]*a.v+a.c
    return fmpq_series(c[:n],prec=n)
def sexp(a):
    need0(a)
    if a.n>0 and a.v==0: raise SFail('exp of constant')
    n=max(1,a.abs()); return S(0,pser(a,n).exp().coeffs(),n)
def slog(a):
    if a.n<=0 or a.v!=0 or a.c[0]!=1: raise SFail('log needs 1+...')
    r=fmpq_series(a.c,prec=a.n).log(); return S(0,r.coeffs(),a.n)
def compose_coeffs(f,z,n=None):
    # sum f(k) z^k , z.v>=1
    if z.v<1: raise SFail('hyper arg')
    N=z.abs(); r=const(0); p=const(1); k=0
    r=S(0,[F(f(0))],N)
    while True:
        k+=1; p=p*z
        if p.n<=0 or p.v>=N or k>400: break
        r=r+p*const(f(k))
    return r
