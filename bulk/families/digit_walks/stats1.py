import json,re,collections
rows=[json.loads(l) for l in open('family_raw.jsonl')]
names=collections.Counter(); emp=collections.Counter(); wik=collections.Counter(); kinds=collections.Counter()
ex={}
for a,t in rows:
    name=' '.join(t['N'])
    k=re.sub(r'\d+','#',name)
    k=re.sub(r'\b(one|two|three|four|five|six|seven|eight|nine)\b','W',k)
    names[k]+=1
    ex.setdefault(k,a)
    allc=t.get('C',[])+t.get('F',[])
    for c in allc:
        if re.search(r'mpirical|onject',c):
            emp[re.sub(r'\d+','#',c)]+=1
    for h in t.get('H',[]):
        if 'Wiktorowicz' in h: wik[re.sub(r'A\d+','A#',h)]+=1
for k,v in names.most_common(): print(v,ex[k],k)
print()
for k,v in emp.most_common(60): print(v,k)
print()
for k,v in wik.most_common(10): print(v,k)
