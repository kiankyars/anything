# exact product form  exp(ex*Pi) * Pi^pi * prod Gamma(a)^e * Alg ,  Alg = sign * prod p^x * prod Node^x
import ast, math
from fractions import Fraction as Fr
from math import gcd, log
import flint
from flint import arb, acb, fmpq, ctx
def lcm(a,b): return a*b//gcd(a,b)
def factor(n):
    f={};d=2
    while d*d<=n:
        while n%d==0: f[d]=f.get(d,0)+1; n//=d
        d+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
class Alg:
    """sg in {-1,0,1}; pr: prime->Fr ; nd: node->Fr (node: Sum or Sin, positive real unless integer exponent)"""
    __slots__=('sg','pr','nd')
    def __init__(s,sg=1,pr=None,nd=None):
        s.sg=sg; s.pr={k:v for k,v in (pr or {}).items() if v!=0}; s.nd={k:v for k,v in (nd or {}).items() if v!=0}
    @staticmethod
    def rat(q):
        q=Fr(q)
        if q==0: return Alg(0)
        d=factor(abs(q.numerator))
        d={p:Fr(e) for p,e in d.items()}
        for p,e in factor(q.denominator).items(): d[p]=d.get(p,0)-e
        return Alg(1 if q>0 else -1,d)
    def key(s): return (s.sg,tuple(sorted(s.pr.items())),tuple(sorted(((k.key(),v) for k,v in s.nd.items()),key=repr)))
    def israt(s): return not s.nd and all(v.denominator==1 for v in s.pr.values())
    def torat(s):
        r=Fr(s.sg)
        for p,e in s.pr.items(): r*=Fr(p)**int(e)
        return r
    def __mul__(a,b):
        pr=dict(a.pr)
        for p,e in b.pr.items(): pr[p]=pr.get(p,0)+e
        nd=dict(a.nd)
        for p,e in b.nd.items(): nd[p]=nd.get(p,0)+e
        return Alg(a.sg*b.sg,pr,nd)
    def pow(a,r):
        r=Fr(r)
        if a.sg==0: assert r>0; return a
        if r.denominator==1: sg=a.sg if r.numerator%2 else 1
        else:
            if a.val(200)<0: raise ValueError('root of negative')
            assert a.val(200)>0
            sg=1
            if a.sg<0: raise ValueError('sign inside a node')
            for n in a.nd:
                if n.val(200)<0: raise ValueError('negative node')
        return Alg(sg,{p:e*r for p,e in a.pr.items()},{n:e*r for n,e in a.nd.items()})
    def val(s,prec):
        old=ctx.prec; ctx.prec=prec
        try:
            r=arb(s.sg)
            for p,e in s.pr.items(): r=r*rpow(arb(p),e)
            for n,e in s.nd.items(): r=r*rpow(n.val(prec),e)
            return r
        finally: ctx.prec=old
    def height(s): return sum(abs(float(e))*log(p) for p,e in s.pr.items())+sum(abs(float(e))*n.height() for n,e in s.nd.items())
    def gens(s,G,top=False):
        """collect radicals: G[('p',p)] = lcm of denominators, G[('n',node)] likewise, G['sin'] = lcm N"""
        for p,e in s.pr.items():
            if not top: G[('p',p)]=lcm(G.get(('p',p),1),e.denominator)
        for n,e in s.nd.items():
            if not top: G[('n',n)]=lcm(G.get(('n',n),1),e.denominator)
            n.gens(G)
def rpow(x,e):
    e=Fr(e)
    if e.denominator==1:
        k=int(e); return x**k if k>=0 else 1/(x**(-k))
    y=x.root(e.denominator); k=e.numerator
    return y**k if k>=0 else 1/(y**(-k))
class Sum:
    def __init__(s,terms): s.t=tuple(terms); s._k=('S',tuple(sorted((t.key() for t in s.t),key=repr)))
    def key(s): return s._k
    def __hash__(s): return hash(s._k)
    def __eq__(a,b): return a._k==b._k
    def val(s,prec):
        old=ctx.prec; ctx.prec=prec
        try:
            r=arb(0)
            for t in s.t: r+=t.val(prec)
            return r
        finally: ctx.prec=old
    def height(s): return sum(t.height() for t in s.t)+log(len(s.t))
    def gens(s,G):
        for t in s.t: t.gens(G)
class Sin:
    """sin(pi*r)"""
    def __init__(s,r): s.r=Fr(r); s._k=('sin',s.r)
    def key(s): return s._k
    def __hash__(s): return hash(s._k)
    def __eq__(a,b): return a._k==b._k
    def val(s,prec):
        old=ctx.prec; ctx.prec=prec
        try: return arb.sin_pi(arb(fmpq(s.r.numerator,s.r.denominator)))
        finally: ctx.prec=old
    def height(s): return 2*log(2)
    def gens(s,G): G['sin']=lcm(G.get('sin',1),s.r.denominator)
def algadd(a,b):
    if a.sg==0: return b
    if b.sg==0: return a
    ts=[]
    for x in (a,b):
        if x.sg==1 and not x.pr and len(x.nd)==1 and list(x.nd.values())[0]==1 and isinstance(list(x.nd)[0],Sum): ts+=list(list(x.nd)[0].t)
        else: ts.append(x)
    rat=Fr(0); rest={}
    for t in ts:
        if t.israt(): rat+=t.torat(); continue
        # split off rational part: combine terms with equal radical parts
        ip={p:Fr(math.floor(e)) for p,e in t.pr.items()}
        rad=Alg(1,{p:e-ip[p] for p,e in t.pr.items()},t.nd); c=Alg(t.sg,ip).torat()
        k=rad.key(); 
        if k in rest: rest[k]=(rest[k][0]+c,rad)
        else: rest[k]=(c,rad)
    out=[Alg.rat(c)*r for c,r in rest.values() if c!=0]
    if rat!=0: out=[Alg.rat(rat)]+out
    if not out: return Alg(0)
    if len(out)==1: return out[0]
    return Alg(1,{}, {Sum(out):Fr(1)})
class Val:
    def __init__(s,ex=0,pi=0,gam=None,alg=None):
        s.ex=Fr(ex); s.pi=Fr(pi); s.gam={k:v for k,v in (gam or {}).items() if v!=0}; s.alg=alg if alg is not None else Alg()
    def tkey(s): return (s.ex,s.pi,tuple(sorted(s.gam.items())))
    def __mul__(a,b):
        g=dict(a.gam)
        for k,v in b.gam.items(): g[k]=g.get(k,0)+v
        return Val(a.ex+b.ex,a.pi+b.pi,g,a.alg*b.alg)
    def pow(a,r):
        r=Fr(r); return Val(a.ex*r,a.pi*r,{k:v*r for k,v in a.gam.items()},a.alg.pow(r))
    def __add__(a,b):
        if a.alg.sg==0: return b
        if b.alg.sg==0: return a
        if a.tkey()!=b.tkey(): raise ValueError('sum of different transcendental parts')
        return Val(a.ex,a.pi,a.gam,algadd(a.alg,b.alg))
    def neg(a): return Val(a.ex,a.pi,a.gam,Alg.rat(-1)*a.alg)
    def israt(s): return s.ex==0 and s.pi==0 and not s.gam and s.alg.israt()
    def num(s,prec=200):
        old=ctx.prec; ctx.prec=prec
        try:
            r=s.alg.val(prec)*(arb.pi()*arb(fmpq(s.ex.numerator,s.ex.denominator))).exp()
            r=r*rpow(arb.pi(),s.pi)
            for a,e in s.gam.items(): r=r*rpow(arb(fmpq(a.numerator,a.denominator)).gamma(),e)
            return r
        finally: ctx.prec=old
def parse_claim(t):
    t=t.strip().replace('^','**').replace('[','(').replace(']',')')
    return ev(ast.parse(t,mode='eval').body)
def ev(n):
    if isinstance(n,ast.Constant):
        if isinstance(n.value,int): return Val(alg=Alg.rat(n.value))
        raise ValueError('const')
    if isinstance(n,ast.Name):
        if n.id=='Pi': return Val(pi=1)
        raise ValueError('name '+n.id)
    if isinstance(n,ast.UnaryOp):
        v=ev(n.operand); return v.neg() if isinstance(n.op,ast.USub) else v
    if isinstance(n,ast.BinOp):
        a=ev(n.left);b=ev(n.right)
        if isinstance(n.op,ast.Mult): return a*b
        if isinstance(n.op,ast.Div): return a*b.pow(-1)
        if isinstance(n.op,ast.Add): return a+b
        if isinstance(n.op,ast.Sub): return a+b.neg()
        if isinstance(n.op,ast.Pow):
            if not b.israt(): raise ValueError('exponent')
            return a.pow(b.alg.torat())
    if isinstance(n,ast.Call):
        f=n.func.id; a=ev(n.args[0])
        if f=='sqrt': return a.pow(Fr(1,2))
        if f=='exp':
            if a.alg.sg==0: return Val()
            if a.ex==0 and a.pi==1 and not a.gam and a.alg.israt(): return Val(ex=a.alg.torat())
            raise ValueError('exp arg')
        if f=='Gamma':
            if not a.israt(): raise ValueError('gamma arg')
            r=a.alg.torat(); v=Val()
            while r>1: r-=1; v=v*Val(alg=Alg.rat(r))
            if r==1: return v
            if r.denominator==1: raise ValueError('gamma pole')
            while r<0: v=v*Val(alg=Alg.rat(1/r)); r+=1   # Gamma(r) = Gamma(r+1)/r
            return v*Val(gam={r:1})
        if f in('sin','cos'):
            if a.alg.sg==0 or not(a.ex==0 and a.pi==1 and not a.gam and a.alg.israt()): raise ValueError('sin arg')
            r=a.alg.torat()
            if f=='cos': r=Fr(1,2)-r
            if not 0<r<1: raise ValueError('sin range')
            return Val(alg=Alg(1,{},{Sin(r):Fr(1)}))
    raise ValueError('syntax '+ast.dump(n)[:60])
# ---------- Gamma relations
_cache={}
def relations(N):
    if N in _cache: return _cache[N]
    R=[]  # (vector dict, Alg)
    for j in range(1,N//2+1):
        # Gamma(j/N)Gamma(1-j/N) = Pi/sin(pi j/N)
        v={j:Fr(1)}; v[N-j]=v.get(N-j,Fr(0))+1; v['pi']=Fr(-1)
        R.append((v,Alg(1,{},{Sin(Fr(j,N)):Fr(-1)}) if 2*j!=N else Alg()))
    for m in factor(N):
        for a in range(1,N//m+1):
            v={}
            for k in range(m):
                j=a+k*N//m
                if j<N: v[j]=v.get(j,Fr(0))+1
            if m*a<N: v[m*a]=v.get(m*a,Fr(0))-1
            v['pi']=-Fr(m-1,2)
            z=Fr(a,N)
            R.append((v,Alg(1,{2:Fr(m-1,2)})*Alg(1,{m:Fr(1,2)-m*z})))
    _cache[N]=R
    return R
def gamma_reduce(gam,pi):
    """prod Gamma^e * Pi^pi (dict) -> Alg if it is algebraic by the reflection and multiplication relations, else None"""
    gam={k:v for k,v in gam.items() if v!=0}
    if not gam: return Alg() if pi==0 else None
    N=4
    for a in gam: N=lcm(N,a.denominator)
    R=relations(N); n=len(R)
    cols=list(range(1,N))+['pi']
    tgt={int(a*N):Fr(e) for a,e in gam.items()}; tgt['pi']=Fr(pi)
    # solve sum x_i R_i = tgt  : elimination on rows with tracking
    piv={}
    for i,(v,al) in enumerate(R):
        v=dict(v); tr={i:Fr(1)}
        for c in cols:
            if v.get(c,0)!=0:
                if c in piv:
                    pv,ptr=piv[c]; f=v[c]/pv[c]
                    for k,x in pv.items(): v[k]=v.get(k,Fr(0))-f*x
                    for k,x in ptr.items(): tr[k]=tr.get(k,Fr(0))-f*x
                else:
                    piv[c]=(v,tr); break
    x={}
    v=dict(tgt)
    for c in cols:
        if v.get(c,0)!=0:
            if c not in piv: return None
            pv,ptr=piv[c]; f=v[c]/pv[c]
            for k,y in pv.items(): v[k]=v.get(k,Fr(0))-f*y
            for k,y in ptr.items(): x[k]=x.get(k,Fr(0))+f*y
    out=Alg()
    # exact re-check of the combination
    chk={}
    for i,c in x.items():
        if c==0: continue
        for k,y in R[i][0].items(): chk[k]=chk.get(k,Fr(0))+c*y
        out=out*R[i][1].pow(c)
    for k in set(chk)|set(tgt): assert chk.get(k,0)==tgt.get(k,0)
    return out
