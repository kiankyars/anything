# collect all entries: cellular-automaton names + unproved conjectures by Colin Barker (or marked Empirical)
import json,re,collections
S='/tmp/claude-0/s/009328173979/scratchpad'
out=open(S+'/tm/fam/barker_automata/entries.jsonl','w'); cnt=collections.Counter()
for l in open(S+'/oeis/all.jsonl'):
    if 'automat' not in l or 'Barker' not in l: continue
    A,t=json.loads(l); name=t['N'][0]
    if 'automat' not in name.lower(): continue
    F=t.get('F',[]); 
    lines=[]; i=0
    while i<len(F):
        if '(Start)' in F[i] and '(End)' not in F[i]:
            j=i
            while j<len(F)-1 and '(End)' not in F[j]: j+=1
            blk=F[i:j+1]
            if any(re.search(r'Conjecture|Empirical|onjectured',x) for x in blk): lines+=blk
            i=j+1; continue
        if re.search(r'Conjecture|Empirical|onjectured',F[i]): lines.append(F[i])
        i+=1
    if not lines: cnt['noconj']+=1; continue
    if not any('Barker' in x for x in lines): cnt['notbarker']+=1
    terms=''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',').split(',')
    off=int(t['O'][0].split(',')[0])
    allt=' '.join(F+t.get('C',[]))
    proved=[x for x in F+t.get('C',[]) if re.search(r'proof|proved|proven|proves|theorem',x,re.I)]
    out.write(json.dumps({'id':A,'name':name,'off':off,'terms':terms,'lines':lines,'F':F,'C':t.get('C',[]),'proved':proved})+'\n'); cnt['ok']+=1
    if proved: cnt['mentions_proof']+=1
print(cnt)
