from drive import *
def flat(t):
    """simplify: floor/ceil of integral linear forms, (-1)^even, constants, zero products"""
    if t[0] in('num','var'): return t
    t=tuple(flat(x) if isinstance(x,tuple) else x for x in t)
    k=t[0]
    if k in('floor','ceil'):
        for kv in ('k','j','i','m','r','s','l','p','q','h'):
            try: l=aslin(t[1],kv)
            except Fail: continue
            if l[0].denominator==1 and l[1].denominator==1:
                c=Fr(math.floor(l[2]) if k=='floor' else math.ceil(l[2]))
                return ('add',('add',('mul',('num',l[0]),('var','n')),('mul',('num',l[1]),('var',kv))),('num',c)) if l[1] else ('add',('mul',('num',l[0]),('var','n')),('num',c))
            if k=='ceil' and l[1]==0:   # ceil(x)=floor(x+(d-1)/d)
                d=math.lcm(l[0].denominator,l[2].denominator); return ('floor',('add',t[1],('num',Fr(d-1,d))))
            break
        return t
    if k=='pow' and t[1]==('num',Fr(-1)) or k=='pow' and t[1]==('neg',('num',Fr(1))):
        for kv in ('k','j','i','m','r','s','l','p','q','h'):
            try: l=aslin(t[2],kv)
            except Fail: continue
            if all(x.denominator==1 for x in l) and l[0]%2==0 and l[1]%2==0: return ('num',Fr((-1)**(int(l[2])%2)))
            break
    if k=='pow' and t[1]==('num',Fr(0)):
        return t
    if k=='add':
        if t[1]==('num',Fr(0)): return t[2]
        if t[2]==('num',Fr(0)): return t[1]
        if t[1][0]=='num' and t[2][0]=='num': return ('num',t[1][1]+t[2][1])
    if k=='neg' and t[1][0]=='num': return ('num',-t[1][1])
    if k=='mul':
        if ('num',Fr(0)) in t[1:]: return ('num',Fr(0))
        if t[1][0]=='num' and t[2][0]=='num': return ('num',t[1][1]*t[2][1])
    if k=='div':
        if t[1]==('num',Fr(0)): return t[1]
        if t[1][0]=='num' and t[2][0]=='num' and t[2][1]!=0: return ('num',t[1][1]/t[2][1])
    if k=='sum' and t[4]==('num',Fr(0)): return t[4]
    return cfold(t)
def split(t,dn,r,dk):
    if dn>1: t=subst_ast(t,'n',('add',('mul',('num',Fr(dn)),('var','n')),('num',Fr(r))))
    def ks(t):
        if t[0]=='sum':
            v,lo,hi,b=t[1],t[2],t[3],ks(t[4]); out=None
            for s in range(dk):
                S=('num',Fr(s)); D=('num',Fr(dk))
                x=('sum',v,('ceil',('div',('add',lo,('neg',S)),D)),('floor',('div',('add',hi,('neg',S)),D)),subst_ast(b,v,('add',('mul',D,('var',v)),S)))
                out=x if out is None else ('add',out,x)
            return out
        return tuple(ks(x) if isinstance(x,tuple) else x for x in t)
    if dk>1: t=ks(t)
    return flat(flat(t))
def buildp(t,maxJ):
    errs=[]
    for (lo,hi) in ((0,0),(1,0),(0,1),(1,1),(2,0),(0,2)):
        try: return build(cfold(peel(t,lo,hi)) if (lo or hi) else t,maxJ)
        except Fail as x:
            errs.append(str(x))
            if 'constraint' not in str(x) and 'pole' not in str(x): raise
    raise Fail('build: '+errs[0])
def prove2(t,Pc,maxJ,tl,cfgs=((1,1),(2,1),(2,2),(1,2),(3,1),(4,1),(4,2),(3,3)),cls=None):
    """returns dict(cfg, res=[(r,R,nb)...], top)"""
    Pl={i:p for i,p in Pc.items() if i is not None}; inh=Pc.get(None); errs=[]
    for dn,dk in cfgs:
        signal.setitimer(signal.ITIMER_REAL,tl)
        try:
            cl=[buildp(split(t,dn,r,dk) if cls is None else cls[r],maxJ) for r in range(dn)]
            res=[]; top=0; Js=[c['J'] for cs,_ in cl for c in cs]
            for r in range(dn):
                l=lin(dn,r); comps=[]; plain=[]
                PS={s:{} for s in range(dn)}
                for i,p in Pl.items():
                    s=(r-i)%dn; PS[s][(i-r+s)//dn]=p(l)
                for s in range(dn):
                    if not PS[s]: continue
                    for c in cl[s][0]: c2=dict(c); c2['P']=PS[s]; comps.append(c2)
                    for u,n in cl[s][1]: plain.append((u,n,PS[s]))
                if inh is not None and inh(l)!=0: plain.append((U(RF(inh(l)),{},{},0),0,{0:ONE}))
                R,m,nb=decide({0:ONE},comps,plain)
                if R>0: nb=max(nb,maxroot(m[R])+1)
                res.append((r,R,nb)); top=max(top,dn*(nb+R)+r)
            return dict(cfg=(dn,dk),res=res,top=top,J=Js,np=sum(len(p) for _,p in cl))
        except Fail as x: errs.append('%s:%s'%((dn,dk),x))
        except TO: errs.append('%s:TO'%((dn,dk),))
        finally: signal.setitimer(signal.ITIMER_REAL,0)
    raise Fail(' / '.join(errs)[:300])
# ---- definitions: closed formulas a(n+s)=..., and recurrences
def cands2(e):
    out=[]
    for tag in 'NF':
        for x in e.get(tag,[]):
            if BAD.search(x): continue
            ms=list(re.finditer(r'(?<![A-Za-z0-9_*/+\-(])a\(n\s*([+-]\s*\d+)?\)\s*=\s*',x))
            for m in ms:
                s=int(m.group(1).replace(' ','')) if m.group(1) else 0
                y=x[m.end():]; out.append((tag,x,s,y))
                for m2 in re.finditer(r'\s?=\s*',y):
                    if m2.start()<250 and not re.search(r'[_{a-z]\s*$',y[:m2.start()][-3:]) : out.append((tag,x,s,y[m2.end():]))
            if tag=='N' and not ms: out.append((tag,x,0,x))
            elif not ms:
                m=re.match(r'^\s*(Sum_|sum|Sum|\(?-?\d|binomial|C\()',x)
                if m: out.append((tag,x,0,x))
    return out
def hasa(t): return t[0]=='a' or any(hasa(x) for x in t if isinstance(x,tuple))
def rl(t,cx):
    """list of (shift or None, HT)"""
    if not hasa(t): return [(None,h) for r,h in conv(t,None,cx) if r is None or (_ for _ in ()).throw(Fail('sum in rec'))]
    k=t[0]
    if k=='a':
        l=ilin(aslin(t[1],None))
        if l[0]!=1: raise Fail('a arg')
        return [(-l[2],HT())]
    if k=='neg': return [(s,HT(bscal(h.p,-1),h.rd,h.f,h.w)) for s,h in rl(t[1],cx)]
    if k=='add': return rl(t[1],cx)+rl(t[2],cx)
    if k=='mul':
        A=rl(t[1],cx); B=rl(t[2],cx); o=[]
        for s,x in A:
            for u,y in B:
                if s is not None and u is not None: raise Fail('quadratic')
                o.append((s if s is not None else u,hmul(x,y)))
        return o
    if k=='div': 
        y=inv(t[2],None,cx); return [(s,hmul(h,y)) for s,h in rl(t[1],cx)]
    raise Fail('rl '+k)
def recdef(t,sh):
    """a(n+sh)=t  -> comp"""
    cx=Ctx(); L={0:RF(ONE)}; inh={}; n0=0
    for s,h in rl(t,cx):
        if s is None:
            c=plaincomp(h)
            if c: 
                u,m=c; addU(inh,u.sh(sh),RF(QP([1]))); n0=max(n0,m+sh)
        else:
            if s+sh<=0: raise Fail('rec shift')
            h=normf(h)
            if h.f or h.w: raise Fail('rec coeff')
            if len(h.p)==0: continue
            l=lin(1,-sh); L[s+sh]=L.get(s+sh,R0)-RF(h.p[0](l),h.rd(l))
    if any(a<0 or (a==0 and c<mn) for (a,b,c),mn in cx.cons): raise Fail('cons')
    for (a,b,c),mn in cx.cons:
        if a>0: n0=max(n0,-((c-mn)//a)+sh)
    J=max(L); den=ONE
    if J==0: raise Fail('no rec')
    for y in L.values(): g=den.gcd(y.b); den=den*(y.b//g)
    ci=[(L.get(i,R0)*RF(den)).a for i in range(J+1)]
    ih={}
    for u in inh.values(): addU(ih,u,RF(den))
    for u in ih.values(): n0=max(n0,maxroot(u.R.b)+1)
    return dict(L=ci,inh=ih,n0=max(n0,maxroot(den)+1),J=J)
def uval(u,n):
    x=u.R.a(fmpq(n))/u.R.b(fmpq(n)); r=Fr(int(x.numer()),int(x.denom()))
    for A,e in u.f.items(): r*=Fr(math.factorial(A*n))**e
    for p,a in u.w.items(): r*=Fr(p)**(a*n)
    return -r if (u.s*n)%2 else r
def qv(p,n): x=p(fmpq(n)); return Fr(int(x.numer()),int(x.denom()))
def directP(Pc,a,o,top,tl=8.0):
    N=max(i for i in Pc if i is not None); fails=[]
    signal.setitimer(signal.ITIMER_REAL,tl)
    try:
        for n in range(o+N,top+1):
            if sum((qv(p,n)*(a(n-i) if i is not None else 1) for i,p in Pc.items()),Fr(0))!=0: fails.append(n)
    finally: signal.setitimer(signal.ITIMER_REAL,0)
    return o+N,fails
def bisect(e):
    """pairs of formulas a(2n)=X, a(2n+1)=Y stated in one line"""
    out=[]
    for tag in 'NF':
        for x in e.get(tag,[]):
            if BAD.search(x): continue
            m0=re.search(r'a\(2\*?n\)\s*=\s*',x); m1=re.search(r'a\(2\*?n\s*\+\s*1\)\s*=\s*',x); mm=re.search(r'a\(2\*?n\s*-\s*1\)\s*=\s*',x)
            if not m0 or not (m1 or mm): continue
            out.append((tag,x,x[m0.end():],x[(m1 or mm).end():],bool(m1)))
    return out
def repl_a(t,X):
    if t[0]=='a':
        l=aslin(t[1],None)
        if l==(2,0,0): return X
        raise Fail('a arg')
    return tuple(repl_a(x,X) if isinstance(x,tuple) else x for x in t)
def work_bis(A,idx,txt,e,maxJ,tl):
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: return None
    T=terms(e); o=offs(e); why=[]
    for tag,line,sx,sy,plus in bisect(e):
        try:
            X=Parser(sx).add(); Y=Parser(sy).add()
            if hasa(Y): Y=repl_a(Y,X)
            if hasa(X): continue
            if not plus: Y=subst_ast(Y,'n',('add',('var','n'),num_(1)))
            signal.setitimer(signal.ITIMER_REAL,3)
            bad=[]; ok=0
            def f(n): return ev(X if n%2==0 else Y,{'n':Fr(n//2)})
            for j,v in enumerate(T[:60]):
                try: w=f(o+j)
                except Fail: w=None
                if w!=v: bad.append(o+j)
                else: ok+=1
                if len(bad)>3: break
            if len(bad)>3 or ok<6 or (bad and max(bad)>o+4): continue
            signal.setitimer(signal.ITIMER_REAL,tl)
            r=prove2(None,Pc,maxJ,tl,cfgs=((2,1),),cls=[flat(X),flat(Y)])
            val={}
            def a(n):
                if n not in val: val[n]=Fr(T[n-o]) if n in bad else f(n)
                return val[n]
            N=max(i for i in Pc if i is not None); top=max(r['top'],o+N,(max(bad) if bad else 0)+N+1)+3
            st,ff=directP(Pc,a,o,top)
            lim=max(min(2*nb+rr for rr,R,nb in r['res']),(max(bad) if bad else 0)+N+1)
            rr=dict(id=A,idx=idx,claim=claim,sh=sh,rest=rest,line=line,tag=tag,R=max(x[1] for x in r['res']),nb=max(2*nb+q_ for q_,R,nb in r['res']),start=st,top=top,fails=ff,J=r['J'],inh=[],plain=r['np'],matched=ok,nt=len(T[:60]),deffail=bad,cfg=(2,1),defsh=0)
            if ff and max(ff)>=lim: return dict(rr,st='FALSE?',why='fails %s lim %d'%(ff[:6],lim))
            return dict(rr,st='PROVED')
        except TO: why.append('TO')
        except Fail as x: why.append(str(x))
        except Exception as x: why.append(repr(x))
        finally: signal.setitimer(signal.ITIMER_REAL,0)
    return dict(id=A,idx=idx,st='OPEN',claim=claim,why=why) if why else None
def work2(A,idx,txt,e,maxJ,tl):
    if re.search(r'proof|proved|proven|conjecture is true|conjecture was correct',txt,re.I): return dict(id=A,idx=idx,st='SKIP')
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: return dict(id=A,idx=idx,st='NOP',why=str(x))
    T=terms(e); o=offs(e); why=[]; seen=set(); recs=[]
    base=dict(id=A,idx=idx,claim=claim,sh=sh,rest=rest)
    for tag,line,s,y in cands2(e):
        for mode in ((0,1,2) if '[' in y[:200] else (0,1)):
            try: t=Parser(y if mode<2 else y.replace('[','(').replace(']',')'),mode%2).add()
            except (Fail,RecursionError): continue
            if (t,s) in seen or t[0] in('num','var'): continue
            seen.add((t,s))
            if hasa(t): recs.append((tag,line,s,t)); continue
            if s: t=subst_ast(t,'n',('add',('var','n'),('num',Fr(-s))))
            signal.setitimer(signal.ITIMER_REAL,2.5); bad=[]; ok=0; TT=T[:60]
            try:
                for j,v in enumerate(TT):
                    try: w=ev(t,{'n':Fr(o+j)})
                    except Fail: w=None
                    if w!=v:
                        bad.append(o+j)
                        if len(bad)>3 or j>3: break
                    else: ok+=1
            except TO: continue
            except Exception: continue
            finally: signal.setitimer(signal.ITIMER_REAL,0)
            if ok<6 or ok+len(bad)!=len(TT): continue
            try:
                r=prove2(t,Pc,maxJ,tl)
                if r['top']>3000: raise Fail('nb %d'%r['top'])
                val={}
                def a(n):
                    if n not in val: val[n]=Fr(T[n-o]) if n in bad else ev(t,{'n':Fr(n)})
                    return val[n]
                N=max(i for i in Pc if i is not None); top=max(r['top'],o+N)+3
                st,f=directP(Pc,a,o,top)
                lim=min(r['cfg'][0]*nb+rr for rr,R,nb in r['res'])
                rr=dict(base,line=line,tag=tag,R=max(x[1] for x in r['res']),nb=max(r['cfg'][0]*nb+rr for rr,R,nb in r['res']),start=st,top=top,fails=f,J=r['J'],inh=[],plain=r['np'],matched=ok,nt=len(TT),deffail=bad,cfg=r['cfg'],defsh=s)
                if f and max(f)>=lim: return dict(rr,st='FALSE?',why='fails %s lim %d'%(f[:6],lim))
                return dict(rr,st='PROVED')
            except TO: why.append('TO: '+line[:50])
            except Fail as x: why.append('%s: %s'%(x,line[:50]))
            except Exception as x: why.append('EXC %r %s: %s'%(x,traceback.format_exc()[-200:],line[:50]))
            finally: signal.setitimer(signal.ITIMER_REAL,0)
    for tag,line,s,t in recs:
        try:
            signal.setitimer(signal.ITIMER_REAL,tl)
            c=recdef(t,s); J=c['J']
            # verify on the published terms
            f=[]
            for n in range(o+J,o+len(T)):
                if n<c['n0'] and n<o+J+6:
                    try: x=sum(qv(c['L'][i],n)*T[n-i-o] for i in range(J+1))-sum(uval(u,n) for u in c['inh'].values())
                    except Exception: f.append(n); continue
                else: x=sum(qv(c['L'][i],n)*T[n-i-o] for i in range(J+1))-sum(uval(u,n) for u in c['inh'].values())
                if x!=0: f.append(n)
            if len(f)>3 or len(T)-J-len(f)<6 or (f and max(f)>o+J+4): continue
            c['n0']=max([c['n0']]+[x+1 for x in f])
            inh=Pc.get(None); Pl={i:p for i,p in Pc.items() if i is not None}
            pl=[] if inh is None else [(U(RF(inh),{},{},0),0,{0:ONE})]
            R,m,nb=decide(Pl,[c],pl)
            if R>0: nb=max(nb,maxroot(m[R])+1)
            val={}
            def a(n):
                if n-o<len(T): return Fr(T[n-o])
                if n not in val:
                    val[n]=(sum(uval(u,n) for u in c['inh'].values())-sum(qv(c['L'][i],n)*a(n-i) for i in range(1,J+1)))/qv(c['L'][0],n)
                return val[n]
            N=max(i for i in Pc if i is not None); top=max(nb+R,o+N)+3
            if top>900: raise Fail('nb %d'%nb)
            st,ff=directP(Pc,a,o,top)
            rr=dict(base,line=line,tag=tag,R=R,nb=nb,start=st,top=top,fails=ff,J=[J],inh=[len(c['inh'])],plain=0,matched=len(T)-J-len(f),nt=len(T)-J,deffail=f,cfg=(1,1),defsh=s,rec=1)
            if ff and max(ff)>=nb: return dict(rr,st='FALSE?',why='fails %s lim %d'%(ff[:6],nb))
            return dict(rr,st='PROVED')
        except TO: why.append('TO rec: '+line[:50])
        except Fail as x: why.append('rec %s: %s'%(x,line[:50]))
        except Exception as x: why.append('EXC %r %s: %s'%(x,traceback.format_exc()[-200:],line[:50]))
        finally: signal.setitimer(signal.ITIMER_REAL,0)
    b=work_bis(A,idx,txt,e,maxJ,tl)
    if b: return b
    return dict(base,st='OPEN' if why else 'NODEF',why=why)
