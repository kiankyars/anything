import json,glob,collections,re
S='/tmp/claude-0/s/009328173979/scratchpad'
I={}
for l in open('index.jsonl'): d=json.loads(l); I[d['id']]=d
T={}
for l in open('specs.txt'):
    p=l.split('|'); T[p[0]]=len(p[2].split(','))
best={}
for f in sorted(glob.glob('r_*.jsonl')):
    for l in open(f):
        try: d=json.loads(l)
        except: continue
        d['src']=f[2:-6]; a=d['id']; old=best.get(a); rk={'PROVED':3,'PARTIAL':2}.get(d['status'],0)
        if d['status']=='NO_MODEL': continue
        if old is None or rk>old[0]: best[a]=(rk,d)
strip=lambda x: re.sub(r'\s+',' ',x).strip()
out=open(S+'/out/mass/barker_arrays.jsonl','w'); st=collections.Counter(); sk=[]
for a,(rk,d) in sorted(best.items()):
    i=I[a]; cl=d.get('claims',[]); pr=[k for k,c in enumerate(cl) if c['status']=='PROVED']; fa=[k for k,c in enumerate(cl) if c['status']=='FALSE']
    tc,tm=d.get('terms_checked',0),d.get('terms_matched',0)
    if d['status'] in('PROVED','PARTIAL'):
        proved=[strip(i['claims'][k][1]) for k in pr]; proved=list(dict.fromkeys(proved)); false=[strip(i['claims'][k][1]) for k in fa]
        status='PROVED' if pr else 'FALSE' if fa else 'OPEN'
        note='states of the reduced automaton: %d; '%d['states']+'; '.join(sorted(set(c['how'] for c in cl)))
        if tc<T[a]: note+='; the first %d published terms belong to arrays with no line (n below the first index of the automaton) and are taken as given'%(T[a]-tc)
        if any(i['claims'][k][2] for k in pr): note+='; the published g.f. uses exponents shifted by %d against the offset'%[i['claims'][k][2] for k in pr if i['claims'][k][2]][0]
        if fa: note+='; FALSE lines: '+' || '.join(false)
        if i['unparsed']: note+='; lines not treated: '+' || '.join(strip(u)[:200] for u in i['unparsed'][:3])
        if '#' in d.get('family',''): note+='; reading '+d['family'].split('#')[1]+' of the name (the first reading that reproduces all published terms)'
        if i['mentions_proof']: sk.append(a); note+='; entry text mentions a proof or confirmation, see entry'
        out.write(json.dumps({'id':a,'family':'barker_arrays','status':status,'claim':' || '.join(proved or false),'basis':'NAME: '+i['name'],'method':'transfer automaton '+d['src']+'/'+d.get('family','').split('#')[0]+' built from the name, exact recurrence proof (tm.hpp proveRecurrence)','terms_checked':tc,'terms_matched':tm,'note':note})+'\n'); st[status]+=1
    else:
        out.write(json.dumps({'id':a,'family':'barker_arrays','status':'OPEN','claim':' || '.join(strip(c[1]) for c in i['claims']),'basis':'NAME: '+i['name'],'method':'','terms_checked':tc,'terms_matched':tm,'note':'model result: '+d['status']})+'\n'); st['OPEN '+d['status']]+=1
print(dict(st)); print('mentions proof:',len(sk),sk[:40])
