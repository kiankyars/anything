import sys,json,re,math,time
sys.path.insert(0,'.')
from fractions import Fraction as F
from math import gcd
from flint import arb,acb,fmpq,fmpz,fmpz_poly,acb_poly,ctx
def lcm(a,b): return a*b//gcd(a,b)
def fq(x): x=F(x); return fmpq(x.numerator,x.denominator)
# ---------- exact CM values phi(r)=a^12*Delta(r i)/Delta(i), r=a/b>=1 ----------
_PH={}
def delta(t): return acb.modular_eta(t)**24
def Phi_poly(n):
    if n in _PH: return _PH[n]
    prec=200
    while True:
        ctx.prec=prec
        D0=delta(acb(0,1)); roots=[]
        for a in range(1,n+1):
            if n%a: continue
            d=n//a
            for b in range(d):
                if gcd(gcd(a,b),d)!=1: continue
                t=acb(arb(b)/d, arb(a)/d)
                roots.append(acb(a)**12*delta(t)/D0)
        P=acb_poly.from_roots(roots); co=[]
        ok=True
        for k in range(len(roots)+1):
            c=P[k]
            z=c.real.unique_fmpz()
            if z is None or not c.imag.contains(0) or not (c.real.rad()<arb(0.25)) : ok=False;break
            co.append(z)
        if ok: break
        prec=int(prec*1.8)
        if prec>200000: raise RuntimeError('prec')
    _PH[n]=fmpz_poly(co); return _PH[n]
_MP={}
def phi_num(r):  # arb at current precision
    a,b=r.numerator,r.denominator
    e=(acb.modular_eta(acb(0,arb(a)/b))/acb.modular_eta(acb(0,1))).real
    return arb(a)**12*e**24
def minpoly(r):
    if r in _MP: return _MP[r]
    n=r.numerator*r.denominator
    P=Phi_poly(n); fac=[f for f,_ in P.factor()[1]]
    prec=400
    while True:
        ctx.prec=prec+max(1,P.height_bits()*1)
        x=phi_num(r); c=[]
        for f in fac:
            v=arb(0)
            for k in range(f.degree(),-1,-1): v=v*x+arb(f[k])
            if v.contains(0): c.append(f)
        if len(c)==1: break
        prec*=2
        if prec>400000: raise RuntimeError('minpoly')
    f=c[0]
    ctx.prec=100
    n2=arb(0)
    for k in range(f.degree()+1): n2+=arb(f[k])**2
    h=float((n2.log()/2).upper())/f.degree()*(1+1e-9)+1e-9
    _MP[r]=(f,f.degree(),h); return _MP[r]
# ---------- monomials ----------
def primes(n):
    r={};p=2
    n=abs(n)
    while p*p<=n:
        while n%p==0: r[p]=r.get(p,0)+1;n//=p
        p+=1
    if n>1: r[n]=r.get(n,0)+1
    return r
class M:
    """sg * prod atom^e ; atoms: ('pi',),('exp',),('gam',F),('p',prime),('alg',key),('phi',r),('sin',a,N)"""
    __slots__=('sg','d')
    def __init__(self,sg=1,d=None): self.sg=sg; self.d={k:v for k,v in (d or {}).items() if v!=0}
    def mul(self,o,e=1):
        d=dict(self.d)
        for k,v in o.d.items(): d[k]=d.get(k,0)+v*e
        if o.sg<0 and F(e).denominator!=1: raise ValueError('neg root')
        return M(self.sg*(o.sg if (e%2) else 1),d)
    def pow(self,e):
        e=F(e)
        if self.sg<0 and e.denominator!=1: raise ValueError('neg root')
        return M(self.sg if e.numerator%2 else 1,{k:v*e for k,v in self.d.items()})
ALG={}  # key -> list of M (terms, purely algebraic)
def num(x):
    x=F(x)
    if x==0: raise ValueError('zero')
    d={}
    for p,e in primes(x.numerator).items(): d[('p',p)]=F(e)
    for p,e in primes(x.denominator).items(): d[('p',p)]=d.get(('p',p),0)-F(e)
    return M(1 if x>0 else -1,d)
TR=('pi','exp','gam')
def split(m): 
    t={k:v for k,v in m.d.items() if k[0] in TR}; a={k:v for k,v in m.d.items() if k[0] not in TR}
    return t,M(m.sg,a)
def ratval(m):
    v=F(m.sg)
    for k,e in m.d.items():
        if k[0]!='p' or e.denominator!=1: return None
        v*=F(k[1])**int(e)
    return v
def key(m): return (m.sg,tuple(sorted(((str(k),str(v)) for k,v in m.d.items()))))
def addm(ms):
    ms=[m for m in ms if m is not None]
    if not ms: return None
    t0,_=split(ms[0]); al=[]
    for m in ms:
        t,a=split(m)
        if t!=t0: raise ValueError('inhomogeneous')
        # flatten a pure alg atom to exponent 1
        if len(a.d)>=1:
            ks=[k for k in a.d if k[0]=='alg' and a.d[k]==1]
            rest=M(a.sg,{k:v for k,v in a.d.items() if k not in ks})
            if len(ks)==1:
                for z in ALG[ks[0][1]]: al.append(rest.mul(z))
                continue
        al.append(a)
    # combine equal radical parts
    grp={}
    for a in al:
        c=F(a.sg); rad={}
        for k,e in a.d.items():
            if k[0]=='p':
                fl=math.floor(e); c*=F(k[1])**fl
                if e-fl: rad[k]=e-fl
            else: rad[k]=e
        kk=tuple(sorted(((str(k),str(v)) for k,v in rad.items())))
        if kk in grp: grp[kk][0]+=c
        else: grp[kk]=[c,rad]
    out=[num(c).mul(M(1,rad)) for c,rad in grp.values() if c!=0]
    if not out: return None
    if len(out)==1: r=out[0]
    else:
        k=str(sorted(map(str,map(key,out)))); ALG[k]=out; r=M(1,{('alg',k):F(1)})
    return r.mul(M(1,t0))
# ---------- parser for right-hand sides ----------
RT=re.compile(r'\s*(Gamma|gamma|GAMMA|sqrt|Sqrt|exp|Pi|\d+\.\d+|\d+|[-+*/^(),])')
class RP:
    def __init__(self,s):
        self.t=[];i=0;s=s.strip()
        while i<len(s):
            m=RT.match(s,i)
            if not m: raise ValueError('rtok '+s[i:i+15])
            self.t.append(m[1]); i=m.end()
        self.i=0
    def pk(self): return self.t[self.i] if self.i<len(self.t) else None
    def nx(self): r=self.pk(); self.i+=1; return r
    def expr(self):
        ms=[self.term()]
        while self.pk() in('+','-'):
            o=self.nx(); w=self.term()
            if o=='-' and w is not None: w=M(-1).mul(w)
            ms.append(w)
        return ms[0] if len(ms)==1 else addm(ms)
    def term(self):
        sg=1
        while self.pk() in('+','-'):
            if self.nx()=='-': sg=-sg
        v=self.fac()
        while True:
            p=self.pk()
            if p in('*','/'): self.nx(); v=v.mul(self.fac(),1 if p=='*' else -1)
            elif p is not None and (p=='(' or p[0].isalnum()): v=v.mul(self.fac())
            else: break
        return M(-1).mul(v) if sg<0 else v
    def fac(self):
        if self.pk()=='-': self.nx(); return M(-1).mul(self.fac())
        v=self.atom()
        while self.pk()=='^':
            self.nx(); e=self.ex(); v=v.pow(e)
        return v
    def ex(self):
        if self.pk()=='-': self.nx(); return -self.ex()
        v=ratval(self.atom())
        if v is None: raise ValueError('exp')
        return v
    def par(self):
        if self.nx()!='(': raise ValueError('(')
        v=self.expr()
        if self.nx()!=')': raise ValueError(')')
        return v
    def atom(self):
        t=self.nx()
        if t is None: raise ValueError('eof')
        if t=='(':
            self.i-=1; return self.par()
        if t[0].isdigit(): return num(F(t))
        if t=='Pi': return M(1,{('pi',):F(1)})
        if t in('sqrt','Sqrt'): return self.par().pow(F(1,2))
        if t in('Gamma','gamma','GAMMA'):
            v=ratval(self.par())
            if v is None: raise ValueError('gamma arg')
            r=M()
            while v>1: v-=1; r=r.mul(num(v))
            while v<=0:
                if v.denominator==1: raise ValueError('pole')
                r=r.mul(num(v),-1); v+=1
            return r if v==1 else r.mul(M(1,{('gam',v):F(1)}))
        if t=='exp':
            v=self.par()
            d=dict(v.d)
            if d.pop(('pi',),None)!=1: raise ValueError('exp arg')
            r=ratval(M(v.sg,d))
            if r is None: raise ValueError('exp arg')
            return M(1,{('exp',):r})
        raise ValueError(t)
def parse_rhs(s):
    p=RP(s); v=p.expr()
    if p.i!=len(p.t): raise ValueError('rtrail')
    if v is None: raise ValueError('zero')
    return v
# ---------- Gamma reduction ----------
def sinatom(a,N):
    f=F(a,N); 
    if f>F(1,2): f=1-f
    if f==F(1,2): return num(1)                     # sin=1
    if f==F(1,6): return num(F(1,2))
    if f==F(1,4): return M(1,{('p',2):F(-1,2)})
    if f==F(1,3): return M(1,{('p',3):F(1,2),('p',2):F(-1)})
    return M(1,{('sin',f.numerator,f.denominator):F(1),('p',2):F(-1)})   # atom = 2 sin(pi f)
def reduce_gamma(m):
    G={k[1]:v for k,v in m.d.items() if k[0]=='gam'}
    rest=M(m.sg,{k:v for k,v in m.d.items() if k[0]!='gam'})
    if not G or set(G)=={F(3,4)}: return m
    N=4
    for g in G: N=lcm(N,g.denominator)
    rel=[]
    for a in range(1,N//2+1):
        v=[F(0)]*N; v[a]+=1; v[N-a]+=1
        rel.append((v,M(1,{('pi',):F(1)}).mul(sinatom(a,N),-1)))
    for p in primes(N):
        for a in range(1,N//p):
            v=[F(0)]*N
            for j in range(p): v[a+j*N//p]+=1
            v[p*a]-=1
            x=F(a,N)
            r=M(1,{('p',2):F(p-1,2),('pi',):F(p-1,2)}).mul(M(1,{('p',p):F(1,2)-p*x}))
            rel.append((v,r))
    ncol=N; tgt=[F(0)]*N
    for g,e in G.items(): tgt[int(g*N)]+=e
    e34=[F(0)]*N; e34[3*N//4]=F(1); rel.append((e34,M(1,{('gam',F(3,4)):F(1)})))
    # solve sum c_i rel_i = tgt
    nr=len(rel); A=[[rel[i][0][j] for i in range(nr)]+[tgt[j]] for j in range(1,N)]
    piv=[];row=0
    for col in range(nr):
        pr=next((r for r in range(row,len(A)) if A[r][col]!=0),None)
        if pr is None: continue
        A[row],A[pr]=A[pr],A[row]; iv=1/A[row][col]; A[row]=[x*iv for x in A[row]]
        for r in range(len(A)):
            if r!=row and A[r][col]!=0:
                f=A[r][col]; A[r]=[x-f*y for x,y in zip(A[r],A[row])]
        piv.append(col); row+=1
    if any(A[r][nr]!=0 for r in range(row,len(A))): raise ValueError('gamma irreducible '+str(sorted(map(str,G))))
    out=rest
    for r,col in enumerate(piv):
        c=A[r][nr]
        if c: out=out.mul(rel[col][1].pow(c))
    return out
# ---------- left side ----------
def eta_at(r):  # eta(r i) as monomial, r rational >0
    r=F(r)
    if r<1: return num(r).pow(F(-1,2)).mul(eta_at(1/r))
    # eta(i)=pi^(1/4)/(sqrt2*Gamma(3/4))
    v=M(1,{('pi',):F(1,4),('p',2):F(-1,2),('gam',F(3,4)):F(-1)})
    if r==1: return v
    a=r.numerator
    v=v.mul(num(a).pow(F(-1,2))) if a>1 else v
    f,deg,h=minpoly(r)
    if deg==1:
        val=F(-int(f[0]),int(f[1])); return v.mul(num(val).pow(F(1,24)))
    return v.mul(M(1,{('phi',r):F(1,24)}))
def lhs(C,s,eta,kappa):
    """C*q^s*prod E(d)^r at q=exp(-kappa*pi) ; E(d)=q^(-d/24) eta(d*tau), tau=i*kappa/2"""
    v=num(C); ex=F(s)
    for d,e in eta.items():
        d=F(d);e=F(e); ex-=d*e/24
        v=v.mul(eta_at(d*F(kappa)/2).pow(e))
    return v.mul(M(1,{('exp',):-ex*F(kappa)}))
# ---------- numerics / heights ----------
def evm(m):
    v=arb(m.sg)
    for k,e in m.d.items():
        v*=eva(k,e)
    return v
def apow(x,e):
    if e.denominator==1: return x**int(e)
    if not x>0: raise ValueError('root of nonpositive')
    y=x.root(e.denominator); return y**e.numerator
def eva(k,e):
    t=k[0]
    if t=='pi': return apow(arb.pi(),e)
    if t=='exp': return (arb.pi()*arb(fq(e))).exp()
    if t=='gam': return apow(arb.gamma_fmpq(fq(k[1])),e)
    if t=='p': return apow(arb(k[1]),e)
    if t=='sin': return apow(2*arb.sin_pi_fmpq(fmpq(k[1],k[2])),e)
    if t=='phi': return apow(phi_num(k[1]),e)
    if t=='alg':
        s=arb(0)
        for z in ALG[k[1]]: s+=evm(z)
        return apow(s,e)
    raise ValueError
def hm(m):
    pos=neg=0.0; o=0.0
    for k,e in m.d.items():
        if k[0]=='p':
            if e>0: pos+=float(e)*math.log(k[1])
            else: neg+=float(-e)*math.log(k[1])
        else: o+=abs(float(e))*ha(k)
    return (max(pos,neg)+o)*(1+1e-9)
def ha(k):
    if k[0]=='sin': return math.log(2)
    if k[0]=='phi': return minpoly(k[1])[2]
    if k[0]=='alg':
        z=ALG[k[1]]; return sum(hm(x) for x in z)+math.log(len(z))
    raise ValueError(k)
def rads(m,acc,top=False):
    """collect radicals occurring (exponent denominators) in m; top-level exponents are cleared by the power Mx"""
    for k,e in m.d.items():
        if not top: acc[k]=lcm(acc.get(k,1),e.denominator)
        elif k[0]!='p': acc.setdefault(k,1)
        if k[0]=='alg':
            for z in ALG[k[1]]: rads(z,acc)
def totient(n): return sum(1 for i in range(1,n+1) if gcd(i,n)==1)
def degree(m):
    acc={}; rads(m,acc,True); D=1; S=1
    for k,q in acc.items():
        D*=q
        if k[0]=='phi': D*=minpoly(k[1])[1]
        if k[0]=="sin": S=lcm(S,4*k[2])
    if S>1: D*=max(1,totient(S)//2)
    return D
MAXBITS=160000
def decide(L,Rm):
    """L,Rm monomials (positive real numbers). returns (verdict, info)"""
    Q0=L.mul(Rm,-1)   # alpha = L/R
    ctx.prec=200
    u=evm(Q0)
    if not u.contains(1): return False,'certified enclosure of LHS/RHS (direct evaluation, no reduction) = %s'%u.str(12,radius=False)
    Q=reduce_gamma(Q0)
    tr={k:v for k,v in Q.d.items() if k[0] in TR}
    ctx.prec=200
    a0=evm(Q)
    if tr:
        if a0.contains(1): return 'UNKNOWN','transcendental exponents differ but numerically equal? '+str(tr)
        return False,'ratio LHS/RHS = %s (certified; transcendental factor %s)'%(a0.str(12,radius=False),{str(k):str(v) for k,v in tr.items()})
    if not a0.contains(1): return False,'ratio LHS/RHS = %s (certified)'%a0.str(12,radius=False)
    Mx=1
    for k,e in Q.d.items(): Mx=lcm(Mx,e.denominator)
    A=Q.pow(Mx)
    if not any(k[0]!='p' for k in A.d):
        ok=(not A.d) and A.sg>0
        return ok,'alpha^%d is the rational number %s'%(Mx,ratval(A))
    D=degree(A); h=hm(A)
    bits=int(D*(h+math.log(2))/math.log(2)*(1+1e-6))+2
    if bits>MAXBITS: return 'HEAVY','D=%d h=%.1f M=%d bits=%d'%(D,h,Mx,bits)
    p=bits+200+int(4*math.log2(2+Mx*(1+sum(abs(e) for e in Q.d.values()))))
    while True:
        ctx.prec=p
        y=evm(A)-1
        if not y.contains(0): return False,'certified different'
        bound=arb(2)**(-bits)
        if y.rad()<bound/2 and abs(y).upper()<bound: break
        p=p+p//4+64
        if p>4*MAXBITS: return 'HEAVY','prec'
    return True,'Liouville: M=%d, degree<=%d, height<=%.2f, |alpha^M-1|<2^-%d'%(Mx,D,h,bits)
if __name__=='__main__':
    t=time.time()
    for r in [F(2),F(4),F(8),F(3),F(3,2),F(5),F(5,2),F(6),F(9),F(10),F(20)]:
        f,d,h=minpoly(r); print(r,d,round(h,3),str(f)[:100],round(time.time()-t,2))
    R=parse_rhs('(1/8) * exp(3*Pi/8) * Pi^(3/2) * 2^(1/8) / Gamma(3/4)^6')
    L=lhs(1,0,{1:7,4:2,2:-3},1); print(decide(L,R))
    R=parse_rhs("(1 / (2^57*5^5)) * exp(Pi) * 5^(1/4) * Pi * Gamma(4/5)^34*2^(3/5) * (5-5^(1/2))^14 * (5+5^(1/2))^3 * (5^(1/2)-1)^17 * (5^(1/2)+1)^17 / Gamma(3/4)^4 / Gamma(7/10)^17 / Gamma(9/10)^17")
    L=lhs(1,0,{2:7,5:2,20:2,1:-2,4:-2,10:-3},1); t=time.time(); print(decide(L,R),time.time()-t)
    R=parse_rhs("(9/2048) * exp(5*Pi/6) * 3^(1/2) * Gamma(2/3)^5 * Gamma(11/12)^7 * Gamma(7/12)^12 * (2+3^(1/2)) / Pi / Gamma(3/4)^25")
    L=lhs(1,0,{1:4,2:-1,6:3},1); t=time.time(); print(decide(L,R),time.time()-t)
