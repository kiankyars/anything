import re
from fractions import Fraction as Fr
FUN={'sqrt','exp','log','ln','sin','cos','tan','sinh','cosh','tanh','atan','arctan','asin','arcsin','asinh','arcsinh','arccosh','atanh','arctanh','acos','arccos',
 'besseli','besselj','bessel_i','bessel_j','hypergeom','hypergeometric','hypergeometricpfq','serreverse','revert','reversion','series_reversion','seriesreversion','sech','csch','sec','csc','cot','coth',
 'erf','int','elliptick','elliptice','binomial','2f1','3f2','1f1','0f1','1f0','4f3','2f0','1f2','diff'}
TOK=re.compile(r'\s*(?:([234501]F[01234])(?=\s*[\(\[])|(\d+\.\d+)|(\d+)|([A-Za-z_][A-Za-z_]*[0-9]*(?:_[A-Za-z0-9]+)*)|(\*\*|\^|[-+*/()\[\]{},;=!\']))')
class PE(Exception): pass
def tokenize(s,names):
    out=[];i=0
    while i<len(s):
        if s[i].isspace(): i+=1; continue
        m=TOK.match(s,i)
        if not m: out.append(('end',s[i],i)); break
        st=m.start(m.lastindex)
        if m.group(1): out.append(('fun',m.group(1).lower(),st))
        elif m.group(2): out.append(('num',Fr(m.group(2)),st))
        elif m.group(3): out.append(('num',Fr(int(m.group(3))),st))
        elif m.group(4):
            w=m.group(4)
            if w in names: out.append(('id',w,st))
            elif w.lower() in FUN: out.append(('fun',w.lower(),st))
            else:
                # split e.g. xc, xC, sqrtx, x2
                j=0; ok=[]
                while j<len(w):
                    for L in range(len(w)-j,0,-1):
                        ww=w[j:j+L]
                        if ww in names: ok.append(('id',ww,st+j)); j+=L; break
                        if ww.lower() in FUN and L>2: ok.append(('fun',ww.lower(),st+j)); j+=L; break
                        if ww.isdigit(): ok.append(('num',Fr(int(ww)),st+j)); j+=L; break
                    else: ok=None; break
                if ok is None:
                    out.append(('end',w,st)); break
                out+=ok
        else:
            o=m.group(5); out.append(('op','^' if o=='**' else o,st))
        i=m.end()
    out.append(('end','',len(s)))
    return out
class P:
    def __init__(s,toks,tight=True): s.t=toks; s.i=0; s.tight=tight; s.funs=set()
    def pk(s): return s.t[s.i]
    def nx(s): s.i+=1; return s.t[s.i-1]
    def op(s,*o): return s.t[s.i][0]=='op' and s.t[s.i][1] in o
    def expr(s):
        if s.op('+'): s.nx(); a=s.term()
        elif s.op('-'): s.nx(); a=('neg',s.term())
        else: a=s.term()
        while s.op('+','-'):
            j=s.i; o=s.nx()[1]
            try:
                if s.op('-'): s.nx(); b=('neg',s.term())
                elif s.op('+'): s.nx(); b=s.term()
                else: b=s.term()
            except PE:
                if s.depth0(j): s.i=j; break
                raise
            a=(o,a,b)
        return a
    def depth0(s,j):
        d=0
        for t in s.t[:j]:
            if t[0]=='op':
                if t[1] in '([{': d+=1
                elif t[1] in ')]}': d-=1
        return d==0
    def startsatom(s):
        k,v,_=s.pk()
        return k in('num','id','fun') or (k=='op' and v in '([{')
    def term(s):
        a=s.imp() if s.tight else s.factor()
        while True:
            if s.op('*','/'):
                j=s.i; o=s.nx()[1]
                try:
                    neg=False
                    if s.op('-'): s.nx(); neg=True
                    b=s.imp() if s.tight else s.factor()
                    if neg: b=('neg',b)
                except PE:
                    if s.depth0(j): s.i=j; break
                    raise
                a=(o,a,b)
            elif not s.tight and s.startsatom():
                a=('*',a,s.factor())
            else: break
        return a
    def imp(s):
        a=s.factor()
        while s.startsatom():
            j=s.i
            try: a=('*',a,s.factor())
            except PE:
                if s.depth0(j): s.i=j; break
                raise
        return a
    def factor(s):
        a=s.atom()
        if s.op('!'): s.nx(); a=('fact',a)
        if s.op('^'):
            s.nx()
            if s.op('-'): s.nx(); return ('^',a,('neg',s.factor()))
            if s.op('+'): s.nx()
            return ('^',a,s.factor())
        return a
    def args(s,close):
        r=[]
        if s.op(close): s.nx(); return r
        while True:
            if s.op('[','{') :
                c={'[':']','{':'}'}[s.nx()[1]]; r.append(('list',s.args(c)))
            else: r.append(s.expr())
            if s.op(',',';'): s.nx(); continue
            if s.op(close): s.nx(); return r
            raise PE('args')
    def atom(s):
        k,v,_=s.pk()
        if k=='num': s.nx(); return ('num',v)
        if k=='op' and v in '([{':
            s.nx(); a=s.expr(); c={'(':')','[':']','{':'}'}[v]
            if not s.op(c): raise PE('close')
            s.nx(); return a
        if k=='id':
            s.nx()
            if v in s.fnames:
                primes=0
                while s.op("'"): s.nx(); primes+=1
                if s.op('('):
                    s.nx(); a=s.args(')'); return ('ap',v,a) if not primes else ('dap',v,a,primes)
                if primes: raise PE('prime')
                return ('ap',v,None)
            return ('sym',v)
        if k=='fun':
            s.nx(); s.funs.add(v)
            if s.op('^'):          # sin^2(x), log(1-x)^2 handled in factor
                s.nx(); e=s.atom()
                if s.op('('): s.nx(); return ('^',('fn',v,s.args(')')),e)
                raise PE('fnpow')
            if s.op('(','['):
                o=s.nx()[1]; return ('fn',v,s.args(')' if o=='(' else ']'))
            if s.startsatom(): return ('fn',v,[s.factor()])
            raise PE('fn')
        raise PE('atom')
def parse_prefix(txt,names,fnames,tight=True,full=False):
    """parse the longest sensible prefix of txt; returns (ast, position after it)"""
    tk=tokenize(txt,set(names)|set(fnames)); p=P(tk,tight); p.fnames=set(fnames)
    a=p.expr()
    pos=p.pk()[2]
    return a,pos,p
