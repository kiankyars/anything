# exact algebra: integer/rational polynomials (lists), rational functions, multiquadratic numbers, exponential polynomials, parser
from fractions import Fraction as Fr
from math import isqrt,gcd
import re
def trim(p):
    while p and p[-1]==0: p.pop()
    return p
def padd(a,b,s=1):
    r=[0]*max(len(a),len(b))
    for i,v in enumerate(a): r[i]+=v
    for i,v in enumerate(b): r[i]+=s*v
    return trim(r)
def pmul(a,b):
    if not a or not b: return []
    r=[0]*(len(a)+len(b)-1)
    for i,v in enumerate(a):
        if v:
            for j,w in enumerate(b): r[i+j]+=v*w
    return trim(r)
def ppow(a,k):
    r=[1]
    for _ in range(k): r=pmul(r,a)
    return r
def prod(*ps):
    r=[1]
    for p in ps: r=pmul(r,p)
    return r
def fac(c,k): # 1 - c z^k
    return [1]+[0]*(k-1)+[-c]
def pdivmod_low(N,D):
    """exact division N/D as power series polynomial; returns quotient if D | N else None (D[0]!=0)"""
    N=trim([Fr(v) for v in N]); D=trim(list(D))
    if not N: return []
    if len(N)<len(D): return None
    q=[0]*(len(N)-len(D)+1); R=N[:]
    for i in range(len(q)-1,-1,-1):
        c=R[i+len(D)-1]/D[-1]; q[i]=c
        if c:
            for j,w in enumerate(D): R[i+j]-=c*w
    return trim(q) if not any(R) else None
def series(N,D,m):
    """first m coefficients of N/D, D[0]=+-1"""
    a=[]; d0=D[0]
    for n in range(m):
        v=N[n] if n<len(N) else 0
        for k in range(1,min(n,len(D)-1)+1):
            if D[k]: v-=D[k]*a[n-k]
        a.append(v*d0 if d0 in(1,-1) else Fr(v)/d0)
    return a
class RF: # rational function
    def __init__(s,n,d=None): s.n=trim(list(n)); s.d=trim(list(d if d is not None else [1]))
    def __add__(s,o): return RF(padd(pmul(s.n,o.d),pmul(o.n,s.d)),pmul(s.d,o.d))
    def __sub__(s,o): return RF(padd(pmul(s.n,o.d),pmul(o.n,s.d),-1),pmul(s.d,o.d))
    def __mul__(s,o): return RF(pmul(s.n,o.n),pmul(s.d,o.d))
    def __truediv__(s,o):
        if not o.n: raise ZeroDivisionError
        return RF(pmul(s.n,o.d),pmul(s.d,o.n))
    def __neg__(s): return RF([-v for v in s.n],s.d)
    def power(s,e):
        if e.d!=[1] or len(e.n)>1: raise ValueError('exp')
        k=e.n[0] if e.n else 0
        if k!=int(k): raise ValueError('exp')
        k=int(k)
        return RF(ppow(s.n,k),ppow(s.d,k)) if k>=0 else RF(ppow(s.d,-k),ppow(s.n,-k))
# ---- multiquadratic numbers: dict squarefree int (sign allowed) -> Fraction
def sqfree(m):
    s=1; f=2; sg=-1 if m<0 else 1; m=abs(m)
    while f*f<=m:
        while m%(f*f)==0: m//=f*f; s*=f
        f+=1
    return sg*m,s
class MQ:
    __slots__=('d',)
    def __init__(s,d): s.d={k:v for k,v in d.items() if v}
    @staticmethod
    def of(v): return MQ({1:Fr(v)})
    def __add__(s,o):
        r=dict(s.d)
        for k,v in o.d.items(): r[k]=r.get(k,0)+v
        return MQ(r)
    def __neg__(s): return MQ({k:-v for k,v in s.d.items()})
    def __sub__(s,o): return s+(-o)
    def __mul__(s,o):
        r={}
        for a,v in s.d.items():
            for b,w in o.d.items():
                g=gcd(abs(a),abs(b)); sg=(-1 if a<0 else 1)*(-1 if b<0 else 1); c=v*w*g
                if a<0 and b<0: c=-c
                k=sg*(abs(a)//g)*(abs(b)//g); r[k]=r.get(k,0)+c
        return MQ(r)
    def rat(s):
        if not s.d: return Fr(0)
        if set(s.d)=={1}: return s.d[1]
        return None
    def inv(s):
        if not s.d: raise ZeroDivisionError
        num=MQ.of(1); a=s
        while a.rat() is None:
            k=next(k for k in a.d if k!=1)
            p=-1 if k<0 else next(q for q in range(2,abs(k)+1) if k%q==0)
            c=MQ({j:(-v if ((j<0) if p==-1 else j%p==0) else v) for j,v in a.d.items()})
            num=num*c; a=a*c
        return num*MQ.of(1/a.rat())
    def key(s): return tuple(sorted(s.d.items()))
    def ipow(s,k):
        if k<0: return s.inv().ipow(-k)
        r=MQ.of(1); b=s
        while k:
            if k&1: r=r*b
            b=b*b; k>>=1
        return r
    def sqrt(s):
        q=s.rat()
        if q is None: raise ValueError('sqrt of irrational')
        m,f=sqfree(q.numerator*q.denominator); return MQ({m:Fr(f,q.denominator)})
ONE=MQ.of(1)
class EP: # exponential polynomial: key(beta)->(beta,[coeffs MQ])
    def __init__(s,t): 
        s.t={}
        for k,(b,c) in t.items():
            c=list(c)
            while c and not c[-1].d: c.pop()
            if c: s.t[k]=(b,c)
    @staticmethod
    def const(v): v=v if isinstance(v,MQ) else MQ.of(v); return EP({ONE.key():(ONE,[v])})
    @staticmethod
    def var(): return EP({ONE.key():(ONE,[MQ.of(0),MQ.of(1)])})
    def __add__(s,o):
        r={k:(b,list(c)) for k,(b,c) in s.t.items()}
        for k,(b,c) in o.t.items():
            if k in r:
                a=r[k][1]; m=max(len(a),len(c)); z=MQ.of(0); r[k]=(b,[(a[i] if i<len(a) else z)+(c[i] if i<len(c) else z) for i in range(m)])
            else: r[k]=(b,list(c))
        return EP(r)
    def __neg__(s): return EP({k:(b,[-v for v in c]) for k,(b,c) in s.t.items()})
    def __sub__(s,o): return s+(-o)
    def __mul__(s,o):
        r=EP({})
        for b,c in s.t.values():
            for b2,c2 in o.t.values():
                bb=b*b2; cc=[MQ.of(0)]*(len(c)+len(c2)-1)
                for i,v in enumerate(c):
                    for j,w in enumerate(c2): cc[i+j]=cc[i+j]+v*w
                r=r+EP({bb.key():(bb,cc)})
        return r
    def cst(s):
        if not s.t: return MQ.of(0)
        if len(s.t)==1 and ONE.key() in s.t and len(s.t[ONE.key()][1])==1: return s.t[ONE.key()][1][0]
        return None
    def __truediv__(s,o):
        c=o.cst()
        if c is not None: return s*EP.const(c.inv())
        if len(o.t)==1:
            (b,cc),=o.t.values()
            if len(cc)==1: bi=b.inv(); return s*EP({bi.key():(bi,[cc[0].inv()])})
        raise ValueError('division by non constant')
    def power(s,e):
        if any(k!=ONE.key() for k in e.t): raise ValueError('exponent')
        c=e.t.get(ONE.key(),(ONE,[]))[1]
        if len(c)>2: raise ValueError('exponent degree')
        c0=c[0].rat() if len(c)>0 else Fr(0); c1=c[1].rat() if len(c)>1 else Fr(0)
        if c0 is None or c1 is None: raise ValueError('exponent')
        if c1==0 and c0.denominator==1:
            k=int(c0)
            if k<0: return EP.const(1)/s.power(EP.const(-k))
            r=EP.const(1)
            for _ in range(k): r=r*s
            return r
        b=s.cst()
        if b is None: raise ValueError('base')
        L=c0.denominator*c1.denominator//gcd(c0.denominator,c1.denominator)
        if L==1: B=b.ipow(int(c1)); C=b.ipow(int(c0))
        elif L==2: r=b.sqrt(); B=r.ipow(int(2*c1)); C=r.ipow(int(2*c0))
        else: raise ValueError('root')
        return EP({B.key():(B,[C])})
    def ev(s,n):
        r=MQ.of(0)
        for b,c in s.t.values():
            v=MQ.of(0)
            for a in reversed(c): v=v*MQ.of(n)+a
            r=r+v*b.ipow(n)
        return r
    def order(s): return sum(len(c) for b,c in s.t.values())
tokrx=re.compile(r'\s*(?:(\d+)|(sqrt|Sqrt|floor|ceiling|exp|cos|sin|log)|([A-Za-z])|(.))')
def tokens(s):
    out=[]; pos=0; s=s.strip()
    while pos<len(s):
        m=tokrx.match(s,pos)
        if m.group(1): out.append(('num',int(m.group(1))))
        elif m.group(2): out.append(('fn',m.group(2)))
        elif m.group(3): out.append(('id',m.group(3)))
        else: out.append(('op',m.group(4)))
        pos=m.end()
    return out
class P:
    def __init__(s,text,atom,const): s.t=tokens(text); s.i=0; s.atom=atom; s.const=const
    def pk(s): return s.t[s.i] if s.i<len(s.t) else (None,None)
    def parse(s):
        r=s.expr()
        if s.i!=len(s.t): raise ValueError('trailing '+str(s.t[s.i:][:4]))
        return r
    def expr(s):
        neg=False
        while s.pk() in(('op','-'),('op','+')): neg^=(s.pk()[1]=='-'); s.i+=1
        r=s.term(); r=-r if neg else r
        while s.pk() in(('op','+'),('op','-')):
            o=s.pk()[1]; s.i+=1; q=s.term(); r=r+q if o=='+' else r-q
        return r
    def term(s):
        r=s.factor()
        while True:
            k=s.pk()
            if k==('op','*'): s.i+=1; r=r*s.factor()
            elif k==('op','/'): s.i+=1; r=r/s.factor()
            elif k[0] in('num','id','fn') or k==('op','('): r=r*s.factor()
            else: return r
    def factor(s):
        if s.pk()==('op','-'): s.i+=1; return -s.factor()
        b=s.base()
        if s.pk()==('op','^'):
            s.i+=1
            if s.pk()==('op','-'): s.i+=1; e=-s.base()
            else: e=s.base()
            if s.pk()==('op','^'): raise ValueError('tower')
            return b.power(e)
        return b
    def base(s):
        k,v=s.pk(); s.i+=1
        if k=='num': return s.const(v)
        if k=='fn':
            if v.lower()!='sqrt': raise ValueError(v)
            if s.pk()!=('op','('): raise ValueError('sqrt')
            s.i+=1; r=s.expr(); 
            if s.pk()!=('op',')'): raise ValueError(')')
            s.i+=1; return s.atom('sqrt',r)
        if k=='id': return s.atom(v,None)
        if (k,v)==('op','('):
            r=s.expr()
            if s.pk()!=('op',')'): raise ValueError(')')
            s.i+=1; return r
        raise ValueError('syntax '+str(v))
def parse_gf(text):
    def atom(v,a):
        if v=='x': return RF([0,1])
        raise ValueError('id '+v)
    return P(text,atom,lambda v:RF([v] if v else [])).parse()
def parse_closed(text):
    def atom(v,a):
        if v=='n': return EP.var()
        if v in('i','I'): return EP.const(MQ({-1:Fr(1)}))
        if v=='sqrt':
            c=a.cst()
            if c is None: raise ValueError('sqrt')
            return EP.const(c.sqrt())
        raise ValueError('id '+v)
    return P(text,atom,lambda v:EP.const(v)).parse()
