import json,glob
ent=json.load(open('ent.json')); best={}
for f in sorted(glob.glob('r*_*.jsonl')):
    for l in open(f):
        r=json.loads(l)
        if r['st']=='PROVED' and r['idx'] not in best: best[r['idx']]=r
bad=[]; low=[]
for i,r in best.items():
    o=int(ent[r['id']]['O'][0].split(',')[0]); N=r['start']-o
    if r.get('deffail') and not r.get('rec') and r['top']<max(r['deffail'])+N: bad.append((r['id'],i,r['top'],r['deffail'],N))
    if r['top']<r['nb']-1: low.append((r['id'],i,r['top'],r['nb']))
    if r['fails'] and max(r['fails'])>r['nb']+r['R']+N: low.append((r['id'],'fails',r['fails'],r['nb']))
print(len(best),'records; direct check too short because of formula exceptions:',bad,'; below bound:',low)
