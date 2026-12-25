import json,re,random
d=json.load(open('data.json'))
pool,D=d['pool'],d['D']
n1=n2=n3=0
cand={}
for a in sorted(D):
    r=D[a]
    L=[('N',x) for x in r.get('N',[])]+[('F',x) for x in r.get('F',[])]+[('C',x) for x in r.get('C',[])]
    c=[(t,x) for t,x in L if re.search(r'(\bg\.\s?f\.|\bG\.\s?f\.|generating function|Expansion of|expansion of|reversion|Reversion|satisf)',x) and not re.search(r'[Cc]onjectur|[Ee]mpiric',x)]
    if c: cand[a]=c
print(len(D),len(cand))
random.seed(1)
for a in random.sample(sorted(cand),60):
    print(a,D[a]['N'][0][:150])
    for t,x in cand[a][:5]: print('    ',t,x[:230])
json.dump(cand,open('cand.json','w'))
