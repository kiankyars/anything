import re
s=open('cand.py').read()
s=s.replace("""    t=re.split(r'\\s+-\\s+_|\\s*\\[?_[A-Z]|\\. - ',t)[0]""","""    t=re.split(r'\\s+-\\s+_|(?<=[\\s\\[(.,])_[A-Z][a-z.]|\\. - ',t)[0]
    t=re.sub(r'\\b(?:BesselI|Bessel_I|I)_(\\d+)\\s*\\(',r'BesselI(\\1,',t); t=re.sub(r'\\bBesselJ_(\\d+)\\s*\\(',r'BesselJ(\\1,',t)""")
s=s.replace("""        for m in re.finditer(r'[Ss]atisf""","""        for m in re.finditer(r'(?:[Gg]\\.\\s?[Ff]\\.?|[Gg]enerating function)\\s*:?=?\\s*(?=\\()',t): starts.append(m.end())
        for m in re.finditer(r'[Ss]atisf""")
s=s.replace("def defs_in(t):","""IMP={'A001764':'Y=1+x*Y^3','A002293':'Y=1+x*Y^4','A002294':'Y=1+x*Y^5','A002295':'Y=1+x*Y^6','A002296':'Y=1+x*Y^7','A007556':'Y=1+x*Y^8','A004148':'Y=1+x*Y+x^2*Y*(Y-1)'}
def imps_in(t,var):
    \"\"\"implicitly defined auxiliary functions: list of (name, equation text)\"\"\"
    out=[]
    for m in re.finditer(r'(?:where|with|and|satisf(?:ies|y|ying)|given by|defined by|,)\\s+(?=[-+(\\dA-Za-z])',t):
        x=t[m.end():]
        if '=' not in x[:200]: continue
        x=re.sub(r'^([A-Za-z])\\s*=\\s*\\1\\(\\w\\)\\s*(?:,\\s*the g\\.f\\.[^,]*,)?\\s*(?:satisfies|is given by|is defined by)\\s*','',x)
        x=re.sub(r'^([A-Za-z])\\(\\w\\)\\s*(?:satisfies|is given by|is defined by)\\s*','',x)
        for nm in dict.fromkeys(re.findall(r'(?<![A-Za-z])([A-Za-z])(?![A-Za-z])',x[:120])):
            if nm in (var,'e','i'): continue
            out.append((nm,x))
    return out
def defs_in(t):""")
open('cand.py','w').write(s)
s=open('ev.py').read()
# implicit definitions
s=s.replace("""        par,body,dd=d
        if ast[2] is None""","""        if d[0]=='imp':
            arg=env[env['__var__']] if ast[2] is None else E(ast[2][0])
            return imp_at(d[1],d[2],arg)
        par,body,dd=d
        if ast[2] is None""")
s=s.replace("def srev(s):","""def series_roots(P):
    \"\"\"power series roots Y(X) of the factors of P with a simple rational start; yields (factor, series)\"\"\"
    c,fs=P.factor(); res=[]
    for f,k in fs:
        co={}
        for (i,j),v in f.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(v)
        if max(co)==0: continue
        for sh in range(0,3):
            # Y = X^sh W
            c2={}
            for j,dd in co.items():
                for i,v in dd.items(): c2.setdefault(j,{})[i+sh*j]=v
            lo=min(i for dd in c2.values() for i in dd)
            c2={j:{i-lo:v for i,v in dd.items()} for j,dd in c2.items()}
            p0=fmpz_poly([c2.get(j,{}).get(0,0) for j in range(max(c2)+1)])
            if p0==0 or p0.degree()<1: continue
            dp=p0.derivative()
            for g,e in p0.factor()[1]:
                if g.degree()!=1 : continue
                r=fmpq(-int(g[0]),int(g[1]))
                if sh and r==0: continue
                if e!=1: continue
                w=S(0,[r],ser.CAP) if r!=0 else S(ser.CAP,[],0)
                for _ in range(12):
                    val=None; der=None; pw=ser.const(1)
                    ev0=S(ser.CAP,[],0); ev1=S(ser.CAP,[],0); pj=[ser.const(1)]
                    for j in range(1,max(c2)+1): pj.append(pj[-1]*w)
                    for j,dd in c2.items():
                        cc=[0]*(max(dd)+1)
                        for i,v in dd.items(): cc[i]=v
                        cs=S(0,[fmpq(v) for v in cc],ser.CAP)
                        ev0=ev0+cs*pj[j]
                        if j: ev1=ev1+cs*pj[j-1]*ser.const(j)
                    if ev0.n<=0: break
                    w=w-ev0*ev1.inv()
                res.append((f,w.shift(sh) if w.n>0 else w))
    return res
def imp_at(f,s0,arg):
    a=arg.k.K()
    if arg.s.v<1 and not (arg.s.v==0): raise SFail('composition')
    if arg.s.v<1: raise SFail('composition at nonzero point')
    st=ser.compose_coeffs(lambda k:Fr(int(s0.coeff(k).p),int(s0.coeff(k).q)) if k<s0.abs() else Fr(0),arg.s)
    co={}
    for (i,j),v in f.to_dict().items(): co.setdefault(int(j),{})[int(i)]=int(v)
    p=[]
    for j in range(max(co)+1):
        t=ezero()
        for i,v in co.get(j,{}).items(): t=t+ec(v)*a**i
        p.append(t.low())
    if max(e.l for e in p)==0:
        r=solve_level(to_mpoly(p),st); return r[0] if isinstance(r,tuple) else r
    key=('imp',tuple(elkey(e) for e in p),str(st.c[:12]),st.v)
    if key not in RADM:
        li=p[-1].inv(); RADM[key]=add_level([-(e*li) for e in p[:-1]])
    return V(st,tr(RADM[key]))
def srev(s):""")
s=s.replace("""    t=add_level([El(0,mk(-pol(j),lc)) for j in range(m)])
    return V(sy,tr(t)),f,m""","""    key=('lev',str(f),str(sy.c[:12]),sy.v)
    if key not in RADM: RADM[key]=add_level([El(0,mk(-pol(j),lc)) for j in range(m)])
    return V(sy,tr(RADM[key])),f,m""")
# hypergeometric functions: one base function per class modulo integer shifts
i=s.index("    e=z.k.K(); key=('pFq'"); j=s.index("def vI():")
s=s[:i]+"""    e=z.k.K(); m=max(len(a),len(b)+1)
    import math as _m
    NB=3
    a0=sorted(t-(_m.ceil(t)-1) for t in a); b0=sorted(t-(_m.ceil(t)-1)+NB for t in b)
    if any(t<=0 for t in a+b) or any(t>NB+1 for t in b): a0,b0=sorted(a),sorted(b); base=False
    else: base=True
    key=('pFq',tuple(a0),tuple(b0),elkey(e))
    if key not in GKEY:
        B=[Fr(0),Fr(1)]
        for q in b0: B=[ (B[i-1] if i else 0)+(B[i]*(q-1) if i<len(B) else 0) for i in range(len(B)+1)]
        A=[Fr(1)]
        for q in a0: A=[ (A[i-1] if i else 0)+(A[i]*q if i<len(A) else 0) for i in range(len(A)+1)]
        co_=[ec(B[i] if i<len(B) else 0)-e*ec(A[i] if i<len(A) else 0) for i in range(m+1)]
        g=[newgen('prim',dg=None) for _ in range(m)]
        w=e.der()*e.inv(); li=co_[m].inv()
        G=[Tr({((j,1),):eone()}) for j in g]
        for i in range(m-1): GEN[g[i]]['dg']=G[i+1]*tr(w)
        tpt=Tr({})
        for i in range(m): tpt=tpt-G[i]*tr(co_[i]*li)
        GEN[g[m-1]]['dg']=tpt*tr(w)
        GKEY[key]=(G,w.inv())
    G,wi=GKEY[key]; r=G[0]
    if base:
        rest=list(a0)
        for q in sorted(a):          # F(a+1) = (theta+a)/a F(a)
            c=next(t for t in rest if (q-t).denominator==1); rest.remove(c)
            while c<q: r=(r.der()*tr(wi)+r*tr(ec(c)))*tr(ec(1/c)); c+=1
        rest=list(b0)
        for q in sorted(b):          # F(b-1) = (theta+b-1)/(b-1) F(b)
            c=next(t for t in rest if (q-t).denominator==1); rest.remove(c)
            while c>q: r=(r.der()*tr(wi)+r*tr(ec(c-1)))*tr(ec(1/(c-1))); c-=1
    return V(s,r)
"""+s[j:]
open('ev.py','w').write(s)
s=open('main.py').read()
s=s.replace("""def mkdefs(raw,var):
    names=[k for k in raw]
    out={}""","""IMPC={}
def imp_defs(nm,text,var,out):
    \"\"\"auxiliary function given by an equation; returns list of defs\"\"\"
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
    out={}""")
s=s.replace("""                out[k]=(pv,a,out); break
            except Exception: pass
    return out""","""                out[k]=(pv,a,out); break
            except Exception: pass
    if full:
        for A,eq in IMP.items():
            if A in full:
                L=imp_defs('Y',eq,'x',{})
                if L: out[A]=L[0]
                for m in re.finditer(r"([A-Za-z])\\s*(?:\\(\\w\\))?\\s*(?:=[^,;=]*)?\\s*(?:is|=)?\\s*(?:the\\s+)?(?:o\\.)?g\\.?f\\.?\\s*(?:of|for)\\s*(?:\\w+\\s+){0,3}"+A,full):
                    if L: out[m.group(1)]=L[0]
        for nm,x in imps_in(full,var):
            if nm in out and out[nm][0]=='imp' : continue
            L=imp_defs(nm,x,var,out)
            if L: out[nm]=L[branch%len(L)]
    return out""")
s=s.replace("""        for var in letters[:3]:
            for tight in (True,False):""","""        for var in letters[:3]:
            for tight in (True,False,'b1','b2'):
                branch={'b1':1,'b2':2}.get(tight,0)
                if branch:
                    if not re.search(r'where|with',full): continue
                    tight=True""")
s=s.replace("defs=mkdefs(raw,var)","defs=mkdefs(raw,var,full,branch)")
s=s.replace("key=(repr(ast),var,kind)","key=(repr(ast),var,kind,str(sorted((k,str(v[1])[:200]+(str(v[2].c[:3]) if v[0]=='imp' else '')) for k,v in defs.items())))")
s=s.replace("""        raw=defs_in(full)""","""        raw=defs_in(full); consts={}
        for mm in re.finditer(r'(?<![A-Za-z])([a-z])\\s*=\\s*(-?\\d+)(?![\\w*+/^-])',full[full.find(x)+3:] if x in full else full): consts[mm.group(1)]=Fr(int(mm.group(2)))""")
s=s.replace("""        letters=[c for c in VARS if""","""        letters=[c for c in VARS if c not in consts and""")
s=s.replace("env={var:vx(),'__var__':var}","env={var:vx(),'__var__':var}; env.update({k:q for k,q in consts.items() if k!=var})")
s=s.replace("ast,pos,p=parse_prefix(x,[var],list(defs),tight)","ast,pos,p=parse_prefix(x,[var]+[k for k in consts if k!=var and k not in defs],list(defs),tight); ast=subst(ast,consts)")
s=s.replace("def terms(r):","""def subst(ast,c):
    if isinstance(ast,tuple):
        if len(ast)==2 and ast[0]=='sym' and ast[1] in c: return ('num',c[ast[1]])
        return tuple(subst(q,c) for q in ast)
    if isinstance(ast,list): return [subst(q,c) for q in ast]
    return ast
def terms(r):""")
open('main.py','w').write(s)
