import json,re,collections
S='/tmp/claude-0/s/009328173979/scratchpad'
rows=[]
for l in open(S+'/tm/index.jsonl'):
    d=json.loads(l)
    nm=d['name']
    if 'Hardin' not in str(d.get('author')) and 'Hardin' not in json.dumps(d): continue
    if re.search(r'0\.\.n\b|-n\.\.n\b|1\.\.n\b|\(n\+1\)|0\.\.n[+-]\d|-n-?\d?\.\.n',nm): rows.append(d)
print(len(rows))
tm=collections.defaultdict(list)
for d in rows:
    t=re.sub(r'\d+','#',d['name'])
    tm[t].append(d['id'])
for t,v in sorted(tm.items(),key=lambda x:-len(x[1])): print(len(v),v[0],t)
