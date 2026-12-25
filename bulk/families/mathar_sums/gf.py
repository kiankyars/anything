# exact check of P a = 0 through a generating function in a differential ring Q(x)[powers, exponentials, logarithms, Bessel functions]
from drive2 import *
X=lin(1,0)
def dRF(r): return RF(r.a.derivative()*r.b-r.a*r.b.derivative(),r.b*r.b)
PK={}
def pk(p):
    k=tuple(str(c) for c in p.coeffs()); PK[k]=p; return k
GK={}
def gk(el):
    k=tuple(sorted((repr(m),str(c.a.coeffs()),str(c.b.coeffs())) for m,c in el.items())); GK[k]=el; return k
UNIT=((),(),(),())
def norm_mono(pw,ex,lg,bs,c):
    P=[]
    for k,e in pw.items():
        i=math.floor(e); e-=i
        if i: c=c*rfpow(RF(PK[k]),i)
        if e: P.append((k,e))
    return (tuple(sorted(P)),ex,tuple(sorted((k,e) for k,e in lg.items() if e)),tuple(sorted((k,e) for k,e in bs.items() if e))),c
def eadd(a,b,s=1):
    o=dict(a)
    for k,v in b.items():
        x=o.get(k,R0)+(v if s==1 else RF(-v.a,v.b,False))
        if x.iz(): o.pop(k,None)
        else: o[k]=x
    return o
def emul(a,b):
    o={}
    for k,x in a.items():
        for l,y in b.items():
            pw=dict(k[0])
            for f,e in l[0]: pw[f]=pw.get(f,0)+e
            ex=k[1] if not l[1] else l[1] if not k[1] else gk(eadd(GK[k[1]],GK[l[1]]))
            lg=dict(k[2]); 
            for f,e in l[2]: lg[f]=lg.get(f,0)+e
            bs=dict(k[3])
            for f,e in l[3]: bs[f]=bs.get(f,0)+e
            m,c=norm_mono(pw,ex,lg,bs,x*y); o=eadd(o,{m:c})
    return o
def econst(c): return {UNIT:RF(QP([q(Fr(c))]))} if c else {}
def erat(r): return {} if r.iz() else {UNIT:r}
def ediff(a):
    o={}
    for k,c in a.items():
        o=eadd(o,{k:dRF(c)} if not dRF(c).iz() else {})
        s=R0
        for f,e in k[0]: s=s+RF(PK[f].derivative(),PK[f])*RF(QP([q(e)]))
        if not s.iz(): o=eadd(o,{k:c*s})
        if k[1]: o=eadd(o,emul(ediff(GK[k[1]]),{k:c}))
        for f,e in k[2]:
            lg=dict(k[2]); lg[f]=e-1
            m,cc=norm_mono(dict(k[0]),k[1],lg,dict(k[3]),c*RF(PK[f].derivative()*e,PK[f])); o=eadd(o,{m:cc})
        for (d,t),e in k[3]:
            bs=dict(k[3]); bs[(d,t)]=e-1
            if t=='I':
                bs[(d,'J')]=bs.get((d,'J'),0)+1
                m,cc=norm_mono(dict(k[0]),k[1],dict(k[2]),bs,c*RF(QP([e]))); o=eadd(o,{m:cc})
            else:
                bs[(d,'I')]=bs.get((d,'I'),0)+1
                m,cc=norm_mono(dict(k[0]),k[1],dict(k[2]),bs,c*RF(QP([q(e*Fr(d))]))); o=eadd(o,{m:cc}); o=eadd(o,{k:c*RF(QP([-e]),X)})
    return o
def einv(a):
    if not a: raise Fail('1/0')
    if len(a)==1:
        (k,c),=a.items()
        if k[2] or k[3]: raise Fail('inv log/bessel')
        ex=()
        if k[1]: ex=gk({m:RF(-v.a,v.b,False) for m,v in GK[k[1]].items()})
        m,cc=norm_mono({f:-e for f,e in k[0]},ex,{},{},R1/c); return {m:cc}
    ks=[k for k in a if k!=UNIT]
    if len(ks)==1 and not ks[0][1] and not ks[0][2] and not ks[0][3] and all(e==Fr(1,2) for f,e in ks[0][0]):
        k=ks[0]; conj={UNIT:a[UNIT],k:RF(-a[k].a,a[k].b,False)}
        d=emul(a,conj)
        if set(d)!={UNIT}: raise Fail('inv')
        return emul(conj,{UNIT:R1/d[UNIT]})
    raise Fail('inv sum')
def factor_norm(p):
    """p in Q[x], returns const, {pk: e} with irreducible factors normalised to constant term 1 (or x)"""
    c=Fr(1); o={}
    z=p*p.denom(); c/=int(p.denom()); z=ZP([int(t) for t in z.coeffs()])
    u,fs=z.factor(); c*=int(u)
    for f,e in fs:
        f0=int(f[0])
        if f0==0: c*=int(f[1])**e; o[pk(X)]=e
        else: c*=Fr(f0)**e; o[pk(QP([fmpq(int(t),f0) for t in f.coeffs()]))]=e
    return c,o
def rroot(c,a):
    """c^a for rational c>0, a rational"""
    if c<=0: raise Fail('neg root')
    r=Fr(1)
    for p,e in primes(c).items():
        x=e*a
        if x.denominator!=1: raise Fail('irrational')
        r*=Fr(p)**int(x)
    return r
def epow(a,e):
    if e.denominator==1:
        if e<0: a=einv(a); e=-e
        r=econst(1)
        for _ in range(int(e)): r=emul(r,a)
        return r
    if len(a)!=1: raise Fail('root of sum')
    (k,c),=a.items()
    if k[2] or k[3]: raise Fail('root')
    pw={f:x*e for f,x in k[0]}
    cn,fn=factor_norm(c.a); cd,fd=factor_norm(c.b)
    for f,x in fn.items(): pw[f]=pw.get(f,0)+x*e
    for f,x in fd.items(): pw[f]=pw.get(f,0)-x*e
    ex=()
    if k[1]: ex=gk({m:v*RF(QP([q(e)])) for m,v in GK[k[1]].items()})
    m,cc=norm_mono(pw,ex,{},{},RF(QP([q(rroot(cn/cd,e))]))); return {m:cc}
def eexp(g): 
    return {((),gk(g),(),()):R1} if g else econst(1)
def elog(a):
    if len(a)!=1: raise Fail('log sum')
    (k,c),=a.items()
    if k[1] or k[2] or k[3]: raise Fail('log')
    cn,fn=factor_norm(c.a); cd,fd=factor_norm(c.b)
    if cn/cd!=1: raise Fail('log const')
    pw=dict(k[0]); o={}
    for f,x in fn.items(): pw[f]=pw.get(f,0)+x
    for f,x in fd.items(): pw[f]=pw.get(f,0)-x
    for f,x in pw.items():
        if x: o=eadd(o,{((),(),((f,1),),()):RF(QP([q(Fr(x))]))})
    return o
def ebes(k,z):
    # z = c*x with c^2 rational
    z2=emul(z,z)
    if set(z2)!={UNIT}: raise Fail('bessel arg')
    r=z2[UNIT]; t=r/RF(X*X)
    if t.b!=1 or t.a.degree()>0: raise Fail('bessel arg')
    d=Fr(int(t.a[0].numer()),int(t.a[0].denom()))
    I0={((),(),(),(((str(d),'I'),1),)):R1}; J={((),(),(),(((str(d),'J'),1),)):R1}
    I1=emul(J,einv(emul(z,erat(RF(ONE,X)))))
    a,b=I0,I1
    if k==0: return a
    for j in range(1,k): a,b=b,eadd(a,emul(b,emul(econst(2*j),einv(z))),-1)
    return b
FN={'exp':'exp','Exp':'exp','log':'log','ln':'log','sqrt':'sqrt','cosh':'cosh','sinh':'sinh'}
class GP(Parser):
    cc=True
    def starts(s):
        k=s.pk()
        if k[0]=='num': return True
        if k[0]=='id': return k[1] in FN or k[1] in 'xztyE' or 'esselI' in k[1] or 'essel_I' in k[1] or re.fullmatch(r'I_\d+|[cC]',k[1]) is not None
        return k[0]=='op' and k[1]=='('
    def atom(s):
        k=s.nx()
        if k[0]=='num': return ('num',Fr(k[1]))
        if k[0]=='op' and k[1] in('(','['):
            x=s.add(); s.exp(')' if k[1]=='(' else ']'); return x
        if k[0]=='id':
            f=k[1]
            if f in FN:
                if s.isop('^'):   # exp^..., log^2(..)
                    raise Fail('fn power')
                s.exp('('); x=s.add(); s.exp(')'); return (FN[f],x)
            m=re.fullmatch(r'(?:BesselI|Bessel_I|I)_?(\d+)',f)
            if m: s.exp('('); x=s.add(); s.exp(')'); return ('bes',int(m.group(1)),x)
            if f in('BesselI','Bessel_I'):
                s.exp('('); n=s.add(); s.exp(','); x=s.add(); s.exp(')')
                if n[0]!='num': raise Fail('bessel order')
                return ('bes',int(n[1]),x)
            if f in('c','C') and s.isop('('):
                s.exp('('); x=s.add(); s.exp(')'); return ('catgf',x)
            if f=='E': return ('Econst',)
            if f in('x','z','t'): return ('var',f)
        raise Fail('gatom %r'%(k,))
def ge(t):
    k=t[0]
    if k=='num': return econst(t[1])
    if k=='var': return erat(RF(X))
    if k=='neg': return emul(econst(-1),ge(t[1]))
    if k=='add': return eadd(ge(t[1]),ge(t[2]))
    if k=='mul': return emul(ge(t[1]),ge(t[2]))
    if k=='div': return emul(ge(t[1]),einv(ge(t[2])))
    if k=='pow':
        if t[1]==('Econst',): return eexp(ge(t[2]))
        e=ge(t[2])
        if e=={}: return econst(1)
        if set(e)!={UNIT} or e[UNIT].b!=1 or e[UNIT].a.degree()>0: raise Fail('pow')
        v=e[UNIT].a[0]; return epow(ge(t[1]),Fr(int(v.numer()),int(v.denom())))
    if k=='exp': return eexp(ge(t[1]))
    if k=='log': return elog(ge(t[1]))
    if k=='sqrt': return epow(ge(t[1]),Fr(1,2))
    if k in('cosh','sinh'):
        g=ge(t[1]); a=eexp(g); b=eexp(emul(econst(-1),g)); return emul(econst(Fr(1,2)),eadd(a,b,1 if k=='cosh' else -1))
    if k=='bes': return ebes(t[1],ge(t[2]))
    if k=='catgf':
        u=ge(t[1]); s=epow(eadd(econst(1),emul(econst(-4),u)),Fr(1,2)); return emul(eadd(econst(1),s,-1),einv(emul(econst(2),u)))
    raise Fail('ge '+k)
# ---- Laurent series with Fraction coefficients, for comparison with the published terms
class LS:
    def __init__(s,v,c): 
        i=0
        while i<len(c) and c[i]==0: i+=1
        s.v=v+i; s.c=c[i:]
M_=46
def ladd(a,b,sg=1):
    if not a.c: return LS(b.v,[sg*x for x in b.c]) if b.c else a
    if not b.c: return a
    v=min(a.v,b.v); n=min(a.v+len(a.c),b.v+len(b.c))-v
    return LS(v,[(a.c[i+v-a.v] if 0<=i+v-a.v<len(a.c) else 0)+sg*(b.c[i+v-b.v] if 0<=i+v-b.v<len(b.c) else 0) for i in range(n)])
def lmul(a,b):
    if not a.c or not b.c: return LS(0,[])
    n=min(len(a.c),len(b.c)); o=[Fr(0)]*n
    for i in range(n):
        if a.c[i]:
            for j in range(n-i): o[i+j]+=a.c[i]*b.c[j]
    return LS(a.v+b.v,o)
def lc(x): return LS(0,[Fr(x)]+[Fr(0)]*(M_-1)) if x else LS(0,[])
def linv(a):
    if not a.c: raise Fail('ser 1/0')
    n=len(a.c); o=[1/Fr(a.c[0])]
    for i in range(1,n): o.append(-sum(a.c[j]*o[i-j] for j in range(1,i+1))/a.c[0])
    return LS(-a.v,o)
def lexp(a):
    if a.c and a.v<0: raise Fail('exp pole')
    if not a.c: return lc(1)
    c=[Fr(0)]*a.v+a.c
    if c[0]!=0: raise Fail('exp const')
    n=min(len(c),M_); o=[Fr(1)]
    for i in range(1,n): o.append(Fr(sum(j*c[j]*o[i-j] for j in range(1,i+1)))/i)
    return LS(0,o)
def llog(a):
    if a.v!=0 or a.c[0]!=1: raise Fail('log const')
    n=len(a.c); o=[Fr(0)]
    for i in range(1,n): o.append(a.c[i]-Fr(sum(j*o[j]*a.c[i-j] for j in range(1,i)))/i)
    return LS(0,o) if any(o) else LS(0,[])
def lpow(a,e):
    if e.denominator==1:
        r=lc(1); b=a if e>0 else linv(a)
        for _ in range(abs(int(e))): r=lmul(r,b)
        return r
    v=a.v*e
    if v.denominator!=1: raise Fail('ser branch')
    c0=rroot(a.c[0],e); u=LS(0,[x/a.c[0] for x in a.c]); r=lexp(lmul(lc(e),llog(u))); return LS(int(v)+r.v,[c0*x for x in r.c])
def gs(t):
    k=t[0]
    if k=='num': return lc(t[1])
    if k=='var': return LS(1,[Fr(1)]+[Fr(0)]*(M_-1))
    if k=='neg': return lmul(lc(-1),gs(t[1]))
    if k=='add': return ladd(gs(t[1]),gs(t[2]))
    if k=='mul': return lmul(gs(t[1]),gs(t[2]))
    if k=='div': return lmul(gs(t[1]),linv(gs(t[2])))
    if k=='pow':
        if t[1]==('Econst',): return lexp(gs(t[2]))
        l=aslin(t[2],None); 
        if l[0]!=0: raise Fail('pow')
        return lpow(gs(t[1]),l[2]) if l[2]!=0 else lc(1)
    if k=='exp': return lexp(gs(t[1]))
    if k=='log': return llog(gs(t[1]))
    if k=='sqrt': return lpow(gs(t[1]),Fr(1,2))
    if k in('cosh','sinh'):
        a=lexp(gs(t[1])); b=lexp(lmul(lc(-1),gs(t[1]))); return lmul(lc(Fr(1,2)),ladd(a,b,1 if k=='cosh' else -1))
    if k=='catgf':
        u=gs(t[1]); s=lpow(ladd(lc(1),lmul(lc(-4),u)),Fr(1,2)); return lmul(ladd(lc(1),s,-1),linv(lmul(lc(2),u)))
    if k=='bes':
        z=gs(t[2]); h=lmul(z,lc(Fr(1,2))); h2=lmul(h,h); n=t[1]; r=LS(0,[]); p=lpow(h,Fr(n)) if n else lc(1); p=lmul(p,lc(Fr(1,math.factorial(n))))
        j=0
        while p.v<M_: r=ladd(r,p); j+=1; p=lmul(lmul(p,h2),lc(Fr(1,j*(j+n))))
        return r
    raise Fail('gs '+k)
def theta(a): return emul(erat(RF(X)),ediff(a))
def applyP(Pc,y,egf,N):
    tot={}; 
    for i,p in Pc.items():
        if i is None: continue
        if egf:
            for j in range(i,N): p=p*lin(1,-j)
        z=emul(erat(RF(QP([0]*i+[1]))),y); r={}
        for c in reversed(p.coeffs()): r=eadd(theta(r),emul({UNIT:RF(QP([c]))},z)) if c!=0 else theta(r)
        tot=eadd(tot,r)
    return tot
def gcands(e,egf=True):
    out=[]
    for tag in 'NF':
        for x in e.get(tag,[]):
            if BAD.search(x): continue
            pat=r'(?:e\.\s?g\.\s?f\.?|exponential generating function|egf)(?:\s+is|\s*A\(x\)|\s*for[^:]*)?\s*[:=]?\s*' if egf else r'(?<![eE]\.\s)(?<![eE]\.)(?:[Gg]\.\s?f\.?|O\.g\.f\.?|Expansion of|generating function)(?:\s+is|\s*A\(x\))?\s*[:=]?\s*'
            for m in re.finditer(pat,x,re.I if egf else 0):
                y=x[m.end():]; out.append((tag,x,y))
                for m2 in re.finditer(r'\s?=\s*',y[:200]): out.append((tag,x,y[m2.end():]))
    return out
def workg(A,idx,txt,e,tl,egf=True):
    if re.search(r'proof|proved|proven|conjecture is true|conjecture was correct',txt,re.I): return dict(id=A,idx=idx,st='SKIP')
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: return dict(id=A,idx=idx,st='NOP',why=str(x))
    T=terms(e); o=offs(e); why=[]; seen=set(); base=dict(id=A,idx=idx,claim=claim,sh=sh,rest=rest); N=max(i for i in Pc if i is not None)
    if o<0: return dict(base,st='NODEF',why=['neg offset'])
    for tag,line,y in gcands(e,egf):
        try: t=GP(y).add()
        except (Fail,RecursionError): continue
        if t in seen or t[0] in('num','var'): continue
        seen.add(t)
        signal.setitimer(signal.ITIMER_REAL,tl)
        try:
            s=gs(t)
            if not s.c or s.v<0: raise Fail('series valuation')
            cf=lambda n: (s.c[n-s.v] if 0<=n-s.v<len(s.c) else Fr(0) if n<s.v else None)
            ok=0; bad=[]; nt=0
            for j,v in enumerate(T):
                n=o+j; c=cf(n)
                if c is None: break
                nt+=1
                if (c*math.factorial(n) if egf else c)==v: ok+=1
                else: bad.append(n)
            low=[n for n in range(0,o) if cf(n)!=0]
            if ok<6 or len(bad)>2: continue
            y0=ge(t); inh=Pc.get(None)
            D=applyP(Pc,y0,egf,N)
            if inh is not None and egf: raise Fail('inh egf')
            if inh is not None:
                r={}
                g={UNIT:RF(ONE,QP([1,-1]))}
                for c in reversed(inh.coeffs()): r=eadd(theta(r),emul({UNIT:RF(QP([c]))},g)) if c!=0 else theta(r)
                D=eadd(D,r)
            if D and (set(D)!={UNIT} or D[UNIT].b!=1):
                # exact non-zero? report as open
                raise Fail('operator does not annihilate: %d classes'%len(D))
            nb=max(N,(D[UNIT].a.degree()+1) if D else 0, max(low+bad,default=-1)+N+1, o+N)
            def a(n):
                if n-o<len(T): return Fr(T[n-o])
                return cf(n)*(math.factorial(n) if egf else 1)
            top=max(nb-1,o+N)+3
            if top>=M_-2: top=nb-1
            if top>=M_-1: raise Fail('nb %d'%nb)
            st,f=directP(Pc,a,o,top)
            rr=dict(base,line=line,tag=tag,R=0,nb=nb,start=st,top=top,fails=f,J=[],inh=[],plain=0,matched=ok,nt=nt,deffail=bad,gf='egf' if egf else 'ogf')
            if f and max(f)>=nb: return dict(rr,st='FALSE?',why='fails %s'%f[:5])
            return dict(rr,st='PROVED')
        except TO: why.append('TO: '+line[:50])
        except Fail as x: why.append('%s: %s'%(x,line[:50]))
        except Exception as x: why.append('EXC %r %s: %s'%(x,traceback.format_exc()[-250:],line[:50]))
        finally: signal.setitimer(signal.ITIMER_REAL,0)
    return dict(base,st='OPEN' if why else 'NODEF',why=why)
