# Reads the OEIS snapshot, parses "Empirical" formulas exactly, writes specs.txt for tm.hpp and an index.
# usage: prep.py SCRATCH
import json,sys,re,collections
from fractions import Fraction
from math import comb
S=sys.argv[1]
num=r'(?:\(?\s*\d+(?:\s*/\s*\d+)?\s*\)?)'
def parse_rec(rhs):
    """14*a(n-1) -85*a(n-2) + a(n-9)  -> {1:14,2:-85,9:1} or None"""
    s=rhs.replace(' ',''); pos=0; out=collections.defaultdict(int)
    if not s: return None
    rx=re.compile(r'([+-]?)(?:(\d+)\*?)?a\(n-(\d+)\)')
    while pos<len(s):
        m=rx.match(s,pos)
        if not m or (pos>0 and not m.group(1)): return None
        c=int(m.group(2)) if m.group(2) else 1
        out[int(m.group(3))]+=-c if m.group(1)=='-' else c; pos=m.end()
    return {k:v for k,v in out.items() if v}
def parse_poly(rhs):
    s=rhs.replace(' ',''); pos=0; out=collections.defaultdict(Fraction)
    rx=re.compile(r'([+-]?)(?:\(?(\d+)(?:/(\d+))?\)?)?(\*?)(n(?:\^(\d+))?)?(?:/(\d+))?')
    if not s: return None
    while pos<len(s):
        m=rx.match(s,pos)
        if not m or m.end()==pos or (pos>0 and not m.group(1)): return None
        if m.group(2) is None and m.group(5) is None: return None
        if m.group(4) and (m.group(5) is None or m.group(2) is None): return None
        if m.group(2) and m.group(5) and not m.group(4): return None
        c=Fraction(int(m.group(2) or 1),int(m.group(3) or 1))/int(m.group(7) or 1)
        e=int(m.group(6) or 1) if m.group(5) else 0
        out[e]+=-c if m.group(1)=='-' else c; pos=m.end()
    return dict(out)
tail=re.compile(r'\s*(?:for\s+(?:all\s+)?n\s*(>=|>)\s*(\d+))?\s*(?:[.;,]|\(.*\)|\[.*\])?\s*$')
def claims_from(text,offset,terms):
    """returns list of (N, coeffs c1..cr, vals, original text)"""
    body=re.sub(r'^\s*(?:\[?\(?Empirical\)?\]?\s*(?:formula)?\s*:?\s*)','',text)
    body=re.sub(r'\s+-\s+_[^_]+_.*$','',body)
    res=[]
    for part in re.split(r';\s*(?=a\(n\))',body):
        m=re.match(r'a\(n\)\s*=\s*(.*)$',part.strip())
        if not m: continue
        rhs=m.group(1)
        mm=re.search(r'\s*for\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,]?\s*$',rhs); start=None
        if mm: start=int(mm.group(2))+(1 if mm.group(1)=='>' else 0); rhs=rhs[:mm.start()]
        rhs=re.sub(r'[.;,]\s*$','',rhs.strip())
        r=parse_rec(rhs)
        if r:
            o=max(r); c=[r.get(i,0) for i in range(1,o+1)]; N=start if start is not None else offset+o
            res.append((max(N,offset+o),c,[],part,start)); continue
        p=parse_poly(rhs)
        if p:
            deg=max(p); N=start if start is not None else offset
            c=[(-1)**(i+1)*comb(deg+1,i) for i in range(1,deg+2)]
            vals=[]
            bad=False
            for n in range(N,N+deg+1):
                v=sum(q*n**e for e,q in p.items())
                if v.denominator!=1: bad=True; break
                vals.append((n,int(v)))
            if bad: res.append(('NONINT',part)); continue
            res.append((N+deg+1,c,vals,part,start))
    return res
if __name__=='__main__':
    idx=open(S+'/tm/index.jsonl','w'); sp=open(S+'/tm/specs.txt','w'); st=collections.Counter()
    for l in open(S+'/oeis/all.jsonl'):
        if 'mpirical' not in l: continue
        A,t=json.loads(l)
        F=t.get('F',[])+t.get('C',[])
        E=[i for i,x in enumerate(F) if re.search(r'\bEmpirical',x)]
        if not E: continue
        name=t['N'][0]; terms=''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',').split(',')
        try: off=int(t['O'][0].split(',')[0])
        except: off=1
        texts=[]
        for i in E:
            texts.append(F[i])
            j=i+1
            if F[i].rstrip().endswith(':'):
                while j<len(F) and re.match(r'\s*(k|n)\s*=\s*\d+\s*:',F[j]): texts.append(F[j]); j+=1
        cl=[]; un=[]
        for x in texts:
            y=re.sub(r'^.*?\bEmpirical[^:]*:\s*','',x) if 'a(n)' in x else x
            if re.search(r'Empirical',x) and 'a(n)' in x and not re.match(r'\s*(k|n)\s*=',x):
                c=claims_from(y,off,terms); 
                if c: cl+=c; continue
            un.append(x)
        good=[c for c in cl if c[0]!='NONINT']
        kind='claims' if good else ('table' if 'T(n,k)' in name or name.startswith('T(') else ('link' if any('see link' in x for x in texts) else 'other'))
        st[kind]+=1
        solved=bool(re.search(r'(verified|proved|proven|proof)',' '.join(F),re.I))
        idx.write(json.dumps({'id':A,'name':name,'offset':off,'nterms':len(terms),'kind':kind,'author':' '.join(t.get('A',[])),'claims':[c[3] for c in good],'unparsed':un[:12],'mentions_proof':solved})+'\n')
        if good: sp.write(f"{A}|{off}|{','.join(terms)}|"+';'.join(f"{c[0]}:{','.join(map(str,c[1]))}"+('@'+','.join(f'{n}={v}' for n,v in c[2]) if c[2] else '') for c in good)+'\n')
    print(st)
