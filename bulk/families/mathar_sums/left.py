import json,glob
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
done=set()
for p in ('mathar_algebraic','mathar_sums'):
    for l in open('/tmp/claude-0/s/009328173979/scratchpad/out/mass/%s.jsonl'%p):
        x=json.loads(l)
        if x['status'] in('PROVED','FALSE'): done.add((x['id'],x['claim'][:70].strip()))
ent=json.load(open('ent.json'))
left=[i for i,(A,n,t) in enumerate(pool) if (A,t[:70].strip()) not in done and not any(a==A and (c in t or t[:60] in c) for a,c in ())]
json.dump(left,open('left.json','w')); print(len(left))
