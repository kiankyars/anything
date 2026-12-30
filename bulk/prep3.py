# third set of claims: residue classes ("for n mod 3 = 1"), closed forms with powers, rational generating functions
import json,re,sys,collections,signal,time
class Slow(Exception): pass
def _al(*a): raise Slow
signal.signal(signal.SIGALRM,_al)
from fractions import Fraction as Fr
from math import comb,lcm
S=sys.argv[1]; sys.path.insert(0,S+'/tm')
import importlib.util; sp=importlib.util.spec_from_file_location('prep',S+'/tm/prep.py'); prep=importlib.util.module_from_spec(sp); sp.loader.exec_module(prep)
from slices_rules import R
class Bad(Exception): pass
# exponential polynomials: {lambda: [c0,c1,...]} meaning sum lambda^n * (c0 + c1 n + ...)
def add(a,b,s=1):
    r={k:list(v) for k,v in a.items()}
    for k,v in b.items():
        w=r.setdefault(k,[]); w.extend([Fr(0)]*(len(v)-len(w)))
        for i,c in enumerate(v): w[i]+=s*c
    return clean(r)
def clean(r):
    o={}
    for k,v in r.items():
        while v and v[-1]==0: v=v[:-1]
        if v: o[k]=v
    return o
def mul(a,b):
    r={}
    for k,v in a.items():
        for l,w in b.items():
            z=[Fr(0)]*(len(v)+len(w)-1)
            for i,c in enumerate(v):
                for j,d in enumerate(w): z[i+j]+=c*d
            r=add(r,{k*l:z})
    return r
def const(a):
    if not a: return Fr(0)
    if set(a)=={Fr(1)} and len(a[Fr(1)])==1: return a[Fr(1)][0]
    raise Bad
def parse(s):
    s=s.replace(' ','').replace('**','^'); p=[0]
    def peek(): return s[p[0]] if p[0]<len(s) else ''
    def expr():
        neg=False
        if peek() in '+-' and peek(): neg=peek()=='-'; p[0]+=1
        v=term(); v=add({},v,-1) if neg else v
        while peek() and peek() in '+-': c=peek(); p[0]+=1; v=add(v,term(),1 if c=='+' else -1)
        return v
    def term():
        v=power()
        while peek() and peek() in '*/':
            c=peek(); p[0]+=1; w=power()
            if c=='*': v=mul(v,w)
            else:
                d=const(w)
                if d==0: raise Bad
                v=mul(v,{Fr(1):[1/d]})
        return v
    def power():
        b=atom()
        if peek()=='^':
            p[0]+=1; e=atom() if peek()!='-' else None
            if e is None: raise Bad
            if not e or set(e)<={Fr(1)}:
                q=e.get(Fr(1),[Fr(0)]); 
                if len(q)==1:
                    k=q[0]
                    if k.denominator!=1 or k<0 or k>40: raise Bad
                    r={Fr(1):[Fr(1)]}
                    for _ in range(int(k)): r=mul(r,b)
                    return r
                if len(q)==2:
                    c=const(b)
                    if q[0].denominator!=1 or q[1].denominator!=1 or c==0: raise Bad
                    return {c**int(q[1]):[c**int(q[0])]}
            raise Bad
        return b
    def atom():
        c=peek()
        if c=='(':
            p[0]+=1; v=expr()
            if peek()!=')': raise Bad
            p[0]+=1; return v
        m=re.match(r'\d+',s[p[0]:])
        if m: p[0]+=m.end(); return clean({Fr(1):[Fr(int(m.group()))]})
        m=re.match(r'binomial\(',s[p[0]:]) 
        if m:
            p[0]+=m.end(); u=expr()
            if peek()!=',': raise Bad
            p[0]+=1; k=const(expr())
            if peek()!=')' or k.denominator!=1 or k<0 or k>20: raise Bad
            p[0]+=1; r={Fr(1):[Fr(1)]}
            for i in range(int(k)): r=mul(mul(r,add(u,{Fr(1):[Fr(i)]},-1)),{Fr(1):[Fr(1,i+1)]})
            return r
        if c=='n' and not re.match(r'n[a-z(]',s[p[0]:]): p[0]+=1; return {Fr(1):[Fr(0),Fr(1)]}
        raise Bad
    v=expr()
    if p[0]!=len(s): raise Bad
    return v
def ev(f,n): return sum(l**n*sum(c*n**i for i,c in enumerate(v)) for l,v in f.items())
def polymul(a,b):
    r=[0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        for j,y in enumerate(b): r[i+j]+=x*y
    return r
def closed_claim(f,start,M=1,Rr=0,terms=None,off=1):
    # f holds for n>=start (n = Rr mod M). characteristic polynomial (in descending powers) prod (x^M - lambda^M)^(deg+1)
    ch=[1]
    lam=collections.defaultdict(int)
    for l,v in f.items(): lam[l**M]=max(lam[l**M],0)+0; lam[l**M]+=len(v)
    for l,m in lam.items():
        if l.denominator!=1: raise Bad
        for _ in range(m): ch=polymul(ch,[1]+[0]*(M-1)+[-int(l)])
    o=len(ch)-1
    if o==0: raise Bad
    vals=[]; n=start; need=o//M
    while len(vals)<need:
        if n%M==Rr%M:
            v=ev(f,n)
            if v.denominator!=1: raise Bad
            vals.append((n,int(v)))
        n+=1
    return (start+o,[-c for c in ch[1:]],vals)
def poly_x(s): # polynomial / rational function in x as (num,den) lists ascending
    s=s.replace(' ',''); p=[0]
    def peek(): return s[p[0]] if p[0]<len(s) else ''
    def tr(a):
        while len(a)>1 and a[-1]==0: a=a[:-1]
        return a
    def addp(a,b,g=1):
        n=max(len(a),len(b)); return tr([(a[i] if i<len(a) else 0)+g*(b[i] if i<len(b) else 0) for i in range(n)])
    def fadd(u,v,g=1): return (addp(polymul(u[0],v[1]),polymul(v[0],u[1]),g),tr(polymul(u[1],v[1]))) if u[1]!=v[1] else (addp(u[0],v[0],g),u[1])
    def expr():
        neg=False
        if peek() and peek() in '+-': neg=peek()=='-'; p[0]+=1
        v=term(); v=([-c for c in v[0]],v[1]) if neg else v
        while peek() and peek() in '+-': c=peek(); p[0]+=1; v=fadd(v,term(),1 if c=='+' else -1)
        return v
    def term():
        v=pw()
        while peek() and (peek() in '*/' or peek()=='('):
            c=peek()
            if c!='(' : p[0]+=1
            w=pw(); v=(tr(polymul(v[0],w[0])),tr(polymul(v[1],w[1]))) if c!='/' else (tr(polymul(v[0],w[1])),tr(polymul(v[1],w[0])))
        return v
    def pw():
        b=at()
        if peek()=='^':
            m=re.match(r'\^(\d+)|\^\((\d+)\)',s[p[0]:])
            if not m or int(m.group(1) or m.group(2))>200: raise Bad
            p[0]+=m.end(); r=([1],[1])
            for _ in range(int(m.group(1) or m.group(2))): r=(polymul(r[0],b[0]),polymul(r[1],b[1]))
            return r
        return b
    def at():
        c=peek()
        if c=='(':
            p[0]+=1; v=expr()
            if peek()!=')': raise Bad
            p[0]+=1; return v
        m=re.match(r'\d+',s[p[0]:])
        if m: p[0]+=m.end(); return ([int(m.group())],[1])
        if c=='x': p[0]+=1; return ([0,1],[1])
        raise Bad
    v=expr()
    if p[0]!=len(s): raise Bad
    return v
def gf_claim(txt,off,terms):
    P,Q=poly_x(txt)
    z=0
    while z<len(Q) and Q[z]==0: z+=1
    if z: 
        if any(P[:z]): raise Bad
        P,Q=P[z:],Q[z:]
    if abs(Q[0])!=1:
        from math import gcd; from functools import reduce
        g=reduce(gcd,Q+P); 
        if g>1: P=[c//g for c in P]; Q=[c//g for c in Q]
        if abs(Q[0])!=1: raise Bad
    if Q[0]==-1: P=[-c for c in P]; Q=[-c for c in Q]
    r=len(Q)-1
    if r==0: raise Bad
    # series
    N=max(len(P),1)+r+max(off,0)+4; a=[]
    for n in range(N): a.append((P[n] if n<len(P) else 0)-sum(Q[i]*a[n-i] for i in range(1,min(r,n)+1)))
    T=[int(x) for x in terms]
    for shift in (0,off,off-1): # exponent of x for a(n) is n-shift
        ok=all(a[n-shift]==T[n-off] for n in range(off,min(off+len(T),N+shift)) if 0<=n-shift<N) and off-shift>=0 and not any(a[:off-shift])
        if ok:
            st=max(len(P)-1+shift+1,off+r); need=[(n,a[n-shift]) for n in range(off,st)]
            return (st,[-c for c in Q[1:]],need)
    return 'GFMISMATCH'
if __name__=='__main__':
    out=collections.defaultdict(list); st=collections.Counter(); ex=collections.defaultdict(list)
    def slot(n):
        for a,r in R:
            if re.search(r,n): return a
    for l in open(S+'/oeis/all.jsonl'):
        if 'mpirical' not in l: continue
        A,t=json.loads(l); F=t.get('F',[])+t.get('C',[]); name=t['N'][0]
        if name.startswith('T(') : continue
        terms=''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',').split(',')
        try: off=int(t['O'][0].split(',')[0])
        except: off=1
        cl=[]
        for x in F:
            if not re.search(r'\bEmpirical',x): continue
            y=re.sub(r'\s+-\s+_[^_]+_.*$','',x); y=(y[:y.rfind('[')] if 'Barker' in y and '[' in y else y); y=re.sub(r'\s*\(End\)\s*$','',y)
            if 'n mod 27720' in y: continue
            m=re.search(r'Empirical for n mod (\d+) = (\d+)\s*:\s*a\(n\)\s*=\s*(.*)$',y); M,Rr=1,0; gf=re.search(r'Empirical [gG]\.f\.\s*:?\s*(.*)$',y)
            signal.setitimer(signal.ITIMER_REAL,0.25)
            try:
                if gf:
                    c=gf_claim(re.sub(r'[.;,]\s*$','',gf.group(1).strip()),off,terms)
                    if c=='GFMISMATCH': st['gf mismatch']+=1; ex['gfm'].append(A); continue
                    cl.append(c); st['gf']+=1; continue
                if m: M,Rr,rhs=int(m.group(1)),int(m.group(2)),m.group(3)
                else:
                    m=re.search(r'Empirical\s*(?:formula)?\s*:\s*a\(n\)\s*=\s*(.*)$',y)
                    if not m: continue
                    rhs=m.group(1)
                for part in re.split(r';\s*(?:also\s+)?a\(n\)\s*=\s*',rhs):
                    mm=re.search(r'\s*for\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,]?\s*$',part); start=off
                    if mm: start=int(mm.group(2))+(1 if mm.group(1)=='>' else 0); part=part[:mm.start()]
                    part=re.sub(r'[.;,]\s*$','',part.strip())
                    if 'a(n-' in part: continue
                    if M==1 and prep.parse_poly(part): continue
                    c=closed_claim(parse(part),max(start,off),M,Rr); cl.append(c); st['class' if M>1 else 'closed']+=1
            except Slow: st['slow']+=1; ex['slow'].append((A,y[:140]))
            except (Bad,RecursionError,ZeroDivisionError,OverflowError): st['cannot parse']+=1; ex['bad'].append((A,y[:140]))
            finally: signal.setitimer(signal.ITIMER_REAL,0)
        if cl:
            out[slot(name)].append((A+'.x',name,f"{A}.x|{off}|{','.join(terms)}|"+';'.join(f"{c[0]}:{','.join(map(str,c[1]))}"+('@'+','.join(f'{n}={v}' for n,v in c[2]) if c[2] else '') for c in cl)))
    print(st); import random; random.seed(2); print(*random.sample(ex['bad'],min(10,len(ex['bad']))),sep='\n'); print(ex['gfm'][:10],ex['slow'][:8])
    import os; os.makedirs(S+'/tm/slices3',exist_ok=True)
    for s,v in out.items():
        with open(f'{S}/tm/slices3/{s}.txt','w') as f, open(f'{S}/tm/slices3/{s}.names','w') as g:
            for a,b,c in v: f.write(c+'\n'); g.write(f'{a}\t{b}\n')
        print(s,len(v),end='; ')
