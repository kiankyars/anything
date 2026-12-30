from extra import *
out=open('raw_extra5.jsonl','w')
for l in open('extras5.txt'):
    a,frag,x=l.rstrip('\n').split('\t')
    if a not in D: print('no',a); continue
    r=D[a]; L=[(t,y) for t in('N','F','C') for y in r.get(t,[]) if frag in y]
    if not L: print('no line',a,frag); continue
    rec=one(a,[(L[0][0],L[0][1],'expr',x)],8)
    out.write(json.dumps(rec)+'\n'); out.flush()
    print(a,rec['status'],[(q['st'],q['n0'],q['x'][:40],q['info']['shift'],q['info']['bad'],q['info']['kind']) for q in rec.get('res',[])])
