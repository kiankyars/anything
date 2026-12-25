# Exact creative telescoping for sums of proper hypergeometric terms (see METHOD.md)
import sys, re, math, json, random
from fractions import Fraction as Fr
from flint import fmpq_poly as QP, fmpz_poly as ZP, fmpq, fmpz, nmod_mat, nmod
def q(x): return fmpq(x.numerator,x.denominator) if isinstance(x,Fr) else fmpq(x)
def lin(a,c): return QP([q(c),q(a)])
ONE=QP([1]); ZERO=QP([0])
class Fail(Exception): pass
# ---------- bivariate polys: list (power of k) of QP in n
def btrim(p):
    while p and p[-1]==0: p.pop()
    return p
def badd(p,r):
    m=max(len(p),len(r)); return btrim([(p[i] if i<len(p) else ZERO)+(r[i] if i<len(r) else ZERO) for i in range(m)])
def bmul(p,r):
    if not p or not r: return []
    o=[ZERO]*(len(p)+len(r)-1)
    for i,x in enumerate(p):
        if x==0: continue
        for j,y in enumerate(r): o[i+j]=o[i+j]+x*y
    return btrim(o)
def bscal(p,s): return btrim([x*s for x in p])
def bfac(a,b,c): return btrim([lin(a,c),QP([q(b)])])   # a n + b k + c
def bshn(p,i): 
    s=lin(1,-i); return [x(s) for x in p]
def bshk(p,d):   # k -> k+d , d int
    o=[]
    for x in reversed(p): o=badd(bmul(o,[QP([d]),ONE]),[x])
    return o
def btaylor(p,K): # p(n,K(n)+e) as list in e
    o=[]
    for x in reversed(p): o=badd(bmul(o,[K,ONE]),[x])
    return o
# ---------- parser
TOK=re.compile(r'\s*(?:((?:Sum|sum)_?\s?\{\s*([a-z])\s*=\s*)|(\d+)|([A-Za-z_][A-Za-z_0-9]*)|(\.\.\.?)|(>=|<=|==|[-+*/^!(),{}\[\]=|]))')
def tokenize(s):
    i=0; out=[]
    while i<len(s):
        m=TOK.match(s,i)
        if not m or m.end()==i:
            break
        if m.group(1): out.append(('SUM',m.group(2),i))
        elif m.group(3): out.append(('num',int(m.group(3)),i))
        elif m.group(4): out.append(('id',m.group(4),i))
        elif m.group(5): out.append(('op','..',i))
        else: out.append(('op',m.group(6),i))
        i=m.end()
    out.append(('end',None,i))
    return out
FUN={'binomial':'bin','C':'bin','binom':'bin','Binomial':'bin','floor':'floor','Catalan':'cat','factorial':'fact','A000108':'cat','A000984':'cb','ceiling':'ceil','sum':'psum','a':'a','P':'perm','Cat':'cat','CatalanNumber':'cat','A001045':'jac','J':'jac','hypergeom':'hyp','Hypergeometric2F1':'hyp0','Floor':'floor','Sum':'msum','A001700':'odb','Factorial':'fact'}
class P:
    def __init__(s,str_,mode=0): s.s=str_; s.t=tokenize(str_); s.i=0; s.mode=mode
    def pk(s): return s.t[s.i]
    def nx(s): s.i+=1; return s.t[s.i-1]
    def isop(s,o): return s.pk()[0]=='op' and s.pk()[1]==o
    def exp(s,o):
        if not s.isop(o): raise Fail('expected '+o)
        s.i+=1
    def add(s):
        neg=False
        if s.isop('-'): s.i+=1; neg=True
        elif s.isop('+'): s.i+=1
        x=s.mul(); x=('neg',x) if neg else x
        while s.isop('+') or s.isop('-'):
            save=s.i; o=s.nx()[1]
            try: y=s.mul()
            except Fail:
                s.i=save; break
            x=('add',x,y) if o=='+' else ('add',x,('neg',y))
        return x
    def starts(s):
        k=s.pk()
        if k[0]=='num' or k[0]=='SUM': return True
        if k[0]=='id': return k[1] in FUN or (len(k[1])==1 and k[1] in 'nkjimrsltpqh')
        return k[0]=='op' and k[1] in '(['
    def mul(s):
        x=s.unary()
        while True:
            if s.isop('*') or s.isop('/'):
                save=s.i; o=s.nx()[1]
                try: y=s.unary()
                except Fail:
                    s.i=save; break
                x=('mul',x,y) if o=='*' else ('div',x,y)
            elif s.starts() and not (s.pk()[0]=='num'):
                save=s.i
                try: y=s.unary()
                except Fail: s.i=save; break
                x=('mul',x,y)
            else: break
        return x
    def unary(s):
        if s.isop('-'): s.i+=1; return ('neg',s.unary())
        if s.isop('+'): s.i+=1; return s.unary()
        x=s.post()
        if s.isop('^'):
            s.i+=1
            y=s.unary()
            x=('pow',x,y)
        return x
    def post(s):
        x=s.atom()
        while s.isop('!'):
            s.i+=1
            if s.isop('!'): s.i+=1; x=('dfact',x)
            else: x=('fact',x)
        return x
    def atom(s):
        k=s.nx()
        if k[0]=='num': return ('num',Fr(k[1]))
        if k[0]=='op' and k[1]=='(':
            x=s.add(); s.exp(')'); return x
        if k[0]=='op' and k[1]=='[':
            x=s.add(); s.exp(']'); return ('floor',x)
        if k[0]=='SUM':
            lo=s.add(); s.exp('..')
            if s.pk()[0]=='id' and s.pk()[1] in('infinity','oo','inf'): raise Fail('infinite')
            hi=s.add()
            if s.isop(','):
                s.i+=1; body=s.add(); s.exp('}'); return ('sum',k[1],lo,hi,body)
            s.exp('}')
            if s.isop(','): s.i+=1
            body=s.add() if s.mode else s.mul()
            return ('sum',k[1],lo,hi,body)
        if k[0]=='id':
            f=FUN.get(k[1])
            if f=='msum' and s.isop('['):
                s.i+=1; b=s.add(); s.exp(','); s.exp('{'); v=s.nx(); s.exp(','); lo=s.add(); s.exp(','); hi=s.add(); s.exp('}'); s.exp(']'); return ('sum',v[1],lo,hi,b)
            if f and f!='msum' and s.isop('['):
                j=s.i; d=0
                while True:
                    tk=s.t[j]
                    if tk[0]=='end': raise Fail('bracket')
                    if tk[0]=='op' and tk[1]=='[': d+=1
                    if tk[0]=='op' and tk[1]==']':
                        d-=1
                        if d==0: break
                    j+=1
                s.t[s.i]=('op','(',s.t[s.i][2]); s.t[j]=('op',')',s.t[j][2])
            if f=='msum': f='psum'
            if f and s.isop('('):
                s.i+=1
                if f=='hyp':
                    def lst():
                        s.exp('['); L=[]
                        while not s.isop(']'):
                            L.append(s.add())
                            if s.isop(','): s.i+=1
                        s.exp(']'); return L
                    A=lst(); s.exp(','); B=lst(); s.exp(','); z=s.add(); s.exp(')'); return hypast(A,B,z)
                if f=='psum':
                    sv=s.i
                    try:
                        b=s.add(); s.exp(','); v=s.nx(); s.exp('='); lo=s.add(); s.exp('..'); hi=s.add(); s.exp(')')
                        if v[0]!='id': raise Fail('psum')
                        return ('sum',v[1],lo,hi,b)
                    except Fail: s.i=sv
                    v=s.nx()
                    if v[0]!='id': raise Fail('psum')
                    s.exp('='); lo=s.add()
                    if s.isop('..'): s.i+=1
                    else: s.exp(',')
                    hi=s.add(); s.exp(','); b=s.add(); s.exp(')')
                    return ('sum',v[1],lo,hi,b)
                x=s.add()
                if f=='bin' and k[1]=='C' and s.isop(')'):
                    s.i+=1; return ('div',('bin',('mul',('num',Fr(2)),x),x),('add',x,('num',Fr(1))))
                if f=='perm':
                    s.exp(','); y=s.add(); s.exp(')'); return ('div',('fact',x),('fact',('add',x,('neg',y))))
                if f=='bin':
                    s.exp(','); y=s.add(); s.exp(')'); return ('bin',x,y)
                s.exp(')')
                if f=='cat': return ('div',('bin',('mul',('num',Fr(2)),x),x),('add',x,('num',Fr(1))))
                if f=='odb': return ('bin',('add',('mul',('num',Fr(2)),x),('num',Fr(1))),x)
                if f=='jac': return ('div',('add',('pow',('num',Fr(2)),x),('neg',('pow',('num',Fr(-1)),x))),('num',Fr(3)))
                if f=='cb': return ('bin',('mul',('num',Fr(2)),x),x)
                return (f,x)
            if len(k[1])==1 and k[1] in 'nkjimrsltpqhx': return ('var',k[1])
        raise Fail('atom %r'%(k,))
def num_(x): return ('num',Fr(x))
def hypast(A,B,z):
    K=('var','k'); body=('pow',z,K); N=None
    def poch(x):
        l=aslin(x,None); M=lambda a,c:('add',('mul',num_(a),('var','n')),num_(c))
        if l[0].denominator!=1: raise Fail('hyp slope')
        if l[2].denominator==1:
            if l[0]>0 or (l[0]==0 and l[2]>=1): return ('div',('fact',('add',M(l[0],l[2]-1),K)),('fact',M(l[0],l[2]-1))),None
            return ('div',('mul',('pow',num_(-1),K),('fact',M(-l[0],-l[2]))),('fact',('add',M(-l[0],-l[2]),('neg',K)))),(-l[0],-l[2])
        if l[2].denominator==2:
            g=lambda m:('div',('fact',('mul',num_(2),m)),('mul',('pow',num_(4),m),('fact',m)))
            if l[0]>0 or (l[0]==0 and l[2]>0):
                m=M(l[0],l[2]-Fr(1,2)); return ('div',g(('add',m,K)),g(m)),None
            m=M(-l[0],Fr(1,2)-l[2]); return ('div',('mul',('pow',num_(-1),K),g(m)),g(('add',m,('neg',K)))),None
        raise Fail('hyp param')
    ends=[]
    for a in A:
        p,n=poch(a); body=('mul',body,p)
        if n: ends.append(n)
    for b in B:
        p,n=poch(b); body=('div',body,p)
        if n: raise Fail('hyp lower param')
    if not ends: raise Fail('hyp nonterminating')
    ends.sort(); N=ends[0]
    return ('sum','k',num_(0),('add',('mul',num_(N[0]),('var','n')),num_(N[1])),('div',body,('fact',K)))
# ---------- numeric evaluation straight from the definition
def binom(u,v):
    if v.denominator!=1: raise Fail('binom nonint')
    v=int(v)
    if v<0: return Fr(0)
    if u.denominator==1 and u>=0: return Fr(math.comb(int(u),v))
    r=Fr(1)
    for i in range(v): r=r*(u-i)/(i+1)
    return r
def ev(t,e):
    k=t[0]
    if k=='num': return t[1]
    if k=='var':
        if t[1] not in e: raise Fail('var '+t[1])
        return e[t[1]]
    if k=='neg': return -ev(t[1],e)
    if k=='add': return ev(t[1],e)+ev(t[2],e)
    if k=='mul':
        x=ev(t[1],e)
        return x*ev(t[2],e)
    if k=='div':
        d=ev(t[2],e)
        if d==0: raise Fail('div0')
        return ev(t[1],e)/d
    if k=='pow':
        x=ev(t[1],e); y=ev(t[2],e)
        if y.denominator!=1: raise Fail('pow')
        if x==0 and y<0: raise Fail('0^-')
        if abs(y)>20000: raise Fail('big')
        return x**int(y)
    if k=='fact':
        x=ev(t[1],e)
        if x.denominator!=1 or x<0: raise Fail('fact')
        return Fr(math.factorial(int(x)))
    if k=='dfact':
        x=ev(t[1],e)
        if x.denominator!=1 or x<-1: raise Fail('dfact')
        r=1; x=int(x)
        while x>1: r*=x; x-=2
        return Fr(r)
    if k=='bin': return binom(ev(t[1],e),ev(t[2],e))
    if k=='floor': return Fr(math.floor(ev(t[1],e)))
    if k=='ceil': return Fr(math.ceil(ev(t[1],e)))
    if k=='sum':
        lo=ev(t[2],e); hi=ev(t[3],e)
        lo=math.ceil(lo); 
        s=Fr(0); e2=dict(e)
        for i in range(lo,math.floor(hi)+1):
            e2[t[1]]=Fr(i); s+=ev(t[4],e2)
        return s
    raise Fail('ev '+k)
# ---------- hypergeometric terms in n,k
class HT:
    __slots__=('p','rd','f','w')
    def __init__(s,p=None,rd=None,f=None,w=None):
        s.p=p if p is not None else [ONE]; s.rd=rd if rd is not None else ONE; s.f=f or {}; s.w=w or {}
def dadd(d,e,s=1):
    o=dict(d)
    for k,v in e.items():
        o[k]=o.get(k,0)+s*v
        if o[k]==0: del o[k]
    return o
def wadd(d,e,s=1):
    o=dict(d)
    for k,v in e.items():
        x=o.get(k,(0,0,0)); y=tuple(a+s*b for a,b in zip(x,v))
        if any(y): o[k]=y
        elif k in o: del o[k]
    return o
def hmul(x,y): return HT(bmul(x.p,y.p),x.rd*y.rd,dadd(x.f,y.f),wadd(x.w,y.w))
def aslin(t,kv,env=None):
    """AST -> linear form (a,b,c) Fractions, or Fail"""
    k=t[0]
    if k=='num': return (Fr(0),Fr(0),t[1])
    if k=='var':
        if t[1]=='n': return (Fr(1),Fr(0),Fr(0))
        if t[1]==kv: return (Fr(0),Fr(1),Fr(0))
        raise Fail('var '+t[1])
    if k=='neg': return tuple(-x for x in aslin(t[1],kv))
    if k=='add': return tuple(x+y for x,y in zip(aslin(t[1],kv),aslin(t[2],kv)))
    if k=='mul':
        x=aslin(t[1],kv); y=aslin(t[2],kv)
        if x[0]==x[1]==0: return tuple(x[2]*u for u in y)
        if y[0]==y[1]==0: return tuple(y[2]*u for u in x)
        raise Fail('nonlin')
    if k=='div':
        x=aslin(t[1],kv); y=aslin(t[2],kv)
        if y[0]==y[1]==0 and y[2]!=0: return tuple(u/y[2] for u in x)
        raise Fail('nonlin')
    if k=='pow':
        x=aslin(t[1],kv); y=aslin(t[2],kv)
        if x[:2]==(0,0) and y[:2]==(0,0) and y[2].denominator==1: return (Fr(0),Fr(0),x[2]**int(y[2]))
        if y==(0,0,1): return x
    raise Fail('nonlin')
def ilin(l):
    if any(x.denominator!=1 for x in l): raise Fail('nonint form')
    return tuple(int(x) for x in l)
def facterm(l,e): return HT(f={l:e})
class Ctx:
    def __init__(s): s.cons=[]   # (linear form, min value) that must hold on the summation range
def conv(t,kv,cx):
    """AST -> list of (range or None, HT)"""
    k=t[0]
    if k=='num': return [(None,HT([QP([q(t[1])])]))] if t[1]!=0 else []
    if k=='var':
        l=aslin(t,kv); return [(None,HT(bfac(*l)))]
    if k=='neg': return [(r,HT(bscal(h.p,-1),h.rd,h.f,h.w)) for r,h in conv(t[1],kv,cx)]
    if k=='add': return conv(t[1],kv,cx)+conv(t[2],kv,cx)
    if k=='mul': return mulL(conv(t[1],kv,cx),conv(t[2],kv,cx))
    if k=='div': return mulL(conv(t[1],kv,cx),[(None,inv(t[2],kv,cx))])
    if k=='pow':
        b=None
        try: b=aslin(t[1],kv)
        except Fail: pass
        try: e=ilin(aslin(t[2],kv))
        except Fail: raise Fail('pow exp')
        if e[:2]==(0,0):
            if e[2]>=0:
                r=[(None,HT())]; x=conv(t[1],kv,cx)
                for _ in range(e[2]): r=mulL(r,x)
                return r
            x=inv(t[1],kv,cx); r=[(None,HT())]
            for _ in range(-e[2]): r=mulL(r,[(None,x)])
            return r
        if b==(0,0,0) and e[1]==0 and e[0]>0:
            cx.cons.append((e,1)); return []
        if b is None or b[0]!=0 or b[1]!=0 or b[2]==0: raise Fail('pow base')
        return [(None,HT(w=normw(b[2],e)))]
    if k=='fact':
        l=ilin(aslin(t[1],kv)); cx.cons.append((l,0)); return [(None,facterm(l,1))]
    if k=='dfact':
        l=ilin(aslin(t[1],kv)); cx.cons.append((l,-1))
        if l[0]%2 or l[1]%2: raise Fail('nonint form dfact')
        if l[2]%2==0:
            b=tuple(x//2 for x in l); return [(None,HT(f={b:1},w={Fr(2):b}))]
        b=((l[0])//2,l[1]//2,(l[2]+1)//2); return [(None,HT(f=dadd({(2*b[0],2*b[1],2*b[2]):1},{b:1},-1),w={Fr(2):tuple(-x for x in b)}))]
    if k=='bin':
        u=ilin(aslin(t[1],kv)); v=ilin(aslin(t[2],kv)); d=tuple(a-b for a,b in zip(u,v))
        cx.cons.append((u,0))
        f={}
        f=dadd(f,{u:1}); f=dadd(f,{v:1},-1); f=dadd(f,{d:1},-1)
        return [(None,HT(f=f))]
    if k=='sum':
        if kv: raise Fail('nested')
        c2=Ctx(); L=conv(t[4],t[1],c2)
        if any(r for r,_ in L): raise Fail('nested')
        lo=t[2]
        lo=ilin(aslin(lo,None))
        hi=t[3]
        if hi[0]=='floor':
            h=aslin(hi[1],None)
        else:
            h=aslin(hi,None)
        return [((lo,h,tuple(c2.cons)),x) for _,x in L]
    raise Fail('conv '+k)
def normw(b,e):
    # split base into sign and primes-free pieces: keep as -1 and |b|
    w={}
    if b<0: w=wadd(w,{Fr(-1):e})
    if abs(b)!=1: w=wadd(w,{abs(b):e})
    return w
def mulL(A,B):
    o=[]
    for r,x in A:
        for s,y in B:
            if r and s: raise Fail('product of sums')
            o.append((r or s,hmul(x,y)))
    return o
def inv(t,kv,cx):
    k=t[0]
    if k=='mul': return hmul(inv(t[1],kv,cx),inv(t[2],kv,cx))
    if k=='neg':
        h=inv(t[1],kv,cx); return HT(bscal(h.p,-1),h.rd,h.f,h.w)
    if k=='pow':
        try: e=ilin(aslin(t[2],kv))
        except Fail: raise Fail('inv pow')
        if e[:2]==(0,0) and e[2]>=0:
            x=inv(t[1],kv,cx); r=HT()
            for _ in range(e[2]): r=hmul(r,x)
            return r
        b=aslin(t[1],kv)
        if b[0]!=0 or b[1]!=0 or b[2]==0: raise Fail('inv pow base')
        return HT(w=normw(b[2],tuple(-x for x in e)))
    try: l=aslin(t,kv)
    except Fail: l=None
    if l is not None:
        if l[1]==0:
            if l[0]==0 and l[2]==0: raise Fail('1/0')
            return HT([ONE],lin(l[0],l[2]))
        g=math.lcm(*[x.denominator for x in l]); m=[int(x*g) for x in l]; d=math.gcd(m[0],m[1]); 
        d=math.gcd(d,m[2]) 
        m=[x//d for x in m]; sc=Fr(g,d)
        s=1
        if m[1]<0 and m[0]<=0: m=[-x for x in m]; s=-1
        m=tuple(m); cx.cons.append((m,1))
        return HT([QP([q(sc*s)])],ONE,{(m[0],m[1],m[2]-1):1,m:-1})
    if k in('fact','bin','dfact'):
        x=conv(t,kv,cx)[0][1]
        if k=='bin':
            u=ilin(aslin(t[1],kv)); v=ilin(aslin(t[2],kv)); cx.cons.append((v,0)); cx.cons.append((tuple(a-b for a,b in zip(u,v)),0))
        return HT([ONE],ONE,{a:-b for a,b in x.f.items()})
    # polynomial in n only
    L=conv(t,kv,cx)
    if any(r for r,_ in L) : raise Fail('inv sum')
    s=[]
    for _,h in L:
        if h.f or h.w or h.rd!=1: raise Fail('inv expr')
        s=badd(s,h.p)
    if len(s)==1: return HT([ONE],s[0])
    raise Fail('inv poly')
def normf(h):
    """cancel (x+j)!/x! into polynomials"""
    f=dict(h.f); p=h.p
    ch=True
    while ch:
        ch=False
        for a in list(f):
            if f.get(a,0)<=0: continue
            for b in list(f):
                if f.get(b,0)>=0 or a[:2]!=b[:2] or a[2]<b[2]: continue
                if a[2]-b[2]>12: continue
                m=min(f[a],-f[b])
                for _ in range(m):
                    for s in range(b[2]+1,a[2]+1): p=bmul(p,bfac(a[0],a[1],s))
                f[a]-=m; f[b]+=m
                if f[a]==0: del f[a]
                if f[b]==0: del f[b]
                ch=True; break
            if ch: break
    return HT(p,h.rd,f,h.w)
