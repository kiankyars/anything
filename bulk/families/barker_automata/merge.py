import json,glob,os,collections
W='/tmp/claude-0/s/009328173979/scratchpad/tm/fam/barker_automata/'; OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/barker_automata.jsonl'
rk={'PROVED':3,'FALSE':2,'OPEN':1}; best={}
for f in ['part1.jsonl','part2.jsonl','part3.jsonl','part4.jsonl','part5.jsonl','part6.jsonl']:
    if not os.path.exists(W+f): continue
    for l in open(W+f):
        j=json.loads(l); a=j['id']
        if a not in best or rk[j['status']]>rk[best[a]['status']] or (rk[j['status']]==rk[best[a]['status']] and sum(r['status']=='PROVED' for r in j.get('claims',[]))>sum(r['status']=='PROVED' for r in best[a].get('claims',[]))): best[a]=j
for l in open(W+'entries.jsonl'):
    e=json.loads(l)
    if e['id'] not in best: best[e['id']]={'id':e['id'],'family':'barker_automata','status':'OPEN','claim':' || '.join(x for x in e['lines'] if '=' in x or ':' in x)[:600],'basis':'NAME','method':'','terms_checked':0,'terms_matched':0,'note':'no finite certificate found: '+e['name'][:120]}
t=OUT+'.tmp'
with open(t,'w') as o:
    for a in sorted(best): o.write(json.dumps(best[a])+'\n')
os.replace(t,OUT); print(collections.Counter(j['status'] for j in best.values())); 
print([ (a,j['note'][:150]) for a,j in best.items() if j['status']!='PROVED' and j['terms_matched']])
