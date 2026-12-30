import re
from fractions import Fraction as Fr
from flint import fmpq_poly, fmpq, fmpz_poly
from parse import *
from core import *
class LF:   # linear form: dict shift k -> fmpq_poly in n  (coefficient of a(n-k)); key None: inhomogeneous polynomial
    pass
def F(q): q=Fr(q); return fmpq(q.numerator,q.denominator)
def evl(ast):
    t=ast[0]
    if t=='num': return {None:fmpq_poly([F(ast[1])])}
    if t=='sym' and ast[1]=='n': return {None:fmpq_poly([0,1])}
    if t=='neg': return {k:-v for k,v in evl(ast[1]).items()}
    if t in('+','-'):
        a,b=evl(ast[1]),evl(ast[2]); r=dict(a)
        for k,v in b.items(): r[k]=(r[k] if k in r else fmpq_poly([0]))+(v if t=='+' else -v)
        return r
    if t=='*':
        a,b=evl(ast[1]),evl(ast[2])
        if set(b)<={None}: a,b=b,a
        if not set(a)<={None}: raise PE('nonlinear')
        c=a.get(None,fmpq_poly([0])); return {k:v*c for k,v in b.items()}
    if t=='/':
        a,b=evl(ast[1]),evl(ast[2])
        if not set(b)<={None} or b[None].degree()>0: raise PE('div')
        return {k:v*(1/b[None][0]) for k,v in a.items()}
    if t=='^':
        a,b=evl(ast[1]),evl(ast[2])
        if not set(a)<={None} or not set(b)<={None} or b[None].degree()>0: raise PE('pow')
        e=b[None][0]
        if e.q!=1 or e<0: raise PE('pow')
        return {None:a[None]**int(e.p)}
    if t=='ap' and ast[1]=='a':
        x=evl(ast[2][0])[None]
        if x.degree()!=1 or x[1]!=1 or x[0].q!=1: raise PE('shift')
        return {-int(x[0].p):fmpq_poly([1])}
    raise PE('rec '+str(ast[0]))
def parse_rec(txt):
    """returns list of (dict k->poly) meaning sum p_k(n) a(n-k) = 0, inhomogeneous part under None; and the matched text"""
    s=txt
    s=re.split(r'\s-\s*_|\[_|\. - |\s_R\. J|\[From|\[_',s)[0]
    m=re.search(r'(?=[-+(\d]|a\()',s)
    # find first position where an equation parses
    best=None
    for m in re.finditer(r'(?:(?<=[\s:,])|^)(?=[-+(\[\dna])',s):
        i=m.start()
        try:
            a,pos,p=parse_prefix(s[i:],['n'],['a'])
        except Exception: continue
        rest=s[i:][pos:]
        if not rest.startswith('='): continue
        try:
            b,pos2,p2=parse_prefix(rest[1:],['n'],['a'])
            r=evl(('-',a,b))
        except Exception as e: continue
        r={k:v for k,v in r.items() if v!=0}
        ks=[k for k in r if k is not None]
        if len(ks)<1: continue
        if len(ks)<2 and None not in r: continue
        return r,s[i:i+pos+1+pos2].strip()
    return None
def falling(p):
    """coefficients of p in the falling-factorial basis"""
    r=[]; k=0; q=p
    while q!=0:
        c=q(fmpq(k)); r.append(c)
        q=(q-fmpq_poly([c]))
        q=q//fmpq_poly([-k,1]) if q!=0 else q
        k+=1
    return r
def toEl(p,sh=0):
    """fmpq_poly in x -> El, times x^sh"""
    if p==0: return ezero()
    n=fmpz_poly([int(c) for c in p.numer().coeffs()]); d=int(p.denom())
    if sh>=0: return El(0,mk(n*fmpz_poly([0]*sh+[1]),fmpz_poly([d])))
    return El(0,mk(n,fmpz_poly([0]*(-sh)+[d])))
def inhom(p,shift,egf):
    raise Fail('inhomogeneous')
def apply_ogf(rec,y):
    """y: Tr with y=sum a(n) x^n. returns Tr = sum_n x^n sum_k p_k(n)a(n-k) and the operator coefficients"""
    # sum_k x^k p_k(theta+k) = sum_j C_j(x) x^j D^j
    C={}
    for k,p in rec.items():
        if k is None: continue
        q=p(fmpq_poly([k,1]))
        for j,c in enumerate(falling(q)):
            if c!=0: C.setdefault(j,{}); C[j][k+j]=C[j].get(k+j,fmpq(0))+c
    return lin(C,y)
def lin(C,y):
    r=Tr({}); d=y; J=max(C)
    for j in range(J+1):
        if j in C:
            lo=min(min(C[j]),0); co=[fmpq(0)]*(max(C[j])-lo+1)
            for e,c in C[j].items(): co[e-lo]=c
            r=r+d*tr(toEl(fmpq_poly(co),lo))
        if j<J: d=d.der()
    return r
def apply_egf(rec,y):
    """y=sum a(n) x^n/n!. returns sum_m x^m/m! * sum_k p_k(m+K) a(m+K-k), K"""
    K=max(k for k in rec if k is not None); C={}
    for k,p in rec.items():
        if k is None: continue
        q=p(fmpq_poly([K,1]))
        for j,c in enumerate(falling(q)):
            if c!=0:
                i=j+K-k; C.setdefault(i,{}); C[i][j]=C[i].get(j,fmpq(0))+c
    return lin(C,y),K
def is_poly(r):
    """r in Tr: Laurent polynomial? returns dict exponent->fmpq or None"""
    if not r.d: return {}
    if set(r.d)!={()}: return None
    e=r.d[()].low()
    if e.l!=0: return None
    n,d=e.c.n,e.c.d
    k=0
    while d[k]==0: k+=1
    if d.degree()!=k: return None
    return {i-k:fmpq(int(c),int(d[k])) for i,c in enumerate(n.coeffs()) if c!=0}
