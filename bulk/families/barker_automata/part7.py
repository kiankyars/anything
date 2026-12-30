from verify3 import *
ent={}
for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
out=open(W+'part7.jsonl','w'); fo=open(W+'false_extra.jsonl','w')
known={'A267514':'entry already says so (R. J. Mathar, Apr 12 2019)','A285842':'entry already says so (V. Haase, 2026)','A285945':'entry already says so (V. Haase, 2026)','A285946':'entry already says so (V. Haase, 2026)','A285563':'not yet noted in the entry'}
for a in known:
    e=ent[a]; r=int(re.search(r'Rule (\d+)',e['name']).group(1)); name=e['name']; w=2 if name.startswith('Decimal') else 10
    if 'dimensional' in name: c=C2[r]; seq=[int(s[::-1],w) for s in c['dg']] if 'from the corner to the origin' in name else [int(s,w) for s in c['dg']]
    else:
        s=0; seq=[]
        for x in C1[r]['rows']: s=s*w+int(x[len(x)//2]); seq.append(s)
    terms=[int(t) for t in e['terms'] if t]; assert seq[:len(terms)]==terms
    res=[]
    for x in e['lines']:
        for cl in parse_claims(x):
            M=len(seq); f=None
            if cl[0]=='gf': g=series(cl[1].n,cl[1].d,M); f=next(((n,seq[n],g[n]) for n in range(M) if g[n]!=seq[n]),None)
            elif cl[0]=='rec':
                cc,k0=cl[1]; o=max(cc); s0=max(cl[2] or o,o); f=next(((n,seq[n],sum(v*seq[n-k] for k,v in cc.items())+k0) for n in range(s0,M) if seq[n]!=sum(v*seq[n-k] for k,v in cc.items())+k0),None)
            elif cl[0]=='closed': f=next(((n,seq[n],cl[1].ev(n).rat()) for n in range(cl[2] or 0,M) if (cl[3] is None or n%2==cl[3]) and cl[1].ev(n).rat()!=seq[n]),None)
            else: continue
            res.append({'text':x,'status':'FALSE' if f else 'NOT PROVED','note':(f'counterexample n={f[0]}: true value {f[1]}, formula {f[2]}' if f else f'holds for n<{M}, not proved')+'; '+known[a]})
            if f: fo.write(json.dumps({'id':a,'claim':x,'n':f[0],'true':str(f[1]),'formula_gives':str(f[2]),'remark':known[a]})+'\n'); print(a,x[:70],f[0],str(f[1])[:60],str(f[2])[:60])
    fl=[q for q in res if q['status']=='FALSE']
    out.write(json.dumps({'id':a,'family':'barker_automata','status':'FALSE','claim':' || '.join(q['text'] for q in fl),'basis':'NAME (cellular automaton simulated from the definition)','method':'exact simulation, counterexample (rechecked with a second program)','terms_checked':len(terms),'terms_matched':len(terms),'note':'; '.join(f"{q['status']}: {q['text']} [{q['note']}]" for q in res),'claims':res})+'\n')
