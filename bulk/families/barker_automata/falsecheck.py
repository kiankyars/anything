# For every claim marked FALSE: recompute both sides directly from the PUBLISHED terms where possible (else from the simulation) and record the first counterexample.
from verify3 import *
OUT='/workdir/out/mass/barker_automata.jsonl'
ent={}
for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
out=open(W+'false_claims.jsonl','w'); c=collections.Counter()
for l in open(OUT):
    j=json.loads(l); e=ent[j['id']]
    for r in j.get('claims',[]):
        if r['status']!='FALSE' or j['id'] in ('A267514','A285842','A285945','A285946','A285563'): continue
        t=[int(x) for x in e['terms'] if x]; found=None
        for cl in parse_claims(r['text']):
            if cl[0]=='rec':
                cc,const=cl[1]; o=max(cc); s=cl[2] if cl[2] is not None else o
                for n in range(max(s,o),len(t)):
                    v=sum(q*t[n-k] for k,q in cc.items())+const
                    if v!=t[n]: found=(n,t[n],v); break
            elif cl[0]=='gf':
                g=series(cl[1].n,cl[1].d,len(t)); found=next(((n,t[n],g[n]) for n in range(len(t)) if g[n]!=t[n]),None)
            elif cl[0]=='closed':
                for n in range(cl[2] or 0,len(t)):
                    if cl[3] is not None and n%2!=cl[3]: continue
                    v=cl[1].ev(n).rat()
                    if v!=t[n]: found=(n,t[n],v); break
            if found: break
        kind='range' if 'true for n>' in r['note'] else 'formula'
        c[(kind,found is not None)]+=1
        out.write(json.dumps({'id':j['id'],'claim':r['text'],'kind':kind,'n':found[0] if found else None,'true':str(found[1]) if found else None,'formula_gives':str(found[2]) if found else None,'note':r['note']})+'\n')
        if kind=='formula' or not found: print(j['id'],j['status'],r['text'][:200],'| n,true,formula=',found and tuple(map(str,found)),'|',r['note'][:120])
print(c)
