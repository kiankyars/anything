import re
from alg import *
def clean(x):
    x=re.sub(r'\(End\)','',x); x=re.sub(r'\s*-?\s*\[[^\]]*(?:orrect|range)[^\]]*(?:\]|$)','',x); x=re.sub(r'\s+-\s+_[^_]+_.*$','',x); x=re.sub(r'\s*\[_[^_]+_.*?\]\s*$','',x)
    x=re.sub(r'^\s*(?:Empirical|Conjectured|Conjectures|Conjecture)(?: from _[^_]+_[^:]*)?\s*:?\s*','',x,flags=re.I)
    x=re.sub(r'\(Start\)','',x); x=re.sub(r'\s*\(conjectured\)\.?','',x); x=re.sub(r'\s*,?\s*conjectured\.?\s*$','',x)
    x=re.sub(r'^\s*From _[^_]+_[^:]*:\s*$','',x); x=re.sub(r'^\s*(?:Conjectures?|Empirical)\s*:?\s*','',x)
    return x.strip()
def parse_cond(c):
    """-> (start or None, parity or None) ; raises ValueError"""
    s=c.strip().rstrip('.').strip(); st=None; par=None
    for part in re.split(r'\s+and\s+|,\s*',s):
        q=part.strip().replace('all ','')
        if not q: continue
        m=re.fullmatch(r'n\s*(>=|>|=>)\s*(-?\d+)',q)
        if m: st=int(m.group(2))+(1 if m.group(1)=='>' else 0); continue
        m=re.fullmatch(r'(?:n\s+)?(?:is\s+)?(even|odd)(?:\s+n)?',q)
        if m: par=0 if m.group(1)=='even' else 1; continue
        m=re.fullmatch(r'(even|odd)\s+n\s*(>=|>)\s*(-?\d+)',q) 
        if m: par=0 if m.group(1)=='even' else 1; st=int(m.group(3))+(1 if m.group(2)=='>' else 0); continue
        m=re.fullmatch(r'n\s*(>=|>)\s*(-?\d+)\s+(even|odd)',q)
        if m: par=0 if m.group(3)=='even' else 1; st=int(m.group(2))+(1 if m.group(1)=='>' else 0); continue
        raise ValueError('cond '+q)
    return st,par
def split_cond(rhs):
    m=re.search(r'\s*[,;]?\s+(?:for|if|when)\s+(.*)$',rhs)
    if m: return rhs[:m.start()].strip(),parse_cond(m.group(1))
    m=re.search(r',\s*(n\s*(?:>=|>)\s*\d+)\s*\.?\s*$',rhs)
    if m: return rhs[:m.start()].strip(),parse_cond(m.group(1))
    return rhs.strip(),(None,None)
recrx=re.compile(r'([+-]?)\(?(?:(\d+)\)?\*?)?a\(n-(\d+)\)')
def parse_claims(line):
    x=clean(line)
    parts=re.split(r';\s*(?=a\(n\)\s*=)',x)
    if len(parts)>1:
        r=[]
        for p in parts: r+=parse1(p)
        return r
    return parse1(x)
def parse1(line):
    """list of (kind,data,start,parity) or ('?',reason)"""
    x=clean(line)
    if not x: return []
    x=re.sub(r'\s*,?\s*where\s+[iI]\s*(?:=|is)\s*(?:sqrt\(-1\)|the imaginary unit).*$','',x)
    m=re.match(r'^[Gg]\.f\.\s*:?\s*(.*)$',x)
    if m:
        b=re.sub(r'\s+for\s+.*$','',m.group(1).strip()); b=b.rstrip('.').strip(); b=re.sub(r'^[A-Z]\(x\)\s*=\s*','',b)
        try: return [('gf',parse_gf(b),None,None)]
        except Exception as e: return [('?','gf: '+str(e))]
    m=re.match(r'^a\(n\)\s*=\s*(.*)$',x)
    if not m: return [('?','form')]
    out=[]
    # chained equalities / several alternatives are treated separately
    try: rhs,(st,par)=split_cond(m.group(1).strip().rstrip('.').strip())
    except ValueError as e: return [('?',str(e))]
    rhs=rhs.rstrip('.').strip()
    for r in [q for q in re.split(r'(?<![<>=])\s*=\s*',rhs) if not re.search(r'A\d{6}',q)]:
        s=r.replace(' ','')
        if 'a(' in s:
            pos=0; c={}; ok=True; const=0
            while pos<len(s):
                mm=recrx.match(s,pos)
                if mm and (pos==0 or mm.group(1)):
                    v=int(mm.group(2)) if mm.group(2) else 1; k=int(mm.group(3)); c[k]=c.get(k,0)+(-v if mm.group(1)=='-' else v); pos=mm.end(); continue
                mm=re.compile(r'([+-])(\d+)(?=$|[+-])').match(s,pos)
                if mm: const+=int(mm.group(1)+mm.group(2)); pos=mm.end(); continue
                ok=False; break
            out.append(('rec',(c,const),st,par) if ok and c else ('?','rec syntax '+s[pos:pos+20]))
        else:
            try:
                if 'floor(n/2)' in s:
                    sub=[('closed',parse_closed(s.replace('floor(n/2)','(n/2)' if q==0 else '((n-1)/2)')),st,q) for q in ((0,1) if par is None else (par,))]
                    out.append(('multi',sub,st,par))
                else: out.append(('closed',parse_closed(r),st,par))
            except Exception as e: out.append(('?','closed: '+str(e)))
    return out
def check(claim,N,D,off,degb):
    """N/D exact generating function sum_{n>=off} a(n) z^n, D[0]=1. returns (status,note)"""
    kind,data,st,par=claim
    if kind=='multi':
        for q in data:
            r=check(q,N,D,off,degb)
            if r[0]!='PROVED': return r
        return 'PROVED',''
    if kind=='gf':
        if not data.d or data.d[0]==0: return 'FALSE','not a power series'
        if pmul(N,data.d)==pmul(data.n,D): return 'PROVED',''
        M=len(N)+len(D)+len(data.n)+len(data.d)+5; a=series(N,D,M); b=series(data.n,data.d,M); k=next(i for i in range(M) if a[i]!=b[i]); return 'FALSE',f'first difference at n={k}: true {a[k]}, formula {b[k]}'
    if kind=='rec':
        c,const=data; r=max(c); s=st if st is not None else off+r
        Dc=[1]+[-c.get(k,0) for k in range(1,r+1)]
        num=pmul(N,Dc); den=D
        if const: # a - sum = const for n>=s : subtract const*z^s/(1-z)
            num=padd(pmul(num,[1,-1]),pmul([0]*s+[const],D),-1); den=pmul(D,[1,-1])
        if s<off+r: return 'FALSE',f'range starts at n={s} but needs a({s-r})'
        q=pdivmod_low(num,den)
        if par is None:
            if q is not None and len(q)-1<=s-1: return 'PROVED',''
            if q is not None:
                a=series(num,den,len(q)+2); bad=[n for n in range(s,len(q)) if a[n]!=0]; return 'FALSE',f'fails exactly at n={bad}; true for n>{len(q)-1}'
            a=series(num,den,len(num)+len(den)+s+5); return 'FALSE',f'fails first at n={next(n for n in range(s,len(a)) if a[n]!=0)}'
        return '?','parity recurrence'
    if kind=='closed':
        s=max(st if st is not None else off,off); T=(len(D)-1)+data.order(); hi=max(degb,len(D)-1,s)+2*T+4
        a=series(N,D,hi+1)
        for n in range(s,hi+1):
            if par is not None and n%2!=par: continue
            v=data.ev(n).rat()
            if v is None or v!=a[n]: return 'FALSE',f'first failure at n={n}: true {a[n]}, formula {v if v is not None else "irrational"}'
        return 'PROVED',''
    return '?',''
