# independent check of the output file against the published terms only
import json,collections
from main import *
c=collections.Counter(); few=[]
for l in open(P0+'out/mass/mathar_algebraic.jsonl'):
    r=json.loads(l); a=r['id']; t=terms(D[a]); o=int(re.match(r'-?\d+',D[a]['O'][0]).group())
    if r['status']!='PROVED': c[r['status']]+=1; continue
    n0=int(re.search(r'for all n >= (-?\d+)',r['note']).group(1)); rec,_=parse_rec(r['claim'])
    assert any(r['claim'] in x or x in r['claim'] for tg in('F','C','N') for x in D[a].get(tg,[])),a
    k0=min(k for k in rec if k is not None); bad=[];m=0
    for n in range(n0,o+len(t)+min(k0,0)):
        s=fmpq(0)
        for k,p in rec.items():
            if k is None: s+=p(fmpq(n)); continue
            i=n-k-o; s+=p(fmpq(n))*(t[i] if i>=0 else 0)
        m+=1
        if s!=0: bad.append(n)
    if bad: print('BAD',a,bad[:5])
    c['ok' if not bad else 'bad']+=1
    if m<5: few.append((a,m))
    for ex in re.findall(r'fails exactly at n = \[([^\]]*)\]',r['note']):
        for n in map(int,ex.split(',')):
            s=sum((p(fmpq(n))*(t[n-k-o] if n-k-o>=0 else 0) for k,p in rec.items() if k is not None),fmpq(0))+(rec[None](fmpq(n)) if None in rec else 0)
            if s==0: print('exception not confirmed',a,n)
print(c,'few instances:',few[:20])
