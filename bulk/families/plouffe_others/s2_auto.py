import json,re,sys
from ep import *
rows=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/plouffe.tsv')]
mine=json.load(open('set2/mine.json'))
ids=[];seen=set()
for r in mine:
    if r[0] not in seen: seen.add(r[0]); ids.append(r[0])
res={};fail=[]
def cands(D):
    for tag in 'NFC':
        for l in D.get(tag,[]):
            if re.search(r'mpirical|onjecture',l): continue
            for m in re.finditer(r'(?:Expansion of|expansion of|G\.f\.(?: is)?:?|g\.f\.(?: is)?:?|equals|Equals)\s+(.*?)\s*(?:in powers of|where|\.\s|\. -|;|$)',l):
                e=m.group(1).strip().rstrip('.')
                yield tag,l,e
                if ' = ' in e:
                    for p in e.split(' = '): yield tag,l,p.strip()
for a in ids:
    D,v,off=entry(a); got=None
    for tag,l,e in cands(D):
        try: F=parse(e)
        except Exception as ex: continue
        try: ok,n,sh=matches(F,a)
        except Exception as ex: continue
        if ok and n>=8:
            got=(e,l,tag,n,str(sh)); 
            if len(F.d)==1: break
    if got: res[a]=got
    else: fail.append(a)
json.dump(res,open('set2/auto.json','w'),indent=0)
print(len(res),len(fail)); 
for a in fail: print(a,entry(a)[0]['N'][0][:120],'off',entry(a)[2])
