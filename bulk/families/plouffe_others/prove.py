import json,re,sys
from alg import *
from ep import *
from math import log
_eta={}
def etaval(k,prec):
    if (k,prec) not in _eta:
        old=ctx.prec; ctx.prec=prec
        try:
            _eta[(k,prec)]=acb(0,arb(fmpq(k,2))).modular_eta().real
        finally: ctx.prec=old
    return _eta[(k,prec)]
def hA(k):   # bound for the absolute logarithmic height of A_k = eta(i k/2)/eta(i)
    if k==2: return 0.0
    if k%2==0: m=k//2; return (18*log(m)+0.2)/24
    return (6*log(2*k)+0.2+12*log(k))/24
def classno(f):
    if f==1: return 1
    x=Fr(f)
    for p in factor(f): x*=1-Fr({1:1,3:-1}.get(p%4,0),p)
    x/=2; assert x.denominator==1
    return int(x)
def split(F,s):
    """F at q=exp(-s*Pi): returns list of (coef, qe, {k:e}) with eta(k*i/2)"""
    return [(v,qe,{k*s:e for k,e in et}) for (qe,et),v in F.d.items()]
def prove(F,s,claim,shift):
    """decide whether  q^(-shift)*F(q) at q=exp(-s Pi) equals the claimed Val.  returns (status,info)"""
    T=split(F,s)
    qes=set(t[1] for t in T)
    if len(qes)!=1: return 'OPEN','mixed powers of q'
    qe=qes.pop(); ws=set(sum(t[2].values(),Fr(0)) for t in T)
    if len(ws)!=1: return 'OPEN','mixed weight'
    tw=ws.pop()   # 2*weight = total eta exponent
    ex=s*(Fr(shift)-qe)
    # numeric comparison first
    P=300; ctx.prec=P
    x=arb(0)
    for c,_,et in T:
        r=arb(fmpq(c.numerator,c.denominator))
        for k,e in et.items(): r=r*rpow(etaval(k,P),e)
        x+=r
    L=x*(arb.pi()*arb(fmpq(ex.numerator,ex.denominator))).exp()
    C=claim.num(P)
    if not L.overlaps(C): return 'FALSE',{'lhs':L.str(25,radius=False),'rhs':C.str(25,radius=False),'ratio':(C/L).str(25,radius=False),'logratio_over_pi':((abs(C/L)).log()/arb.pi()).str(20,radius=False)}
    if ex!=claim.ex: return 'OPEN','exponential parts differ but numbers agree'
    # Gamma reduction: claimed transcendental part / (Gamma(1/4)^tw * Pi^(-3 tw/4))
    g=dict(claim.gam); g[Fr(1,4)]=g.get(Fr(1,4),0)-tw
    al=gamma_reduce(g,claim.pi+Fr(3,4)*tw)
    if al is None: return 'OPEN','Gamma part not reducible'
    # eta(i)^tw = Gamma(1/4)^tw Pi^(-3tw/4) 2^(-tw):  claim = eta(i)^tw * Y,  Y = al*2^tw*claim.alg
    Y=al*Alg(1,{2:Fr(tw)})*claim.alg
    # X = sum c_j prod A_k^e
    ref=T[0][2]
    ks=set(k for t in T for k in t[2])
    N=2
    for k in ks: N=lcm(N,k)
    f=lcm(2,N//2); DF=classno(f)
    D=DF; hS=0.0
    if len(T)>1:
        hS=log(len(T))
        for c,_,et in T:
            r={k:et.get(k,0)-ref.get(k,0) for k in set(et)|set(ref)}; r={k:Fr(e) for k,e in r.items() if e!=0}
            hS+=log(max(abs(c.numerator),c.denominator))+sum(abs(float(e))*hA(k) for k,e in r.items())
            if not r: continue
            for m in range(1,2000):
                q={k:e*m for k,e in r.items()}
                if any(e.denominator!=1 for e in q.values()): continue
                if sum(k*e for k,e in q.items())%24: continue
                if sum((N//k)*e for k,e in q.items())%24: continue
                z=Fr(1)
                for k,e in q.items():
                    if e%2: z*=k
                n=z.numerator*z.denominator
                if math.isqrt(n)**2!=n: continue
                break
            else: return 'OPEN','no level'
            D*=m
    h1=sum(abs(float(e))*hA(k) for k,e in ref.items())
    if len(T)==1: hS=log(max(abs(T[0][0].numerator),T[0][0].denominator))
    # smallest m with (prod eta(k t)^e_k / eta(2t)^tw)^m in Q(X_0(N))   (Gordon-Hughes-Newman)
    base=dict(ref); base[2]=base.get(2,Fr(0))-tw; base={k:Fr(e) for k,e in base.items() if e!=0}
    M=None
    for m in range(1,2000):
        q={k:e*m for k,e in base.items()}
        if any(e.denominator!=1 for e in q.values()): continue
        if sum(k*e for k,e in q.items())%24 or sum((N//k)*e for k,e in q.items())%24: continue
        z=Fr(1)
        for k,e in q.items():
            if e%2: z*=k
        n=z.numerator*z.denominator
        if math.isqrt(n)**2!=n: continue
        M=m; break
    if M is None: return 'OPEN','no level for M'
    for e in list(Y.pr.values())+list(Y.nd.values()): M=lcm(M,e.denominator)
    G={}; Y.gens(G,top=True)
    DY=1; n0=1
    for k,v in G.items():
        if k=='sin': n0=lcm(n0,2*lcm(2,v))     # sin(pi r)=cos(pi(1/2-r))
        elif k[0]=='p' and v==2:
            p=k[1]; n0=lcm(n0,8 if p==2 else (p if p%4==1 else 4*p))   # sqrt(p) in Q(zeta_n0)
        else: DY*=v
    ph=n0
    for p in factor(n0): ph=ph//p*(p-1)
    if n0>2: DY*=ph//2
    D*=DY
    hU=M*(h1+hS+Y.height())
    need=D*(hU+log(2))/log(2)   # bits
    prec=int(need*1.02)+200
    P=1024
    while P<prec: P*=2
    info={'level':N,'conductor':f,'deg':D,'M':M,'height':round(hU,1),'bits':P}
    if P>2**22: return 'OPEN',dict(info,why='precision too large')
    ctx.prec=P
    ei=etaval(2,P); x=arb(0)
    for c,_,et in T:
        r=arb(fmpq(c.numerator,c.denominator))
        for k,e in et.items():
            if k!=2: r=r*rpow(etaval(k,P)/ei,e)
        x+=r
    y=Y.val(P)
    u=x/y
    eps=abs(u-1)
    bound=(arb(2)*M*eps).log()   # upper bound of log|U-1| (U=u^M), valid if M*eps<=1
    if not (y>0 or y<0) or not (x*y>0): return 'OPEN','sign'
    ub=(2*M*eps).upper()
    thr=(-arb(D)*(arb(hU*(1+1e-9)+0.7))).exp()
    if ub<thr: return 'PROVED',info
    return 'OPEN',dict(info,why='not separated',eps=eps.str(5))
def rhs(text):
    m=re.search(r'(?:exp\(n\s*\*\s*Pi\)|exp\(k\*Pi\)|exp\(-2\*Pi\)\^n\*a\(n\)\)|exp\(2\*Pi\*n\)|exp\(-Pi\)\^n\*a\(n\)|a\(n\)\)|\*a\(n\)|exp\(Pi\*n\)|exp\(Pi\*\(n-1\)\))\s*=\s*(.*?)\s*(?:=\s*-?A\d{6}|\.\s*-|\s-\s_Simon|, (?:verified|validated|also)|\.$)',text)
    return m.group(1).rstrip('.') if m else None
