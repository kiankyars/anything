import sys, json, re, signal, time, math
import ser, core
from ev import *
from rec import *
from cand import *
P0='/tmp/claude-0/s/009328173979/scratchpad/'
DD=json.load(open(P0+'tm/fam/mathar_algebraic/data.json')); pool,D=DD['pool'],DD['D']
PROVEDRE=re.compile(r'(Mathar|recurrence|conjecture)[^.]{0,120}(is true|proved|proven|follows|is correct|confirmed|are true|was proved)|(proof|proved|proven|follows|confirmed)[^.]{0,80}(Mathar|conjecture|recurrence)|conjecture(s)? (confirmed|above (is|are) (true|correct))|satisfies the differential equation.*conjecture',re.I)
class TO(Exception): pass
def onalarm(*a): raise TO()
signal.signal(signal.SIGALRM,onalarm)
def subst(ast,c):
    if isinstance(ast,tuple):
        if len(ast)==2 and ast[0]=='sym' and ast[1] in c: return ('num',c[ast[1]])
        return tuple(subst(q,c) for q in ast)
    if isinstance(ast,list): return [subst(q,c) for q in ast]
    return ast
def terms(r):
    s=''.join(r.get('S',[])+r.get('T',[])+r.get('U',[]))
    return [int(t) for t in s.replace(' ','').split(',') if t not in('','-')]
IMPC={}
def imp_defs(nm,text,var,out):
    """auxiliary function given by an equation; returns list of defs"""
    others={k:v for k,v in out.items() if k!=nm}
    try:
        l,pos,p=parse_prefix(text,[var],list(others)+[nm])
        if not text[pos:].startswith('='): return []
        rr,pos2,_=parse_prefix(text[pos+1:],[var],list(others)+[nm])
        a=evA(('-',l,rr),{var:vx(),'__var__':var},others,nm,var)
        if len(a.n)<3 or max(e.low().l for e in a.n)>0: return []
        P=to_mpoly([e.low() for e in a.n])
        return [('imp',f,s) for f,s in series_roots(P)]
    except (PE,Fail,SFail,ZeroDivisionError,IndexError,ValueError,KeyError,AttributeError,TypeError,StopIteration): return []
def mkdefs(raw,var,full='',branch=0):
    names=[k for k in raw]
    out={}
    for k,(par,body) in raw.items():
        for pv in ([par] if par else [])+[var]:
            try:
                b=norm(body); a,pos,p=parse_prefix(b,{pv,var},[n for n in names if n!=k])
                out[k]=(pv,a,out); break
            except Exception: pass
    if full:
        for A,eq in IMP.items():
            if A in full:
                L=imp_defs('Y',eq,'x',{})
                if L: out[A]=L[0]
                for m in re.finditer(r"([A-Za-z])\s*(?:\(\w\))?\s*(?:=[^,;=]*)?\s*(?:is|=)?\s*(?:the\s+)?(?:o\.)?g\.?f\.?\s*(?:of|for)\s*(?:\w+\s+){0,3}"+A,full):
                    if L: out[m.group(1)]=L[0]
        for nm,x in imps_in(full,var):
            if nm in out and out[nm][0]=='imp' : continue
            L=imp_defs(nm,x,var,out)
            if L: out[nm]=L[branch%len(L)]
    return out
def match(v,o,t,ntry=(0,1,-1,2,-2,3,-3)):
    """compare with the published terms: returns (kind,shift,bad) or None"""
    s=v.s
    for kind in('o','e'):
        for d in ntry:
            if kind=='e' and d<0: continue
            bad=[]; ok=0
            try:
                for i,a in enumerate(t):
                    n=o+i
                    if n+d>=s.abs(): break
                    c=s.coeff(n+d)
                    if kind=='e':
                        if n+d<0: c=fmpq(0) if a==0 else None
                        else: c=c*math.factorial(n+d)
                    if c is not None and c==a: ok+=1
                    else:
                        bad.append(n)
                        if len(bad)>2 or i>3: break
                else:
                    pass
            except IndexError: pass
            if ok+len(bad)<min(len(t),8) : continue
            if len(bad)<=2 and all(b<=o+3 for b in bad) and ok>=max(5,3*len(bad)+3) and ok+len(bad)==len(t):
                return kind,d,bad,ok
    return None
def build(kind,d,bad,v,o,t):
    """y with y=sum_{n>=o} a(n) x^n (or x^n/n!), as Tr and S"""
    y,s=v.k,v.s
    if kind=='o':
        if d: xs=ex()**(-d); y=y*tr(xs); s=s.shift(-d)
        # remove coefficients below the offset and repair 'bad' ones
        cor={}
        for n in range(s.v,o):
            c=s.coeff(n)
            if c!=0: cor[n]=-c
        for n in bad: cor[n]=fmpq(t[n-o])-s.coeff(n)
        for n,c in cor.items():
            y=y+tr(ec(Fr(int(c.p),int(c.q)))*ex()**n); s=s+S(n,[c],ser.CAP)
        return y,s,cor
    for _ in range(d): y=y.der(); s=sder(s)
    cor={}
    for n in range(0,o):
        c=s.coeff(n)
        if c!=0: cor[n]=-c
    for n in bad:
        if n>=0: cor[n]=fmpq(t[n-o])/math.factorial(n)-s.coeff(n)
    for n,c in cor.items(): y=y+tr(ec(Fr(int(c.p),int(c.q)))*ex()**n); s=s+S(n,[c],ser.CAP)
    return y,s,cor
def seq(kind,s,n):
    if n<0: return fmpq(0)
    c=s.coeff(n); return c if kind=='o' else c*math.factorial(n)
def residual(rec,f,n):
    return sum((p(fmpq(n))*f(n-k) for k,p in rec.items() if k is not None),fmpq(0))+(rec[None](fmpq(n)) if None in rec else 0)
def test(rec,kind,y,s,o,t,sh=False):
    """returns (status,n0,info)"""
    ks=[k for k in rec if k is not None]; kmax=max(ks); kmin=min(ks); start=o+kmax
    inh=rec.get(None)
    if kind=='o':
        r=apply_ogf(rec,y); shift=0
    else:
        r,K=apply_egf(rec,y); shift=K
    if inh is not None:
        # add g.f. of the polynomial inh(n): sum_{n>=0} inh(n+shift) x^n (/n!)
        g=inh(fmpq_poly([shift,1])) if shift else inh
        fc=falling(g); add_=Tr({})
        if kind=='o':
            for j,c in enumerate(fc):      # sum n^(j) x^n = j! x^j/(1-x)^(j+1)
                if c!=0: add_=add_+tr(ec(Fr(int(c.p),int(c.q))*math.factorial(j))*ex()**j*(ec(1)-ex())**(-(j+1)))
        else:
            E=vexp(vx()).k
            for j,c in enumerate(fc):
                if c!=0: add_=add_+E*tr(ec(Fr(int(c.p),int(c.q)))*ex()**j)
        r=r+add_
    p=is_poly(r)
    if p is not None:
        bad=sorted(e+shift for e in p if e+shift>=start)
        n0=max([start]+[b+1 for b in bad])
        # cross-check with the exact series
        for n in range(max(start,0) if kind=='o' else start,min(s.abs()-1,o+len(t)-1)+1):
            if n+(-kmin)>o+len(t)-1: break
            v=residual(rec,lambda m:seq(kind,s,m) if m>=o else fmpq(0),n)
            if (v!=0)!=(n in bad): return 'INCONSISTENT',n,p
        return 'PROVED',n0,bad
    # not polynomial: look for counterexamples in the exact series
    fails=[]
    top=(s.abs()-1)+kmin
    for n in range(start,top+1):
        if residual(rec,lambda m:seq(kind,s,m) if m>=o else fmpq(0),n)!=0: fails.append(n)
    if fails and fails[-1]>=top-3 and len(fails)>5:
        alt=''
        if not sh:
            for q in (1,-1,2,-2,3,-3,4,-4):
                rec2={k:p(fmpq_poly([-q,1])) for k,p in rec.items()}
                r2=test(rec2,kind,y,s,o,t,True)
                if r2[0]=='PROVED': alt='SHIFT %d (n>=%s) '%(q,r2[1]); break
        return 'FALSE',fails[0],alt+str(fails)
    return 'OPEN',None,fails[:5]
VARS='xztqyuswvhXZ'
def run(a,limit=6,verbose=False):
    r=D[a]; o=int(re.match(r'-?\d+',r['O'][0]).group()); t=terms(r); lines=pool[a]
    res={}; recs=[]
    for nm,txt in lines:
        if re.search(r'[Pp]roved|[Cc]onfirmed',txt): continue
        try: pr=parse_rec(txt)
        except Exception as e: pr=None
        if pr is None:
            if verbose: print('  REC?',txt[:150])
            continue
        recs.append((txt,pr[0],pr[1]))
    if not recs: return 'norec',None
    ser.setcap(max(40,len(t)+o+14))
    status='nocand'; best={}
    tried=set()
    t0=time.time()
    for tag,line,kind,x,full in candidates(r):
        if time.time()-t0>limit*4: break
        import ev as _ev; _ev.NA=1 if re.search(r'Elliptic|\[\s*-|\(\s*-\s*\d+/\d+\s*,',full) else 0
        raw=defs_in(full); consts={}
        for mm in re.finditer(r'(?<![A-Za-z])([a-z])\s*=\s*(-?\d+)(?![\w*+/^-])',full[full.find(x)+3:] if x in full else full): consts[mm.group(1)]=Fr(int(mm.group(2)))
        for q in consts: raw.pop(q,None)
        letters=[c for c in VARS if c not in consts and re.search(r'(?<![A-Za-z])'+c+r'(?![A-Za-z])|'+c+r'(?=\W|\d|$)',x[:400]) and c not in raw]
        if not letters: letters=['x']
        for var in letters[:3]:
            for tight in (True,False,'b1','b2'):
                branch={'b1':1,'b2':2}.get(tight,0)
                if branch:
                    if not re.search(r'where|with',full): continue
                    tight=True
                eqname=None
                for mode in ('expr','eq'):
                    if mode=='eq' and kind=='rev': continue
                    signal.setitimer(signal.ITIMER_REAL,limit)
                    try:
                        fresh(); defs=mkdefs(raw,var,full,branch)
                        if mode=='expr':
                            ast,pos,p=parse_prefix(x,[var]+(['Pi'] if re.search(r'erf|Elliptic',x) else [])+[k for k in consts if k!=var and k not in defs],list(defs),tight); ast=subst(ast,consts)
                            key=(repr(ast),var,kind,str(sorted((k,str(v[1])[:200]+(str(v[2].c[:3]) if v[0]=='imp' else '')) for k,v in defs.items())))
                            if key in tried: continue
                            tried.add(key)
                            env={var:vx(),'__var__':var}; env.update({k:q for k,q in consts.items() if k!=var})
                            v=ev(ast,env,defs)
                            if kind=='rev': v=reversion(v)
                            m=match(v,o,t)
                            if not m: continue
                            usedtext=x[:pos].strip()
                        else:
                            m1=re.search(r'\b([A-Za-z])\(('+var+r')\)',x) or re.search(r'(?<![A-Za-z])([A-Zgy])(?![A-Za-z(])()',x)
                            if not m1: continue
                            nmA=m1.group(1)
                            defs2={k:v for k,v in defs.items() if k!=nmA}
                            fn=list(defs2)+[nmA]
                            x2=x; l,pos,p=parse_prefix(x2,[var],fn,tight)
                            if not x2[pos:].startswith('='):
                                # 'A = F' cut before: use text with the name in front
                                l=('ap',nmA,None); rr=(l0:=parse_prefix(x2,[var],fn,tight))[0]; pos2=l0[1]; pos=-1
                                usedtext=nmA+'('+var+') = '+x2[:pos2].strip()
                            else:
                                rr,pos2,_=parse_prefix(x2[pos+1:],[var],fn,tight)
                                usedtext=x2[:pos+1+pos2].strip()
                            key=('eq',repr(l),repr(rr),var)
                            if key in tried: continue
                            tried.add(key)
                            env={var:vx(),'__var__':var}; env.update({k:q for k,q in consts.items() if k!=var})
                            m=None
                            for d in dict.fromkeys((0,-o,1,-1)):
                                for kd in ('o','e'):
                                    if kd=='e' and d!=0: continue
                                    c=[fmpq(q) for q in t] if kd=='o' else [fmpq(q)/math.factorial(o+i) for i,q in enumerate(t)]
                                    sy=S(o+d,c,len(c))
                                    if sy.n<6: continue
                                    try:
                                        fresh(); 
                                        v=algeq(l,rr,env,defs2,nmA,var,sy); m=(kd,d,[],len(t)); break
                                    except (Fail,SFail,ZeroDivisionError,IndexError) as e: 
                                        if verbose: print('   eq',d,kd,e)
                                        continue
                                if m: break
                            if not m: continue
                        y,s,cor=build(m[0],m[1],m[2],v,o,t)
                        signal.setitimer(signal.ITIMER_REAL,0)
                    except TO:
                        if verbose: print('   timeout in evaluation',x[:60])
                        continue
                    except (PE,Fail,SFail,ZeroDivisionError,IndexError,ValueError,OverflowError,KeyError,AttributeError,TypeError,RecursionError,ArithmeticError) as e:
                        if verbose: print('   ',mode,var,tight,type(e).__name__,str(e)[:80],'|',x[:70])
                        continue
                    finally: signal.setitimer(signal.ITIMER_REAL,0)
                    status='matched'
                    info=dict(tag=tag,line=line,used=usedtext,kind=m[0],shift=m[1],bad=m[2],ok=m[3],nt=len(t),cor={str(k):str(c) for k,c in cor.items()},lev=[q for q in T.m[1:]],gens=len(GEN))
                    for i,(txt,rec,rt) in enumerate(recs):
                        if best.get(i,('',))[0]=='PROVED': continue
                        signal.setitimer(signal.ITIMER_REAL,limit)
                        try: st=test(rec,m[0],y,s,o,t)
                        except TO: st=('OPEN',None,'timeout')
                        except (Fail,SFail,ZeroDivisionError,IndexError,TypeError) as e: st=('OPEN',None,type(e).__name__+':'+str(e))
                        finally: signal.setitimer(signal.ITIMER_REAL,0)
                        if verbose: print('  ->',st[0],st[1],str(st[2])[:100],'|',usedtext[:80])
                        if i not in best or best[i][0]!='PROVED': best[i]=(st[0],st[1],st[2],info)
                    if len(best)==len(recs) and all(b[0]=='PROVED' for b in best.values()): return 'done',(recs,best)
                    if any(b[0]=='FALSE' for b in best.values()) and all(b[0] in('PROVED','FALSE') for b in best.values()): return 'done',(recs,best)
    return status,(recs,best)
if __name__=='__main__':
    if sys.argv[1]=='-v':
        for a in sys.argv[2:]:
            print(a,D[a]['N'][0][:100]); st,b=run(a,verbose=True); print('==',st, None if not b else {i:(q[0],q[1],str(q[2])[:80],q[3]['used'][:80],q[3]['shift'],q[3]['bad']) for i,q in b[1].items()})
        sys.exit()
    i,m=int(sys.argv[1]),int(sys.argv[2]); out=open('raw_%s_%d.jsonl'%(sys.argv[3],i),'w'); t0=time.time(); TL=float(sys.argv[4]); lim=float(sys.argv[5])
    ids=sorted(D) if len(sys.argv)<7 else [l.strip() for l in open(sys.argv[6])]
    for k,a in enumerate(ids):
        if k%m!=i: continue
        if time.time()-t0>TL: out.write(json.dumps({'id':a,'status':'notrun'})+'\n'); continue
        t1=time.time()
        try: st,b=run(a,lim)
        except Exception as e: st,b='error:'+type(e).__name__+str(e)[:100],None
        rec={'id':a,'status':st,'time':round(time.time()-t1,2)}
        if b: rec['res']=[{'txt':b[0][j][0],'rec':b[0][j][2],'st':q[0],'n0':q[1],'x':str(q[2])[:300],'info':q[3]} for j,q in sorted(b[1].items())]
        out.write(json.dumps(rec)+'\n'); out.flush()
