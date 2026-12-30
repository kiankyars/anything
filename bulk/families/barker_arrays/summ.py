import json,collections,sys
c=collections.Counter(); bad=[]
N=dict(l.rstrip('\n').split('\t',1) for l in open('names.txt'))
for l in open(sys.argv[1]):
    d=json.loads(l); c[(d.get('family','').split('#')[0],d['status'])]+=1
    if d['status']!='PROVED': bad.append((d['id'],d['status'],d.get('terms_checked'),d.get('terms_matched'),d.get('first_mismatch'),[ (x['status'],x.get('how'),x.get('fails_at')) for x in d.get('claims',[]) if x['status']!='PROVED'],N[d['id']][:150]))
print(c)
for b in bad[:int(sys.argv[2])]: print(b)
