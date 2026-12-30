# merges both passes, one line per entry
import sys,json,re,os,collections
F='/workdir/tm/fam/hardin_polynomials'; sys.path.insert(0,F); sys.argv=['x','x']
from runE import *; import runA; from claims import RAW
out=S+'/out/mass/hardin_polynomials.jsonl'
if not os.path.exists(F+'/first_pass.jsonl'): open(F+'/first_pass.jsonl','w').write(open(out).read())
first=collections.defaultdict(list); [first[json.loads(l)['id']].append(json.loads(l)) for l in open(F+'/first_pass.jsonl')]
sec={}; [sec.__setitem__(json.loads(l)['id'],json.loads(l)) for l in open(F+'/final_raw.jsonl')]
ck={}
for k in(0,1):
    try: ck.update(json.load(open(F+f'/checked_{k}.json')))
    except Exception: pass
B={d['id'] for d in R if not runA.tmpl(d['name'])}; rows=[]; unchecked=[]
for id in sorted(set(first)|set(sec)):
    if any(re.search('verified|proved|proven',x,re.I) for x in RAW.get(id,[])): continue
    if id in sec: e=sec[id]
    else:
        v=[x for x in first[id] if x['status']=='PROVED']
        if not v: continue
        e=dict(v[0]); e['claim']=' || '.join(x['claim'] for x in v); rest=len(RAW.get(id,[]))-len(v); e['note']=f'{rest} further empirical line(s) of the entry not decided here' if rest>0 else ''
    linear=re.search(r'arrangement',e['method'])
    if linear and ck.get(id) is not True: unchecked.append((id,ck.get(id))); e=dict(e,status='OPEN',note='denominator bound not yet re-checked with exact ranks: '+str(ck.get(id)))
    rows.append(e)
have={e['id'] for e in rows}
for d in R:
    if d['id'] in have or any(re.search('verified|proved|proven',x,re.I) for x in RAW.get(d['id'],[])): continue
    try: ps=problem(d['name'])
    except Exception: ps=None
    if ps or runA.tmpl(d['name']): rows.append(dict(id=d['id'],family='hardin_polynomials',status='OPEN',claim=' || '.join(RAW.get(d['id'],[]))[:400],basis='NAME: '+d['name'],method='model built, but the enumeration of rays or the exact counts exceeded the time limit',terms_checked=0,terms_matched=0,note=''))
open(out,'w').write(''.join(json.dumps(e)+'\n' for e in rows)); print(collections.Counter(e['status'] for e in rows),len(rows),'unchecked',unchecked[:20]); print([e['id'] for e in rows if e['status']=='FALSE'],[ (e['id'],e['note'][:200]) for e in rows if 'FALSE' in e['note']])
print('partial', sum('not decided' in e['note'] for e in rows))
