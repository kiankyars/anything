# Parses Colin Barker's conjectured g.f., recurrences and simple closed forms into exact claims (loadSpecs format of tm.hpp).
import json,sys,re,ast,collections
from fractions import Fraction as Fr
from math import comb
S='/tmp/claude-0/s/009328173979/scratchpad'; sys.path.insert(0,S+'/tm')
_a=sys.argv; sys.argv=["x",S]; from prep import parse_rec; sys.argv=_a
def trim(p):
    while p and p[-1]==0: p=p[:-1]
    return p
def add(a,b,s=1):
    n=max(len(a),len(b)); return trim([(a[i] if i<len(a) else 0)+s*(b[i] if i<len(b) else 0) for i in range(n)])
def mul(a,b):
    if not a or not b: return []
    r=[0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        if x:
            for j,y in enumerate(b): r[i+j]+=x*y
    return trim(r)
def divmodp(a,b):
    a=[Fr(x) for x in a]; q=[Fr(0)]*max(0,len(a)-len(b)+1)
    while len(a)>=len(b):
        c=a[-1]/b[-1]; k=len(a)-len(b); q[k]=c
        for i,y in enumerate(b): a[i+k]-=c*y
        a=trim(a[:-1]) if a else a
        if not a: break
    return trim(q),trim(a)
def gcdp(a,b):
    while b: a,b=b,divmodp(a,b)[1]
    return [x/Fr(a[-1]) for x in a]
class R:
    def __init__(s,n,d=None): s.n=trim(n); s.d=d or [Fr(1)]
    def __add__(s,o): return R(add(mul(s.n,o.d),mul(o.n,s.d)),mul(s.d,o.d))
    def __sub__(s,o): return R(add(mul(s.n,o.d),mul(o.n,s.d),-1),mul(s.d,o.d))
    def __mul__(s,o): return R(mul(s.n,o.n),mul(s.d,o.d))
    def __truediv__(s,o):
        if not o.n: raise ZeroDivisionError
        return R(mul(s.n,o.d),mul(s.d,o.n))
    def __neg__(s): return R([-x for x in s.n],s.d)
    def pw(s,k):
        if k<0: return (R([Fr(1)])/s).pw(-k)
        r=R([Fr(1)])
        for _ in range(k): r=r*s
        return r
def ev(node,var):
    if isinstance(node,ast.Expression): return ev(node.body,var)
    if isinstance(node,ast.Constant) and isinstance(node.value,int): return R([Fr(node.value)])
    if isinstance(node,ast.Name) and node.id==var: return R([Fr(0),Fr(1)])
    if isinstance(node,ast.UnaryOp):
        v=ev(node.operand,var); return -v if isinstance(node.op,ast.USub) else v
    if isinstance(node,ast.BinOp):
        if isinstance(node.op,ast.Pow):
            e=ev(node.right,var)
            if len(e.n)>1 or len(e.d)>1: raise ValueError
            k=(e.n[0] if e.n else 0)/e.d[0]
            if k.denominator!=1 or abs(k)>200: raise ValueError
            return ev(node.left,var).pw(int(k))
        a,b=ev(node.left,var),ev(node.right,var)
        if isinstance(node.op,ast.Add): return a+b
        if isinstance(node.op,ast.Sub): return a-b
        if isinstance(node.op,ast.Mult): return a*b
        if isinstance(node.op,ast.Div): return a/b
    raise ValueError(ast.dump(node))
def ratfun(e,var='x'):
    e=e.replace('^','**').replace('[','(').replace(']',')').replace('{','(').replace('}',')').strip()
    e=re.sub(r'(\d|\)|\b'+var+r')\s*(?=\()',r'\1*',e); e=re.sub(r'(\d|\))\s*(?='+var+r')',r'\1*',e)
    r=ev(ast.parse(e,mode='eval'),var)
    if not r.n: return [],[Fr(1)]
    g=gcdp(r.n,r.d); n=divmodp(r.n,g)[0]; d=divmodp(r.d,g)[0]; return n,d
def series(n,d,cnt):
    out=[]
    for i in range(cnt):
        v=n[i] if i<len(n) else Fr(0)
        for j in range(1,min(i,len(d)-1)+1): v-=d[j]*out[i-j]
        out.append(v/d[0])
    return out
strip_sig=lambda s: re.sub(r'\s*\(conjectured\)\.?\s*$','',re.sub(r'\s*[-\[(]*\s*_?Colin Barker_?.*$','',re.sub(r'\s+[-\[(]+\s*_[^_]+_.*$','',s)))
def gfclaim(expr,off,terms):
    expr=expr.strip().rstrip('.,;').strip()
    n,d=ratfun(expr)
    if not n: return None
    if d[0]==0: return None
    c0=d[0]; n=[x/c0 for x in n]; d=[x/c0 for x in d]
    if any(x.denominator!=1 for x in d+n): return None
    r=len(d)-1; s=series(n,d,len(terms)+off+len(n)+12) if off>=0 else None
    if s is None: return None
    T=[int(t) for t in terms]
    for sh in [0]+[k for k in range(-off-1,8) if k]:   # a(m) = [x^(m-sh)]
        def co(m): return s[m-sh] if 0<=m-sh<len(s) else Fr(0)
        k=min(len(T),len(s)-off+min(0,sh)-0)
        if all(co(off+i)==T[i] for i in range(len(T)) if off+i-sh<len(s)) and all(co(m)==0 for m in range(min(0,sh),off)): break
    else: return ('BAD',)
    degP=len(n)-1+sh; rr=max(r,1); c=[int(-x) for x in d[1:]] or [0]
    N=max(degP+1,off+rr)
    vals=[(m,int(co(m))) for m in range(off,N)]
    if N-off>len(T): return ('SHORT',N,c,vals,sh)
    return (N,c,vals,sh)
def claims(A,t):
    off=int(t['O'][0].split(',')[0]); terms=''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',').split(',')
    L=[]; allL=t.get('F',[])+t.get('C',[]); inb=False
    for x in allL:
        if 'Conjecture' in x and 'Colin Barker' in x and '(Start)' in x: inb=True; continue
        if inb:
            if '(End)' in x: inb=False; x=x.replace('(End)','')
            L.append(x); continue
        if 'Colin Barker' in x and re.search(r'mpirical|onjectur',x): L.append(x)
    out=[]; un=[]
    for x in L:
        y=strip_sig(x).strip(); ok=False
        mg=re.search(r'(a\(n\)\s*=.*?)[.;,]?\s*[Gg]\.f\.',y)
        if mg:
            r=None
            rh=mg.group(1).split('=',1)[1]; st=None; mm=re.search(r'\s*(?:for|with)\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,:]?\s*$',rh)
            if mm: st=int(mm.group(2))+(mm.group(1)=='>'); rh=rh[:mm.start()]
            r=parse_rec(rh.strip().rstrip('.,;:').strip())
            if r:
                o=max(r); N=st if st is not None else off+o; out.append(('rec',(max(N,off+o),[r.get(i,0) for i in range(1,o+1)],[],0),x)); ok=True
        m=re.search(r'[Gg]\.f\.\s*(?:\(conjectured\)|\(empirical\))?\s*:?\s*(?:A\(x\)\s*=)?\s*(.*)$',y)
        if m:
            try:
                e=re.split(r'\s+(?:for|with|where)\s',m.group(1))[0]
                c=gfclaim(e,off,terms)
                if c: out.append(('gf',c,x)); ok=True
            except Exception as ex: pass
        else:
            for part in re.split(r'[;]\s*(?=a\(n\))',y):
                m=re.search(r'a\(n\)\s*=\s*(.*)$',part)
                if not m: continue
                rhs=m.group(1); st=None
                mm=re.search(r'\s*(?:for|with)\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,:]?\s*$',rhs)
                if mm: st=int(mm.group(2))+(mm.group(1)=='>'); rhs=rhs[:mm.start()]
                rhs=rhs.strip().rstrip('.,;:').strip(); r=parse_rec(rhs)
                if r:
                    o=max(r); N=st if st is not None else off+o
                    out.append(('rec',(max(N,off+o),[r.get(i,0) for i in range(1,o+1)],[],0),x)); ok=True; continue
                try:
                    n,d=ratfun(rhs,'n')
                    if len(d)==1 and n:
                        p=[a/d[0] for a in n]; deg=len(p)-1; N=st if st is not None else off
                        f=lambda m: sum(a*Fr(m)**e for e,a in enumerate(p))
                        v=[(m,f(m)) for m in range(N,N+deg+1)]
                        if all(q.denominator==1 for _,q in v): out.append(('poly',(N+deg+1,[(-1)**(i+1)*comb(deg+1,i) for i in range(1,deg+2)],[(a,int(b)) for a,b in v],0),x)); ok=True
                except Exception: pass
        if not ok: un.append(x)
    return off,terms,out,un
if __name__=='__main__':
    pool={}
    for l in open(S+'/pools/barker.tsv'):
        a,n,_=l.rstrip('\n').split('\t',2); pool[a]=n
    D={}
    for l in open(S+'/oeis/all.jsonl'):
        if l[2:9] in pool: a,t=json.loads(l); D[a]=t
    sp=open('specs.txt','w'); nm=open('names.txt','w'); idx=open('index.jsonl','w'); st=collections.Counter()
    for a in pool:
        t=D.get(a)
        if not t: st['missing']+=1; continue
        try: off,terms,out,un=claims(a,t)
        except Exception as e: st['err']+=1; continue
        good=[o for o in out if o[1][0] not in('BAD','SHORT')]; bad=[o for o in out if o[1][0]=='BAD']; sh=[o for o in out if o[1][0]=='SHORT']
        solved=bool(re.search(r'(verified|proved|proven|proof|confirmed)',' '.join(t.get('F',[])+t.get('C',[])),re.I))
        idx.write(json.dumps({'id':a,'name':t['N'][0],'off':off,'claims':[[o[0],o[2],o[1][3]] for o in good],'bad':[o[2] for o in bad],'short':[[o[2],o[1][1:]] for o in sh],'unparsed':un,'mentions_proof':solved})+'\n')
        st['good' if good else 'short' if sh else 'bad' if bad else 'none']+=1; st['solved']+=solved
        st['shift']+=any(o[1][3] for o in good)
        if good:
            sp.write(f"{a}|{off}|{','.join(terms)}|"+';'.join(f"{o[1][0]}:{','.join(map(str,o[1][1]))}"+('@'+','.join(f'{n}={v}' for n,v in o[1][2]) if o[1][2] else '') for o in good)+'\n')
            nm.write(a+'\t'+t['N'][0]+'\n')
    print(st)
