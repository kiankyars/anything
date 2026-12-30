# independent cross-check: apply every proved claim to the published terms; failures must be exactly those named in the note
from drive2 import *
import glob
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
best={}
for f in sorted(glob.glob('r*_*.jsonl')):
    for l in open(f):
        r=json.loads(l)
        if r['st']=='PROVED' and r['idx'] not in best: best[r['idx']]=r
bad=0
for i,r in sorted(best.items()):
    A,name,txt=pool[i]; e=ent[A]; T=terms(e); o=offs(e)
    if len(txt)>=590:
        for t_ in e.values():
            for x_ in t_:
                if x_.startswith(txt[:80]) and len(x_)>len(txt): txt=x_
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: print('UNPARSED',A,i,txt[:100]); bad+=1; continue
    if claim!=r['claim']: print('CLAIM DIFFERS',A,i,claim[:80],'|',r['claim'][:80]); bad+=1
    N=max(j for j in Pc if j is not None)
    f=[n for n in range(o+N,o+len(T)) if sum(qv(p,n)*(T[n-j-o] if j is not None else 1) for j,p in Pc.items())!=0]
    g=[n for n in r['fails'] if n<o+len(T)]
    if f!=g: print('MISMATCH',A,i,f[:6],g[:6]); bad+=1
    if 'a(n' in rest[:25] or re.match(r'^\s*[-+*/(\d]',rest): print('REST',A,i,rest[:60])
print(len(best),'checked, problems',bad)
