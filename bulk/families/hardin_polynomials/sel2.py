import json,re,collections
S='/tmp/claude-0/s/009328173979/scratchpad'
sp={l.split('|',1)[0]:l.rstrip('\n') for l in open(S+'/tm/specs.txt')}
rows=[]
for l in open(S+'/tm/index.jsonl'):
    d=json.loads(l); nm=d['name']
    if d['id'] not in sp: continue
    if re.search(r'(?<![\d.])0\.\.n(?![\d*+-])|-n\.\.n(?![\d*+-])|(?<!\d)1\.\.n(?![\d*+-])|-n-?\d?\.\.n|1\.\.n\b|0\.\.n\b',nm): rows.append(d)
print(len(rows))
json.dump(rows,open(S+'/tm/fam/hardin_polynomials/rows.json','w'))
tm=collections.defaultdict(list)
for d in rows:
    t=re.sub(r'\d+','#',d['name'])
    tm[t].append(d['id'])
for t,v in sorted(tm.items(),key=lambda x:-len(x[1])): print(len(v),v[0],t)
