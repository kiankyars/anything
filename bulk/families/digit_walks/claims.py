import json,re,collections
rows=[json.loads(l) for l in open('family_raw.jsonl')]
W={'one':1,'two':2,'three':3,'four':4,'five':5,'six':6,'seven':7,'eight':8,'nine':9}
fam=[]
for a,t in rows:
    name=' '.join(t['N'])
    m=re.match(r'Number of base[ -](\d+) (circular )?n-digit numbers with adjacent digits differing by (\w+) or less\.?$',name)
    if not m: continue
    d=W.get(m.group(3)) or int(m.group(3))
    fam.append((a,int(m.group(1)),d,bool(m.group(2)),t))
print(len(fam), 'circ',sum(1 for f in fam if f[3]),'lin',sum(1 for f in fam if not f[3]))
c=collections.Counter(); ex={}
for a,b,d,ci,t in fam:
    for tag in 'CF':
        for l in t.get(tag,[]):
            if re.search('mpirical|onject',l) :
                k=(ci,d,l.rstrip('.'))
                c[k]+=1; ex.setdefault(k,a)
for k in sorted(c,key=lambda k:(k[0],k[1],-c[k])): print(c[k],ex[k],k)
print('no empirical line:',[a for a,b,d,ci,t in fam if not any(re.search('mpirical',l) for l in t.get('C',[])+t.get('F',[]))])
print('other digits names not matched but with Empirical a(base'); 
S=set(f[0] for f in fam)
print([ (a,t['N'][0]) for a,t in rows if a not in S and any('a(base' in l for l in t.get('C',[])+t.get('F',[]))])
off=collections.Counter((ci,t['O'][0]) for a,b,d,ci,t in fam); print(off)
