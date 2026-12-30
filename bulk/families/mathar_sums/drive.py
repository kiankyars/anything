import signal, sys, json, re, time, traceback
from zb2 import *
class TO(Exception): pass
def onal(*a): raise TO()
signal.signal(signal.SIGALRM,onal)
def pconv(t):
    """linear in a(.): dict shift->QP, key None for the inhomogeneous part. a(n+s) -> key -s"""
    k=t[0]
    if k=='num': return {None:QP([q(t[1])])}
    if k=='var':
        if t[1]!='n': raise Fail('var')
        return {None:lin(1,0)}
    if k=='neg': return {a:-b for a,b in pconv(t[1]).items()}
    if k=='add':
        x=pconv(t[1]); y=pconv(t[2]); o=dict(x)
        for a,b in y.items(): o[a]=o.get(a,ZERO)+b
        return o
    if k=='mul':
        x=pconv(t[1]); y=pconv(t[2])
        if set(x)<={None}: x,y=y,x
        if not set(y)<={None}: raise Fail('nonlinear')
        c=y.get(None,ZERO); return {a:b*c for a,b in x.items()}
    if k=='div':
        x=pconv(t[1]); y=pconv(t[2])
        if not set(y)<={None} or y[None].degree()>0: raise Fail('div')
        return {a:b/y[None][0] for a,b in x.items()}
    if k=='pow':
        x=pconv(t[1]); y=pconv(t[2])
        if set(y)-{None} or y.get(None,ZERO).degree()>0: raise Fail('pow exponent')
        e=int(y[None][0])
        r={None:ONE}
        if not set(x)<={None}: raise Fail('pow')
        for _ in range(e): r={None:r[None]*x[None]}
        return r
    if k=='a':
        x=pconv(t[1])[None]
        if x.degree()!=1 or x[1]!=1: raise Fail('a arg')
        return {-int(x[0]):ONE}
    raise Fail('pconv '+k)
def parseP(txt):
    cands=[]
    for m in re.finditer(r'(recurrence:?|onjecture:?|[Ff]ormula:?|equation:?|:|onjectural:?|\)\.?|relation:?|satisf\w*)\s*',txt): cands.append(m.end())
    best=None
    for st in sorted(set(cands+[0])):
        s=txt[st:]
        if re.search(r'a\(n',txt[:st]): continue
        try:
            p=Parser(s); l=p.add()
            if not p.isop('='): continue
            p.i+=1; r=p.add(); end=p.pk()[2]
            L=pconv(l); R=pconv(r); o=dict(L)
            for a,b in R.items(): o[a]=o.get(a,ZERO)-b
            o={a:b for a,b in o.items() if b!=0}
            if len([a for a in o if a is not None])<2: continue
            rest=s[end:end+60]
            best=(o,s[:end].strip(),rest); break
        except (Fail,ValueError,KeyError,IndexError,TypeError) as e: continue
    if best is None: raise Fail('P unparsed')
    o,s,rest=best
    sh=min(a for a in o if a is not None)
    l=lin(1,-sh) if False else lin(1,sh)   # replace n -> n+sh so that the top index is a(n)
    P2={ (a-sh if a is not None else None):b(l) for a,b in o.items()}
    return P2,s,rest,sh
BAD=re.compile(r'onject|mpiric|\?|apparently|seems|appears',re.I)
def cand_formulas(e):
    out=[]
    for tag in 'NF':
        for i,x in enumerate(e.get(tag,[])):
            if BAD.search(x): continue
            for m in re.finditer(r'a\(n\)\s*=\s*',x):
                out.append((tag,i,x,x[m.end():]))
                # chains: a(n) = A = B
                y=x[m.end():]
                for m2 in re.finditer(r'\s=\s*',y): out.append((tag,i,x,y[m2.end():]))
            if tag=='N' and not re.search(r'a\(n\)\s*=',x): out.append((tag,i,x,x))
    return out
def terms(e): 
    s=''.join(e.get(t,[''])[0] for t in 'STU'); return [int(x) for x in s.split(',') if x.strip() not in('','-')]
def offs(e): return int(e['O'][0].split(',')[0])
def subst_ast(t,kv,val):
    if t[0]=='var' and t[1]==kv: return val
    return tuple(subst_ast(x,kv,val) if isinstance(x,tuple) else x for x in t)
def simp_plain_const(t):
    return t
def endok(p):
    k=p.pk()
    if k[0]=='end':
        r=p.s[k[2]:].strip()
        return r=='' or r[0] in '.;:_#~&"\'%@' or True
    return True
def getdef(e,tl=2.0):
    """yield (ast, tag, line, matched) for formulas that reproduce all published terms"""
    T=terms(e); o=offs(e); seen=set()
    for tag,i,x,s in cand_formulas(e):
        for mode in (0,1):
            try:
                p=Parser(s,mode); t=p.add()
            except (Fail,RecursionError): continue
            if t in seen: continue
            seen.add(t)
            if t[0] in('num','var'): continue
            signal.setitimer(signal.ITIMER_REAL,tl)
            try:
                bad=0; fails=[]; ok=0
                for j,v in enumerate(T[:60]):
                    try: w=ev(t,{'n':Fr(o+j)})
                    except Fail: w=None
                    if w!=v:
                        bad+=1; fails.append(o+j)
                        if bad>2 or j>len(T)*0.5+3: break
                    else: ok+=1
                signal.setitimer(signal.ITIMER_REAL,0)
                if bad<=2 and ok>=6 and ok+bad==min(60,len(T)): yield t,tag,x,ok,fails,len(T[:60])
            except TO: pass
            except Exception as ex: signal.setitimer(signal.ITIMER_REAL,0)
def splitsum(t,cx,acc,fac=None,sign=1):
    pass
def mergeL(L):
    """add up similar summands (same range, same factorial slopes and powers) into one polynomial times one term"""
    out=[]; groups={}
    for r,h in L:
        if r is None: out.append((r,h)); continue
        h=constfix(h)
        if h is None: continue
        h=normf(h); h=constfix(h); ml={}
        for (a,b,c),e in h.f.items(): ml.setdefault((a,b,1 if e>0 else -1),[]).extend([c]*abs(e))
        key=(r[0],r[1],tuple(sorted((k,len(v)) for k,v in ml.items())),tuple(sorted(h.w.items())))
        groups.setdefault(key,[]).append((r,h,{k:sorted(v) for k,v in ml.items()}))
    for key,G in groups.items():
        if len(G)==1: out.append((G[0][0],G[0][1])); continue
        base={k:[(min if k[2]>0 else max)(g[2][k][i] for g in G) for i in range(n)] for k,n in key[2]}
        rd=ONE; cons=()
        for r,h,ml in G:
            g=rd.gcd(h.rd); rd=rd*(h.rd//g); cons+=r[2]
        P=[]
        for r,h,ml in G:
            p=bscal(h.p,rd//h.rd)
            for k,v in base.items():
                for c0,c in zip(v,ml[k]):
                    for x in (range(c0+1,c+1) if k[2]>0 else range(c+1,c0+1)): p=bmul(p,bfac(k[0],k[1],x))
            P=badd(P,p)
        if not P: continue
        f={}
        for k,v in base.items():
            for c in v: f[(k[0],k[1],c)]=f.get((k[0],k[1],c),0)+k[2]
        out.append(((G[0][0][0],G[0][0][1],cons),HT(P,rd,{a:b for a,b in f.items() if b},G[0][1].w)))
    return out
def build(t,maxJ):
    """AST -> comps, plain; peels end terms of sums that violate the nonnegativity conditions"""
    cx=Ctx(); L=conv2(t,cx)
    comps=[]; plain=[]
    L=mergeL(L)
    for r,h in L:
        if r is None:
            c=plaincomp(h)
            if c: plain.append(c)
        else:
            c=sumcomp(r,h,maxJ,None)
            if c: comps.append(c)
    n0=-10**9
    reg=Reg()
    for (l,mn) in cx.cons:
        a,b,c=l
        if a==0:
            if c<mn: raise Fail('plain constraint')
        elif a<0: raise Fail('plain constraint slope')
        else: reg.ge(a,c,mn)
    if plain: plain=[(u,max(n,reg.n0)) for u,n in plain]
    elif comps: comps[0]['n0']=max(comps[0]['n0'],reg.n0)
    return comps,plain
def conv2(t,cx): 
    return conv(t,None,cx)
def peel(t,lo=0,hi=0):
    """rewrite Sum_{k=lo..hi} f as f(lo)+...+Sum_{k=lo+x..hi-y} f"""
    if t[0]=='sum':
        v,l,h,b=t[1:]
        one=('num',Fr(1)); r=None
        L=l; H=h; parts=[]
        for _ in range(lo): parts.append(subst_ast(b,v,L)); L=('add',L,one)
        for _ in range(hi): parts.append(subst_ast(b,v,H)); H=('add',H,('neg',one))
        r=('sum',v,L,H,b)
        for x in parts: r=('add',r,cfold(x))
        return r
    return tuple(peel(x,lo,hi) if isinstance(x,tuple) else x for x in t)
def cfold(t):
    if t[0] in('num','var'): return t
    t=tuple(cfold(x) if isinstance(x,tuple) else x for x in t)
    if t[0] in('bin',):
        try:
            u=aslin(t[1],None); v=aslin(t[2],None)
            if u[0]==0 and v[0]==0: return ('num',binom(u[2],v[2]))
            if v[0]==0 and v[2].denominator==1 and 0<=v[2]<=6:
                r=('num',Fr(1))
                for i in range(int(v[2])): r=('div',('mul',r,('add',t[1],('num',Fr(-i)))),('num',Fr(i+1)))
                return r
        except Fail: pass
    if t[0]=='pow':
        try:
            u=aslin(t[1],None); v=aslin(t[2],None)
            if u[0]==0 and v[0]==0 and v[2].denominator==1: return ('num',u[2]**int(v[2]))
        except Fail: pass
    if t[0] in('fact',):
        try:
            u=aslin(t[1],None)
            if u[0]==0 and u[2]>=0: return ('num',Fr(math.factorial(int(u[2]))))
        except Fail: pass
    return t
def prove(t,Pc,e,maxJ=4,tl=5.0):
    errs=[]
    Pl={i:p for i,p in Pc.items() if i is not None}
    signal.setitimer(signal.ITIMER_REAL,tl)
    try:
        for (lo,hi) in ((0,0),(1,0),(0,1),(1,1),(2,0),(0,2)):
            tt=peel(t,lo,hi) if (lo or hi) else t
            try:
                comps,plain=build(tt,maxJ); break
            except Fail as x:
                errs.append(str(x))
                if 'constraint' not in str(x) and 'pole' not in str(x): raise
        else: raise Fail('build: '+errs[0])
        inh=Pc.get(None)
        R,m,nb=decide(Pl,comps,plain) if inh is None else decide_inh(Pl,comps,plain,inh)
        return R,m,nb,comps,plain,(lo,hi)
    finally: signal.setitimer(signal.ITIMER_REAL,0)
def decide_inh(Pl,comps,plain,inh):
    # P a + inh(n) = 0 : treat inh as an extra plain term attached to shift 0 (coefficient 1)
    raise Fail('inhomogeneous recurrence')
def check(t,Pc,o,nb,R,mlead,tl=6.0,pub=None,bad=()):
    """direct exact check of P a(n)=0 for o+N <= n <= nb+R+3 ; returns (first good n, last checked, failures)"""
    N=max(i for i in Pc if i is not None); val={}
    def a(n):
        if n not in val:
            if n in bad or n<o: 
                if pub and 0<=n-o<len(pub): val[n]=Fr(pub[n-o])
                else: val[n]=None
            else: val[n]=ev(t,{'n':Fr(n)})
        return val[n]
    top=max(nb,o+N)+R+3; fails=[]
    signal.setitimer(signal.ITIMER_REAL,tl)
    try:
        for n in range(o+N,top+1):
            s=Fr(0)
            for i,p in Pc.items():
                c=p(fmpq(n)); c=Fr(int(c.numer()),int(c.denom()))
                s+=c*(a(n-i) if i is not None else 1)
            if s!=0: fails.append(n)
    finally: signal.setitimer(signal.ITIMER_REAL,0)
    return o+N,top,fails
