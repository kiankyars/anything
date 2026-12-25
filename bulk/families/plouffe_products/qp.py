# Parser: text of an OEIS definition -> C * x^s * prod_{(b,a)} prod_{n>=0, an+b>0} (1-x^(an+b))^e
import re
from fractions import Fraction as F
from math import gcd
def lcm(a,b): return a*b//gcd(a,b)
def flcm(x,y):
    x=F(x);y=F(y); d=lcm(x.denominator,y.denominator)
    return F(lcm(int(x*d),int(y*d)),d)
class QP:
    __slots__=('C','s','p')
    def __init__(self,C=1,s=0,p=None):
        self.C=F(C);self.s=F(s);self.p={k:v for k,v in (p or {}).items() if v!=0}
    def mul(self,o,e=1):
        if self.C==0 or o.C==0: raise ValueError
        p=dict(self.p)
        for k,v in o.p.items(): p[k]=p.get(k,0)+v*e
        return QP(self.C*fpow(o.C,e),self.s+o.s*e,p)
    def pow(self,e):
        return QP(fpow(self.C,e),self.s*e,{k:v*e for k,v in self.p.items()})
def fpow(c,e):
    e=F(e)
    if c==1: return F(1)
    if e.denominator!=1:
        # exact roots only
        n=e.denominator
        def rt(m):
            r=round(m**(1.0/n))
            for t in (r-1,r,r+1):
                if t>=0 and t**n==m: return t
            raise ValueError('root')
        c=F(c)
        if c<0: raise ValueError
        return F(rt(c.numerator),rt(c.denominator))**e.numerator
    return F(c)**int(e)
def E(d,e=1): return QP(1,0,{(F(0),F(d)):F(e)})
def Es(*l):
    r=QP()
    for d,e in l: r=r.mul(E(d,e))
    return r
def R(b,a,e=1): # prod over n>=0 of (1-x^(an+b)), 0<b<=a
    b=F(b);a=F(a)
    if b==a: return E(a,e)
    return QP(1,0,{(b,a):F(e)})
def Rplus(b,a,e=1): return R(2*b,2*a,e).mul(R(b,a,-e))
def neg(q): # x -> -x
    if q.s.denominator!=1: raise ValueError('neg frac')
    r=QP(q.C*(-1)**int(q.s),q.s)
    for (b,a),e in q.p.items():
        if a.denominator!=1 or b.denominator!=1: raise ValueError('neg frac')
        bb=b if b else a
        if a%2==0:
            r=r.mul(R(bb,a,e) if bb%2==0 else Rplus(bb,a,e))
        else:
            for t in (bb,bb+a):
                r=r.mul(R(t,2*a,e) if t%2==0 else Rplus(t,2*a,e))
    return r
def scale(q,d):
    d=F(d); return QP(q.C,q.s*d,{(b*d,a*d):e for (b,a),e in q.p.items()})
def func(name,sg,d):
    n=name
    if n in('eta',):
        if sg<0: raise ValueError
        return QP(1,F(d)/24,E(d).p)
    if n in('theta_3','theta3','phi','θ_3','φ'): q=Es((2,5),(1,-2),(4,-2))
    elif n in('theta_4','theta4'): q=Es((1,2),(2,-1))
    elif n in('theta_2','theta2'):
        if sg<0: raise ValueError
        return QP(2,F(d)/4,Es((4*d,2),(2*d,-1)).p)
    elif n in('psi','ψ'): q=Es((2,2),(1,-1))
    elif n in('chi','χ'): q=Es((2,2),(1,-1),(4,-1))
    elif n=='f': q=Es((2,3),(1,-1),(4,-1))
    elif n=='QPochhammer1': q=E(1)
    else: raise ValueError(name)
    if sg<0: q=neg(q)
    return scale(q,d)
def ftwo(s1,i,s2,j): # Ramanujan f(a,b), a=s1 x^i, b=s2 x^j
    i=F(i);j=F(j); m=i+j; s=s1*s2
    if m<=0: raise ValueError
    r=QP()
    def fac(sg,b,a):  # prod (1+sg x^(an+b))
        return R(b,a) if sg<0 else Rplus(b,a)
    if s>0:
        r=r.mul(E(m)); r=r.mul(fac(s1,i,m)); r=r.mul(fac(s2,j,m))
        if i<=0 or j<=0: raise ValueError
        return r
    # ab=-x^m : (-a;ab): prod (1+a(ab)^k) sign alternates
    r=r.mul(fac(s1,i,2*m)); r=r.mul(fac(-s1,i+m,2*m))
    r=r.mul(fac(s2,j,2*m)); r=r.mul(fac(-s2,j+m,2*m))
    r=r.mul(fac(-1,2*m,2*m)); r=r.mul(fac(1,m,2*m))
    return r
class Fac:  # inside Product: prod of (1+sg x^(ak+b))^e
    def __init__(self,d=None): self.d=d or {}
class Lin:  # exponent a*k+b
    def __init__(self,a,b): self.a=F(a);self.b=F(b)
class Mon:  # coef * x^(Lin)
    def __init__(self,c,l): self.c=F(c);self.l=l
class Poly: # 1 + sum of monomials
    def __init__(self,c,ms): self.c=F(c);self.ms=ms
TOK=re.compile(r'\s*(theta_[234]|theta[234]|eta|phi|psi|chi|THETA3|PSI|f(?=\s*(?:\^\s*\d+)?\s*\()|Product_\{[^}]*\}|Product|Prod_\{[^}]*\}|prod_\{[^}]*\}|\d+|[a-zA-Z]|[-+*/^(),])')
def tokenize(s):
    s=s.replace('**','^').replace('−','-').replace('–','-'); out=[];i=0
    s=s.rstrip()
    while i<len(s):
        m=TOK.match(s,i)
        if not m: raise ValueError('tok '+s[i:i+10])
        out.append(m.group(1)); i=m.end()
    return out
XV=('x','q')
class P:
    def __init__(self,toks): self.t=toks;self.i=0;self.k=None
    def pk(self): return self.t[self.i] if self.i<len(self.t) else None
    def nx(self): r=self.pk(); self.i+=1; return r
    def expect(self,c):
        if self.nx()!=c: raise ValueError('expected '+c)
    def expr(self):
        v=self.term()
        while self.pk() in('+','-'):
            op=self.nx(); w=self.term(); v=add(v,w,1 if op=='+' else -1)
        return v
    def term(self):
        sg=1
        while self.pk() in('+','-'):
            if self.nx()=='-': sg=-sg
        v=self.factor()
        while True:
            p=self.pk()
            if p in('*','/'):
                self.nx(); w=self.factor(); v=mul(v,w,1 if p=='*' else -1)
            elif p is not None and (p=='(' or p[0].isalnum()) and p not in(')',','):
                w=self.factor(); v=mul(v,w,1)
            else: break
        if sg<0: v=mul(F(-1),v,1)
        return v
    def factor(self):
        if self.pk()=='-':
            self.nx(); return mul(F(-1),self.factor(),1)
        v=self.atom()
        while self.pk()=='^':
            self.nx(); e=self.expo(); v=pw(v,e)
        return v
    def expo(self):
        if self.pk()=='-': self.nx(); r=self.expo(); return mul(F(-1),r,1)
        if self.pk()=='(':
            self.nx(); v=self.expr(); self.expect(')'); return v
        return self.atom()
    def atom(self):
        t=self.nx()
        if t is None: raise ValueError('eof')
        if t=='(':
            v=self.expr(); self.expect(')'); return v
        if t.isdigit(): return F(int(t))
        if self.k is not None and t==self.k: return Lin(1,0)
        if t in XV:
            return Mon(1,Lin(0,1))
        if t=='THETA3': return func('phi',1,1)
        if t=='PSI': return func('psi',1,1)
        if t.startswith(('Product','Prod','prod')):
            m=re.match(r'\w+_\{\s*([a-zA-Z])\s*(>=|>|=)\s*(\d+)[^}]*\}',t)
            if t=='Product': kk=None;k0=1
            elif m: kk=m.group(1); k0=int(m.group(3))+(1 if m.group(2)=='>' else 0)
            else: raise ValueError('prod')
            if kk is None:
                kk=next((u for u in self.t[self.i:] if len(u)==1 and u.isalpha() and u not in XV),None)
            old=self.k; self.k=kk
            # body: product of factors up to end of multiplicative chain containing k
            v=self.prodbody(kk)
            self.k=old
            return prodeval(v,k0)
        if t in('eta','phi','psi','chi','f') or t.startswith('theta'):
            e=None
            if self.pk()=='^': self.nx(); e=self.expo()
            self.expect('(')
            a=self.expr(); b=None
            if self.pk()==',': self.nx(); b=self.expr()
            self.expect(')')
            def mm(z):
                if not isinstance(z,Mon) or z.l.a!=0 or abs(z.c)!=1: raise ValueError('arg')
                return int(z.c),z.l.b
            if b is None:
                sg,d=mm(a); v=func(t,sg,d)
            else:
                if t!='f': raise ValueError
                v=ftwo(*mm(a),*mm(b))
            if e is not None: v=pw(v,e)
            return v
        raise ValueError('atom '+t)
    def prodbody(self,kk):
        # the product extends over following factors as long as they contain the index
        v=self.factor()
        while True:
            save=self.i; p=self.pk()
            if p in('*','/') or p=='(':
                if p!='(' : self.nx()
                # does next factor contain the index?
                j=self.i; dep=0; has=False; st=j
                if j<len(self.t) and self.t[j]=='(':
                    while j<len(self.t):
                        if self.t[j]=='(':dep+=1
                        if self.t[j]==')':dep-=1
                        if self.t[j]==kk: has=True
                        j+=1
                        if dep==0: break
                if not has: self.i=save; break
                w=self.factor(); v=mul(v,w,-1 if p=='/' else 1)
            else: break
        return v
def tofac(v):
    if isinstance(v,Fac): return v
    if isinstance(v,F):
        if v==1: return Fac()
        raise ValueError('const in product')
    if isinstance(v,Poly):
        if v.c!=1: raise ValueError('poly const')
        ms=v.ms
        if len(ms)==1:
            c,a,b=ms[0]
            if abs(c)!=1: raise ValueError
            return Fac({(int(c),a,b):F(1)})
        if len(ms)==2:
            (c1,a1,b1),(c2,a2,b2)=sorted(ms,key=lambda z:(z[1],z[2]))
            if c2==1 and abs(c1)==1 and a2==2*a1 and b2==2*b1:
                # 1+c y+y^2 = (1-(c y)^3)/(1-(c y))
                s=int(c1)
                return Fac({(-s,3*a1,3*b1):F(1),(-s,a1,b1):F(-1)})
        raise ValueError('poly')
    raise ValueError('tofac')
def prodeval(v,k0):
    v=tofac(v); r=QP()
    for (sg,a,b),e in v.d.items():
        if a<=0: raise ValueError
        e0=a*k0+b
        if e0<=0 or e0>a: raise ValueError('start')
        r=r.mul(R(e0,a,e) if sg<0 else Rplus(e0,a,e))
    return r
def add(v,w,sg):
    if isinstance(v,F) and isinstance(w,F): return v+sg*w
    if isinstance(v,(F,Lin)) and isinstance(w,(F,Lin)):
        a=v if isinstance(v,Lin) else Lin(0,v); b=w if isinstance(w,Lin) else Lin(0,w)
        return Lin(a.a+sg*b.a,a.b+sg*b.b)
    def top(z):
        if isinstance(z,F): return Poly(z,[])
        if isinstance(z,Mon): return Poly(0,[(z.c,z.l.a,z.l.b)])
        if isinstance(z,Poly): return z
        raise ValueError('add')
    a=top(v);b=top(w)
    return Poly(a.c+sg*b.c,a.ms+[(sg*c,x,y) for c,x,y in b.ms])
def mul(v,w,e):
    if isinstance(v,F) and isinstance(w,F): return v*fpow(w,e)
    if isinstance(v,(F,Lin)) and isinstance(w,(F,Lin)):
        if isinstance(w,F): c=fpow(w,e); return Lin(v.a*c,v.b*c)
        if e==1 and isinstance(v,F): return Lin(w.a*v,w.b*v)
        raise ValueError
    if isinstance(v,Mon) and isinstance(w,F): return Mon(v.c*fpow(w,e),v.l)
    if isinstance(v,F) and isinstance(w,Mon): return Mon(v*fpow(w.c,e),Lin(e*w.l.a,e*w.l.b))
    if isinstance(v,Mon) and isinstance(w,Mon): return Mon(v.c*fpow(w.c,e),Lin(v.l.a+e*w.l.a,v.l.b+e*w.l.b))
    if isinstance(v,(Poly,Fac)) or isinstance(w,(Poly,Fac)):
        a=tofac(v);b=tofac(w); d=dict(a.d)
        for k,x in b.d.items(): d[k]=d.get(k,0)+e*x
        return Fac(d)
    return toqp(v).mul(toqp(w),e)
def toqp(v):
    if isinstance(v,QP): return v
    if isinstance(v,F): return QP(v)
    if isinstance(v,Mon):
        if v.l.a!=0: raise ValueError
        return QP(v.c,v.l.b)
    raise ValueError('toqp')
def pw(v,e):
    if isinstance(e,Lin):
        if isinstance(v,Mon):
            if v.l.a!=0: raise ValueError
            if abs(v.c)==1 and v.c==-1: raise ValueError('sign^k')
            return Mon(1,Lin(v.l.b*e.a,v.l.b*e.b))
        raise ValueError
    if not isinstance(e,F): raise ValueError
    if isinstance(v,F): return fpow(v,e)
    if isinstance(v,Mon): return Mon(fpow(v.c,e),Lin(v.l.a*e,v.l.b*e))
    if isinstance(v,(Poly,Fac)):
        a=tofac(v); return Fac({k:x*e for k,x in a.d.items()})
    return toqp(v).pow(e)
def periodic(q):
    """-> (C,s,N,c[1..N]) with prod (1-x^n)^c_n, integer n"""
    N=1
    for (b,a) in q.p:
        if a.denominator!=1 or b.denominator!=1: raise ValueError('frac exps')
        N=lcm(N,int(a))
    if N>2000: raise ValueError('N')
    c=[F(0)]*(N+1)
    for (b,a),e in q.p.items():
        a=int(a);b=int(b)
        for n in range(1,N+1):
            if n%a==b%a: c[n]+=e
    return q.C,q.s,N,c
def etaq(N,c):
    """exponents r_d (d|N) with c_n=sum_{d|gcd(n,N)} r_d, or None"""
    r={}
    for d in sorted(x for x in range(1,N+1) if N%x==0):
        r[d]=c[d]-sum(r[e] for e in r if d%e==0)
    for n in range(1,N+1):
        if c[n]!=sum(v for d,v in r.items() if n%d==0): return None
    return {d:v for d,v in r.items() if v!=0}
def series(C,N,c,n):
    """coeffs 0..n-1 of C*prod (1-x^m)^c_m"""
    b=[F(0)]*n; b[0]=F(1)
    # n b_n = - sum_{k} (sum_{d|k} d c_d) b_{n-k}
    g=[F(0)]*n
    for d in range(1,n):
        cd=c[(d-1)%N+1]
        if cd:
            for k in range(d,n,d): g[k]+=d*cd
    allint=all(x.denominator==1 for x in g)
    if allint:
        g=[int(x) for x in g]; bb=[0]*n; bb[0]=1
        for m in range(1,n):
            t=0
            for k in range(1,m+1):
                if g[k]: t+=g[k]*bb[m-k]
            if t%m: raise ValueError('nonint')
            bb[m]=-t//m
        return [C*x for x in bb]
    for m in range(1,n):
        t=F(0)
        for k in range(1,m+1):
            if g[k]: t+=g[k]*b[m-k]
        b[m]=-t/m
    return [C*x for x in b]
FLAG=re.compile(r'empirical|conjectur|apparent|seems|appears|guess',re.I)
def clean(s):
    s=re.sub(r'\s+',' ',s).strip()
    s=re.sub(r'\s*-\s*_[^_]+_.*$','',s)
    s=re.sub(r'\[[^\]]*\]\.?$','',s) if not 'Euler transform' in s else s
    return s
def candidates(line):
    """yield (expression string, scale k: 'in powers of q^k')"""
    s=clean(line)
    m=re.search(r'in powers of ([xq])\s*\^\s*\(?(\d+)(?:/(\d+))?\)?',s)
    k=F(1)
    if m: k=F(int(m.group(2)),int(m.group(3) or 1))
    t=s
    t=re.split(r',? in powers of |,? where |; |,? with |,? evaluated |, also|, the |, a |, i\.e\.| \(cf| \(see| is a |, for |\. | \[',t)[0]
    t=t.strip().rstrip('.').rstrip(':').strip()
    t=re.sub(r'^(Expansion of|G\.f\.:?|g\.f\.:?|G\.f\. is|Also,?|G\.f\. A\(x\):?|Given g\.f\. A\(x\)|Equals|the)\s*','',t).strip()
    t=re.sub(r'^(G\.f\.|g\.f\.)\s*[:=]?\s*','',t); t=re.sub(r'^(A\((x|q)\)|G\.f\.|g\.f\.)\s*=\s*','',t)
    t=re.sub(r'^expansion of\s*','',t,flags=re.I)
    t=re.sub(r'^\s*:\s*','',t); t=re.sub(r'\bis\b','=',t)
    for part in re.split(r'\s=\s|=(?![^{]*\})',t):
        p=part.strip()
        if p: yield p,k
def presub(p):
    inf=r'(?:inf(?:inity)?|oo|Infinity)'
    p=re.sub(r'\(?\s*Sum_\{\s*\w\s*=\s*-\s*'+inf+r'\s*\.\.\s*\+?'+inf+r'\s*\}\s*([xq])\^\(?\w\^2\)?\s*\)',' THETA3 ',p) if re.search(r'\(\s*Sum_\{',p) else re.sub(r'Sum_\{\s*\w\s*=\s*-\s*'+inf+r'\s*\.\.\s*\+?'+inf+r'\s*\}\s*([xq])\^\(?\w\^2\)?',' THETA3 ',p)
    p=re.sub(r'\(\s*Sum\s*[xq]\^\(\w\^2\)\s*,\s*\w\s*=\s*-\s*'+inf+r'\s*\.\.\s*'+inf+r'\s*\)',' THETA3 ',p)
    p=re.sub(r'QPochhammer\[\s*([xq])\s*\]',' (eta(x)/x^(1/24)) ',p)
    p=re.sub(r'QPochhammer\[\s*([xq])\^(\d+)\s*\]',r' (eta(x^\2)/x^(\2/24)) ',p)
    p=re.sub(r'QPochhammer\[\s*-\s*([xq])\s*\]',' f(x) ',p)
    p=re.sub(r'\bn\s*>\s*=\s*','n>=',p)
    p=re.sub(r'(Product_\{)\s*(\w)\s*(>=|>|=)\s*(\d+)[^}]*\}',r'\1\2\3\4}',p)
    p=re.sub(r'Jacobi theta constant|the Jacobi theta|Jacobi','',p)
    p=re.sub(r'theta_([234])(?!\s*(?:\(|\^\s*\d+\s*\())',r'theta_\1(q)',p)
    p=re.sub(r'theta_([234])\(0,\s*',r'theta_\1(',p)
    p=re.sub(r'(\d)\s*\*\s*([a-z])\s*-',r'\1*\2-',p)
    return p
def parse_expr(p):
    ps=P(tokenize(presub(p))); v=ps.expr()
    if ps.i!=len(ps.t): raise ValueError('trailing '+str(ps.t[ps.i:ps.i+4]))
    return toqp(v)
def euler(line):
    m=re.search(r'Euler transform of period[- ](\d+) sequence:?\s*\[\s*([^\]]*)\]',line)
    if not m: return None
    N=int(m.group(1)); l=[z.strip() for z in m.group(2).split(',')]
    l=[z for z in l if z and '...' not in z]
    try: l=[int(z) for z in l]
    except: return None
    if len(l)<N: return None
    if len(l)>N and any(l[i]!=l[i%N] for i in range(len(l))): return None
    return N,[F(0)]+[F(-z) for z in l[:N]]
WORDS=[
 (r'^Number of partitions of n into parts of (\d+) kinds',lambda m:E(1,-int(m[1]))),
 (r'^a\(n\) = number of partitions of n into parts of (\d+) kinds',lambda m:E(1,-int(m[1]))),
 (r'^Number of ways of writing n as a sum of (\d+) squares',lambda m:func('phi',1,1).pow(F(int(m[1])))),
 (r'^Number of (?:ordered )?ways of writing n as (?:the|a) sum of (\d+) triangular numbers',lambda m:func('psi',1,1).pow(F(int(m[1])))),
 (r'^a\(n\) is the number of partitions of n \(the partition numbers\)',lambda m:E(1,-1)),
 (r'^Number of partitions of 5n in which',None),
 (r'^Number of (\d+)-core partitions of n',lambda m:E(int(m[1]),int(m[1])).mul(E(1,-1))),
 (r"^Ramanujan's tau function",lambda m:QP(1,1,E(1,24).p)),
 (r'^Number of overpartitions of n:',lambda m:Es((2,1),(1,-2))),
 (r'^Number of overcubic partitions of n',lambda m:Es((4,1),(1,-2),(2,-1))),
 (r'^Number of partitions of n into even parts',lambda m:E(2,-1)),
 (r'^Number of partitions of n in which no parts are multiples of (\d+)',lambda m:E(int(m[1])).mul(E(1,-1))),
 (r'^Fourier coefficients of \(normalized Delta\)\^(\d+)',None),
 (r'^Number of representations of n as the sum of a square and a triangular number',lambda m:func('phi',1,1).mul(func('psi',1,1))),
 (r'^Number of representations of n as a sum of two squares and two triangular numbers',lambda m:func('phi',1,1).mul(func('psi',1,1)).pow(F(2))),
 (r'^Theta series of square lattice \(or number of ways',lambda m:func('phi',1,1).pow(F(2))),
 (r'^Theta series of simple cubic lattice; also',lambda m:func('phi',1,1).pow(F(3))),
 (r'^Product_? ?t([234])\(q\^d\); d \| (\d+)',lambda m:_pt(int(m[1]),int(m[2]))),
 (r'^Product theta(?:_)?([234])\(q\^d\); d \| (\d+)',lambda m:_pt(int(m[1]),int(m[2]))),
]
def _pt(k,N):
    r=QP()
    for d in range(1,N+1):
        if N%d==0: r=r.mul(func('theta_%d'%k,1,d))
    return r
def sqform(line):
    # Number of (integer) solutions to a^2 + b^2 + 2*c^2 + 2*d^2 = n
    m=re.match(r'^Number of (?:integer )?solutions (?:\([^)]*\) )?(?:to|of) (?:the equation )?(?:n = )?((?:\d*\*?[a-z]\^2(?: \+ )?)+)(?: = n)?',line)
    if not m: return None
    r=QP()
    for t in m[1].split('+'):
        t=t.strip()
        if not t: continue
        mm=re.match(r'^(\d*)\*?([a-z])\^2$',t)
        if not mm: return None
        r=r.mul(func('phi',1,int(mm[1] or 1)))
    return r
