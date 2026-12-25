import json,re,os
from ep import *
from special_models import EXTRA
a1=json.load(open('auto.json')); a2=json.load(open('set2/auto.json'))
for a in ('A014972','A141094','A139820'):
    F=parse((a1.get(a) or a2.get(a))[0]); v0,c=series(F,40); w0,d=series(negq(F),40); print(a,'q->-q ok',v0==w0==0 and all(d[i]==(-1)**i*c[i] for i in range(40)))
S='/workdir/'
out=[json.loads(l) for l in open(S+'out/mass/plouffe_others.jsonl')]
print('lines',len(out),'all ids distinct claims',len(set((o['id'],o['claim']) for o in out)))
f=S+'out/mass/plouffe_products.jsonl'
if os.path.exists(f):
    o2=[json.loads(l) for l in open(f)]; d={(o['id'],o['claim'].strip()):o['status'] for o in o2}
    ov=[(o['id'],o['status'],d[(o['id'],o['claim'].strip())]) for o in out if (o['id'],o['claim'].strip()) in d]
    from collections import Counter
    print('products file',len(o2),'overlap',len(ov),Counter((x[1],x[2]) for x in ov)); print([x for x in ov if x[1]!=x[2]][:12])
P=set(o['id'] for o in out if o['status']=='PROVED')
for kind,t in (('position','offset (-?\\d+), and with its index'),('position1','counts the listed terms from 1')):
    q=[(o['id'],re.search(t,o['note'])) for o in out if o['status']=='FALSE' and re.search(t,o['note'])]
    if kind=='position':
        g={}
        for i,m in q: g.setdefault(m.group(1),[]).append(i)
        for k in sorted(g): print('offset',k,len(g[k]),' '.join(g[k]))
    else: print('position1',[(i,i in P) for i,_ in q])
