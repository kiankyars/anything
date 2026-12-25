import json
P='/tmp/claude-0/s/009328173979/scratchpad/'
ids=[]
pool={}
for l in open(P+'pools/mathar.tsv'):
    a,n,t=l.rstrip('\n').split('\t',2)
    pool.setdefault(a,[]).append((n,t))
D={}
with open(P+'oeis/all.jsonl') as f:
    for l in f:
        # quick id
        i=l[2:9]
        if i in pool:
            r=json.loads(l)
            D[r[0]]=r[1]
json.dump({'pool':pool,'D':D},open('data.json','w'))
print(len(pool),len(D))
