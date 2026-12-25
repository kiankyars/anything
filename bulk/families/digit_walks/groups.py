import json,re,collections
P='/tmp/claude-0/s/009328173979/scratchpad/oeis/all.jsonl'
C=collections.Counter(); ex={}; ids=collections.defaultdict(set)
pat=re.compile(r'mpirical|onjectur|ppears that|ppears to|bservation|eems that')
for line in open(P):
    if not pat.search(line): continue
    a,t=json.loads(line)
    for tag in 'CFN':
        for l in t.get(tag,[]):
            if not pat.search(l): continue
            k=re.sub(r' - _.*$','',l); k=re.sub(r'\[?_[^_]*_.*$','',k)
            k=re.sub(r'A\d{6}','A#',k); k=re.sub(r'\d+','#',k); k=re.sub(r'\s+',' ',k).strip()
            if len(k)<25: continue
            ids[k].add(a); ex.setdefault(k,(a,l))
big=sorted(ids.items(),key=lambda kv:-len(kv[1]))
json.dump([[k,sorted(v)] for k,v in big[:400]],open('groups.json','w'))
for k,v in big[:75]: print(len(v),ex[k][0],'|',ex[k][1][:230])
