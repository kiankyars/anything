# test the claims of the still open entries on many more terms than published: a failure is a proof that the claim is false
from verify3 import *
import subprocess
OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/barker_automata.jsonl'
ent={}
for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
for l in open(OUT):
    j=json.loads(l)
    if j['status']=='PROVED': continue
    e=ent[j['id']]; m=re.search(r'Rule (\d+)',e['name']); 
    if not m or j['id']=='A322055': continue
    r=int(m.group(1)); name=e['name']; w=2 if name.startswith('Decimal') else 10
    if 'dimensional' in name:
        c=C2[r]
        if 'x-axis' in name: seq=[int(s[::-1],w) for s in c['ax']] if 'from the left edge' in name else [int(s,w) for s in c['ax']]
        elif 'diagonal' in name: seq=[int(s[::-1],w) for s in c['dg']] if 'from the corner to the origin' in name else [int(s,w) for s in c['dg']]
        elif 'stage 2^n-1' in name: seq=[c['cnt'][2**k-1] for k in range(9)]
        else: continue
    else:
        mid=[int(x[len(x)//2]) for x in C1[r]['rows']]; s=0; seq=[]
        for v in mid: s=s*w+v; seq.append(s)
    terms=[int(t) for t in e['terms'] if t]; k=min(len(terms),len(seq)); assert seq[:k]==terms[:k],j['id']
    if len(terms)>len(seq): seq=terms
    for x in e['lines']:
        for cl in parse_claims(x):
            kind=cl[0]; M=len(seq); bad=None
            if kind=='gf': 
                g=series(cl[1].n,cl[1].d,M); bad=[n for n in range(M) if g[n]!=seq[n]]
            elif kind=='rec':
                cc,const=cl[1]; o=max(cc); s0=max(cl[2] if cl[2] is not None else o,o); bad=[n for n in range(s0,M) if seq[n]!=sum(v*seq[n-k] for k,v in cc.items())+const]
            elif kind=='closed':
                s0=cl[2] or 0; bad=[n for n in range(s0,M) if (cl[3] is None or n%2==cl[3]) and cl[1].ev(n).rat()!=seq[n]]
            else: continue
            print(j['id'],r,name[:48],'|',x[:90],'| tested n<',M,'| fails at',bad[:6],len(bad))
