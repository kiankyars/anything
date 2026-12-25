# marks entries whose own text already reports a proof or verification of the guessed formula (so they are not counted as new)
import json,re,sys
S='/tmp/claude-0/s/009328173979/scratchpad'
rx=re.compile(r"(verif|\bprov(ed|en|es|ing|ide[sd]? a proof)|\bproof|confirm|(are|is) (indeed )?correct|Maple-assisted|transfer.?matri|Cayley|Wiktorowicz|conjecture[sd]? (is|are|was|were) true|Zeilberger|Dougherty-Bliss|Kauers|\bLean\b|follows from|theorem)",re.I)
ids=None; out={}
for l in open(S+'/oeis/all.jsonl',encoding='utf-8'):
    if 'mpirical' not in l and 'onjectur' not in l: continue
    A,t=json.loads(l)
    hits=[]
    for k in 'CFDHe':
        for x in t.get(k,[]):
            m=rx.search(x)
            if m and not re.match(r'\s*[\d.\s]+$',x): hits.append((k,x[:220]))
    if hits: out[A]=hits[:6]
json.dump(out,open(S+'/out/prior.json','w'),ensure_ascii=False)
emp=[json.loads(l) for l in open(S+'/tm/index.jsonl')]
h=[d['id'] for d in emp if d['id'] in out]
print('entries with Empirical formulas:',len(emp),' of them with words that suggest an earlier proof:',len(h))
import collections
c=collections.Counter()
for i in h:
    for k,x in out[i]:
        m=rx.search(x); c[m.group(0).lower() if m else '?']+=1
print(c.most_common(25))
import random; random.seed(5)
for i in random.sample(h,12): print(i,out[i][0])
