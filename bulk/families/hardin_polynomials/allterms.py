# the proved formula against every published term
import sys,json,re
F='/workdir/tm/fam/hardin_polynomials'; sys.path.insert(0,F); sys.argv=['x','x']
from runB import *; from claims import claims
o=S+'/out/mass/hardin_polynomials.jsonl'; L=[json.loads(l) for l in open(o)]; bad=[]; n_=0
for e in L:
    if e['status']!='PROVED': continue
    s=sp[e['id']]; off=int(s[1]); t=list(map(int,s[2].split(','))); ok=None
    for c in claims(e['id'],off):
        body=re.sub(r'^\s*Empirical[^:]*:\s*','',c['text']).strip()
        if c['kind']=='gf' or not any(x in e['claim'] for x in(c['text'],body)) and not any(cl.strip() in c['text'] for cl in e['claim'].split(' || ')): continue
        if c['kind']=='poly': r=all(polyval(c['p'],off+i)==x for i,x in enumerate(t) if off+i>=c['start'] and (off+i)%c['k']==c['j']%c['k']); full=c['k']==1
        else: r=all(x==sum(v*t[i-k] for k,v in c['r'].items()) for i,x in enumerate(t) if off+i>=c['start']); full=len(t)>0 and e['terms_matched']>=min(len(t),c['start']-off)
        if not r: bad.append((e['id'],c['text'][:80])); ok=False
        elif full and ok is None: ok=True
    if ok: e['terms_checked']=e['terms_matched']=len(t); n_+=1
open(o,'w').write(''.join(json.dumps(e)+'\n' for e in L)); print('all terms',n_,'bad',bad[:10],'rest',[(e['id'],e['terms_checked']) for e in L if e['status']=='PROVED' and e['terms_checked']<len(sp[e['id']][2].split(','))][:20])
