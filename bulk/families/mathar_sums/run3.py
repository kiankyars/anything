from gf import *
import os,glob
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
# FULL: the pool cuts long lines; take the complete line from the entry
for r_ in pool:
    if not r_[2].rstrip().endswith(('_','2010]','2011]','.',')')) or len(r_[2])>=590:
        for t_ in ent[r_[0]].values():
            for x_ in t_:
                if x_.startswith(r_[2][:80]) and len(x_)>len(r_[2]): r_[2]=x_
part,np,maxJ,tl,out=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),float(sys.argv[4]),sys.argv[5]
only=set(sys.argv[6].split(',')) if len(sys.argv)>6 and sys.argv[6]!='-' else None
start=int(sys.argv[7]) if len(sys.argv)>7 else 0
done=set()
for f in glob.glob('r*_*.jsonl'):
    for l in open(f):
        r=json.loads(l)
        if r['st'] in('PROVED','SKIP'): done.add(r['idx'])
EGF=(sys.argv[3]=="1")
LEFT=set(json.load(open('left.json')))
t0=time.time()
with open(out,'a') as fo:
    for idx in range(start,len(pool)):
        if idx%np!=part: continue
        if only is not None:
            if pool[idx][0] not in only: continue
        elif idx in done or idx not in LEFT: continue
        if time.time()-t0>94: print('time',idx); break
        s=time.time()
        try: r=workg(pool[idx][0],idx,pool[idx][2],ent[pool[idx][0]],tl,EGF)
        except TO: r=dict(id=pool[idx][0],idx=idx,st='TO')
        r['t']=round(time.time()-s,2)
        fo.write(json.dumps(r)+'\n'); fo.flush()
