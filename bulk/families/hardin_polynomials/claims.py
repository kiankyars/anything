# reads the published conjectures of an entry directly from the snapshot, including "for n mod k = j" and g.f. lines
import json,re,sys,os
from fractions import Fraction
from math import gcd
S='/tmp/claude-0/s/009328173979/scratchpad'; F=S+'/tm/fam/hardin_polynomials'
sys.path.insert(0,F); from runA import parse_rec,parse_poly
from runB import phi,multQ,polyval
def _load():
    f=F+'/raw_claims.json'
    if os.path.exists(f): return json.load(open(f))
    want={d['id'] for d in json.load(open(F+'/rows.json'))}; q={}
    for l in open(S+'/oeis/all.jsonl'):
        if 'mpirical' not in l: continue
        A,t=json.loads(l)
        if A in want: q[A]=[x for x in t.get('F',[])+t.get('C',[]) if 'mpirical' in x]
    json.dump(q,open(f,'w')); return q
RAW=_load()
def pmul(a,b):
    r=[0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        for j,y in enumerate(b): r[i+j]+=x*y
    return r
def polyx(s):
    """integer polynomial in x given as an expression with + - * ^ ( )"""
    s=s.replace(' ','').replace('^','**')
    if not re.fullmatch(r'[0-9x+\-*()]+',s): return None
    class X:
        def __init__(z,c): z.c=c
        def w(z,o): return o if isinstance(o,X) else X([o])
        def __add__(z,o): o=z.w(o); n=max(len(z.c),len(o.c)); return X([(z.c[i] if i<len(z.c) else 0)+(o.c[i] if i<len(o.c) else 0) for i in range(n)])
        __radd__=__add__
        def __neg__(z): return X([-v for v in z.c])
        def __pos__(z): return z
        def __sub__(z,o): return z+(-z.w(o))
        def __rsub__(z,o): return z.w(o)-z
        def __mul__(z,o): return X(pmul(z.c,z.w(o).c))
        __rmul__=__mul__
        def __pow__(z,k):
            r=X([1])
            for _ in range(k): r=r*z
            return r
    try: v=eval(s,{'__builtins__':{}},{'x':X([0,1])})
    except Exception: return None
    c=v.c if isinstance(v,X) else [v]
    while len(c)>1 and c[-1]==0: c.pop()
    return c
def claims(A,off):
    out=[]
    for x in RAW.get(A,[]):
        if re.search(r'verified|proved|proven',x,re.I): continue
        m=re.match(r'\s*Empirical(?: formula)?( for n mod (\d+) = (\d+)| g\.f\.| G\.f\.)?\s*:\s*(.*)$',x)
        if not m: continue
        body=re.sub(r'\s+-\s+_[^_]+_.*$','',m[4]).strip(); k,j=(int(m[2]),int(m[3])) if m[2] else (1,0)
        if m[1] and 'g.f' in m[1].lower():
            b=re.sub(r'[.;,]\s*$','',body); q=re.match(r'^(.*)/\s*(\(.*\))$',b)
            if not q: continue
            # split numerator / denominator at the last top level slash
            d=0; cut=None
            for i,ch in enumerate(b):
                if ch=='(': d+=1
                elif ch==')': d-=1
                elif ch=='/' and d==0: cut=i
            if cut is None or b.count('/')!=1: continue
            N,Dn=polyx(b[:cut]),polyx(b[cut+1:])
            if N and Dn and abs(Dn[0])==1:
                if Dn[0]==-1: N=[-v for v in N]; Dn=[-v for v in Dn]
                out.append(dict(kind='gf',N=N,D=Dn,start=off,text=x.strip()))
            continue
        for part in re.split(r';\s*(?=a\(n\))',body):
            m2=re.match(r'a\(n\)\s*=\s*(.*)$',part.strip())
            if not m2: continue
            rhs=m2[1]; mm=re.search(r'\s*for\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,]?\s*$',rhs); st=None
            if mm: st=int(mm[2])+(1 if mm[1]=='>' else 0); rhs=rhs[:mm.start()]
            rhs=re.sub(r'[.;,]\s*$','',rhs.strip()); r=parse_rec(rhs)
            if r: out.append(dict(kind='rec',r=r,start=max(st if st is not None else 0,off+max(r)),k=1,j=0,text=x.strip())); continue
            p=parse_poly(rhs)
            if p: out.append(dict(kind='poly',p=p,start=st if st is not None else off,k=k,j=j,text=x.strip()))
    return out
def dpoly(D):
    r=[1]
    for j,e in D.items():
        for _ in range(e): r=pmul(r,phi(j))
    return r if r[0]==1 else [-v for v in r]
def decide(cl,D,nu,A,sh,off,terms):
    """A[L], L=n+sh, exact for L=0..len(A)-1 with len(A)-1 >= deg D + nu; sum A[L]t^L = N/D with deg N <= deg D + nu.
    returns list of (status, claim, note, terms checked, terms matched)"""
    Dp=dpoly(D); g=len(Dp)-1; assert len(A)-1>=g+nu; A=list(A)
    def ext(u):
        while len(A)<=u: L=len(A); A.append(-sum(Dp[i]*A[L-i] for i in range(1,g+1) if L>=i))
    ext(off+len(terms)-1+sh); chk=[(off+i,x) for i,x in enumerate(terms)]; mat=sum(A[n+sh]==x for n,x in chk); out=[]
    for c in cl:
        bad=None
        if c['kind']=='rec':
            r=max(c['r']); Q=[1]+[-c['r'].get(i,0) for i in range(1,r+1)]; dg=sum((len(phi(j))-1)*min(e,multQ(Q,j)) for j,e in D.items()); N=c['start']+sh; top=max(r+nu+g-dg,N+g-dg-1,N); ext(top)
            bad=[L-sh for L in range(N,top+1) if sum(Q[i]*A[L-i] for i in range(r+1) if L>=i)!=0]
        elif c['kind']=='gf': # sum_{n>=off} a(n)x^n = N/D ; difference has denominator lcm(D,Dn) at worst D*Dn
            Q=c['D']; r=len(Q)-1; top=max(g+nu,len(c['N']))+r+g+2; ext(top+sh); a=[A[n+sh] if n>=off else 0 for n in range(top+1)]
            bad=[n for n in range(top+1) if sum(Q[i]*a[n-i] for i in range(r+1) if n>=i)!=(c['N'][n] if n<len(c['N']) else 0)]
        else:
            k,j=c['k'],c['j']; e={}
            for i,x in D.items(): e[i//gcd(i,k)]=max(e.get(i//gcd(i,k),0),x)
            e[1]=max(e.get(1,0),max(c['p'])+1); cnt=sum(x*(len(phi(i))-1) for i,x in e.items()); n1=max(c['start'],nu+1-sh); top=n1+k*(cnt+1); ext(top+sh)
            bad=[n for n in range(c['start'],top+1) if n%k==j%k and polyval(c['p'],n)!=A[n+sh]]
        st='MODEL_MISMATCH' if mat!=len(chk) or mat<4 else 'FALSE' if bad else 'PROVED'
        out.append((st,c,f'first failure at n={bad[0]}' if bad else '',len(chk),mat))
    return out
def record(d,res,method):
    bad=[x for x in res if x[0]!='PROVED']; st='PROVED' if any(x[0]=='PROVED' for x in res) else res[0][0]
    e=dict(id=d['id'],family='hardin_polynomials',status=st,claim=' || '.join(x[1]['text'] for x in res if x[0]==st),basis='NAME: '+d['name'],method=method,terms_checked=res[0][3],terms_matched=res[0][4],note='; '.join(f"{x[0]}: {x[1]['text']} ({x[2]})" for x in bad) if st=='PROVED' else res[0][2])
    open(F+'/final_raw.jsonl','a').write(json.dumps(e)+'\n'); return e
