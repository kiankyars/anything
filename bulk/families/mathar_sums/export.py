import json,glob,re,sys
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
best={}
rank={'PROVED':5,'FALSE':4}
for f in sorted(glob.glob('r*_*.jsonl')):
    for l in open(f):
        r=json.loads(l); i=r['idx']
        if r['st'] in('PROVED','FALSE') and rank[r['st']]>rank.get(best.get(i,{}).get('st'),0): best[i]=r
out=[];susp=[]
for i in sorted(best):
    r=best[i]; A,name,txt=pool[i]
    if r['st']=='PROVED':
        pre=txt[:txt.find(r['claim'][:25])]
        if re.search(r'a\(n',pre): susp.append((A,i,txt[:160],r['claim'][:80])); continue
        N=r['start']-0
        if r.get('deffail') and max(r['deffail'])>=r['top']-3 and not r.get('rec'): susp.append((A,i,'deffail',r['deffail'],r['top'])); continue
        nt='holds for all n >= %d'%(r['start'] if not r['fails'] else max(r['fails'])+1)
        if r['fails']: nt+=' (all terms used have index >= offset); it fails at n = %s'%(','.join(map(str,r['fails'][:12])))
        if r.get('deffail'): nt+='; the formula used as basis does not give the published value at n = %s, there the published value was used'%(','.join(map(str,r['deffail'])))
        if r.get('sh'): nt+='; recurrence was shifted by %d so that the top index is n'%r['sh']
        meth='creative telescoping: exact certificate(s) of order %s, boundary terms evaluated symbolically'%r['J'] if r['J'] else ('generating function: P becomes a differential operator applied to the closed form of the %s in a differential ring over Q(x); the result is a polynomial'%('e.g.f.' if r.get('gf')=='egf' else 'g.f.')) if r.get('gf') else 'hypergeometric terms: quotients are rational functions, identity in Q(n) checked exactly'
        meth+='; the published operator reduces to 0 modulo the telescoped recurrences' if r['R']==0 else '; b(n)=P a(n) satisfies an exact recurrence of order %d and vanishes at enough initial n'%r['R']
        meth+=' for n >= %d; n = %d..%d checked directly'%(r['nb'],r['start'],r['top'])
        out.append(dict(id=A,family='mathar_sums',status='PROVED',claim=txt,basis=('NAME: ' if r['tag']=='N' else 'FORMULA line: ')+r['line'],method=meth,terms_checked=r['nt'],terms_matched=r['matched'],note=nt+(('; '+r['note']) if r.get('note') else '')))
    else:
        out.append(dict(id=A,family='mathar_sums',status='FALSE',claim=txt,basis=r['basis'],method=r['method'],terms_checked=r['nt'],terms_matched=r['matched'],note=r['note']))
with open('/tmp/claude-0/s/009328173979/scratchpad/out/mass/mathar_sums.jsonl','w') as f:
    for x in out: f.write(json.dumps(x,ensure_ascii=False)+'\n')
print(len(out),'lines',len(set(x['id'] for x in out if x['status']=='PROVED')),'entries proved')
for s in susp: print('SUSP',s)
