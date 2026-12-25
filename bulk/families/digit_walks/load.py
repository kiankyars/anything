import json,re,sys,collections
P='/tmp/claude-0/s/009328173979/scratchpad/oeis/all.jsonl'
out=open('family_raw.jsonl','w')
n=0
for line in open(P):
    if 'differing by' not in line and 'digit' not in line: continue
    d=json.loads(line)
    a,t=d
    name=' '.join(t.get('N',[]))
    if re.search(r'digit',name) and re.search(r'base',name,re.I) and re.search(r'adjacent|neighbo|circular|consecutive',name):
        out.write(line); n+=1
out.close()
print(n)
