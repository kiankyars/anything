# for FALSE claims: residuals from the published terms; look for a single wrong coefficient
import json
from main import *
seen=set()
for l in open(P0+'out/mass/mathar_algebraic.jsonl'):
    r=json.loads(l)
    if r['status']!='FALSE': continue
    a=r['id']; o=int(re.match(r'-?\d+',D[a]['O'][0]).group()); t=terms(D[a]); rec,_=parse_rec(r['claim'])
    ks=[k for k in rec if k is not None]; f=lambda m: fmpq(t[m-o]) if 0<=m-o<len(t) else (fmpq(0) if m<o else None)
    ns=[n for n in range(o+max(ks),o+len(t)+min(min(ks),0))]
    R={n:sum((p(fmpq(n))*f(n-k) for k,p in rec.items() if k is not None),fmpq(0))+(rec[None](fmpq(n)) if None in rec else 0) for n in ns}
    print(a,'first nonzero residuals from published terms:',[(n,str(v)) for n,v in R.items() if v!=0][:3],'of',len(ns))
    J=max(p.degree() for k,p in rec.items() if k is not None)
    fix=[]
    for k in range(min(0,min(ks)),max(ks)+1):
        for j in range(J+1):
            d=set(); 
            for n in ns:
                den=fmpq(n)**j*f(n-k) if n else fmpq(0)
                if den==0: continue
                d.add(str(-R[n]/den))
                if len(d)>1: break
            if len(d)==1: fix.append((k,j,d.pop()))
    # inhomogeneous reading as a missing factor a(n-k)
    if None in rec:
        for k in range(min(0,min(ks)),max(ks)+1):
            if k in rec: continue
            r2={q:p for q,p in rec.items() if q is not None}; r2[k]=rec[None]
            if all(sum((p(fmpq(n))*f(n-q) for q,p in r2.items()),fmpq(0))==0 for n in ns): fix.append(('missing factor a(n-%d)'%k,))
    print('    single-coefficient repairs (shift k, power j of n, change):',fix,'|',r['note'][:160])
