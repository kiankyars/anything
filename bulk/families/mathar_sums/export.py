import json,glob,re,sys
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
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
        if r.get('rec'): meth='the stated recurrence is used as L (its values are generated from it and the published terms)'
        meth+=('' if r.get('gf') else '; P a reduces to 0 identically in Q(n)') if r['R']==0 else '; b(n)=P a(n) satisfies an exact recurrence of order %d and vanishes at enough initial n'%r['R']
        meth+=' for n >= %d; n = %d..%d checked directly'%(r['nb'],r['start'],r['top'])
        if r.get('rec') and re.search(r'D-finite|Mathar',r['line']): nt+='; the basis is itself a recurrence stated in the entry without a proof there'
        out.append(dict(id=A,family='mathar_sums',status='PROVED',claim=txt,basis=('NAME: ' if r['tag']=='N' else 'FORMULA line: ')+r['line'],method=meth,terms_checked=r['nt'],terms_matched=r['matched'],note=nt+(('; '+r['note']) if r.get('note') else '')))
    else:
        out.append(dict(id=A,family='mathar_sums',status='FALSE',claim=txt,basis=r['basis'],method=r['method'],terms_checked=r['nt'],terms_matched=r['matched'],note=r['note']))
ent=json.load(open('ent.json'))
RX=re.compile(r"proof|proved|proven|proves|proving|conjecture is true|conjecture is correct|conjecture was|conjectures? (above )?(is|are) |follows (directly |easily |immediately )?from|is an easy consequence|conjectured above|conjectured by|holds true|verified|Mathar's|confirmed",re.I)
KEEP={'A066052','A002627','A386833','A386835','A386836','A165968'}
sk={}
for x in out:
    A=x['id']
    if A in sk or A in KEEP: continue
    for tag in ent[A]:
        if tag in 'STUNoptAKOI': continue
        for l in ent[A][tag]:
            if RX.search(l) and re.search(r'Mathar|onjectur|recurrence',l) and not re.match(r'^(Conjecture|D-finite)',l): sk[A]=l
skipped=[x for x in out if x['id'] in sk]; out=[x for x in out if x['id'] not in sk]
with open('already_proved_in_entry.jsonl','w') as f:
    for x in skipped: f.write(json.dumps(dict(x,entry_text=sk[x['id']][:400]),ensure_ascii=False)+'\n')
for x in out:
    if x['id']=='A002627': x['note']+='; the entry links arXiv:2605.08444 (p. 3), which may contain another proof'
    if x['id']=='A165968': x['note']+='; the shift was already remarked in the entry by Sergey Kirgizov (2022)'
print('skipped because the entry already reports a proof:',len(skipped),'lines',len(sk),'entries')
with open('/workdir/out/mass/mathar_sums.jsonl','w') as f:
    for x in out: f.write(json.dumps(x,ensure_ascii=False)+'\n')
print(len(out),'lines',len(set(x['id'] for x in out if x['status']=='PROVED')),'entries proved')
for s in susp: print('SUSP',s)
