import json,collections
W='/tmp/claude-0/s/009328173979/scratchpad/tm/fam/barker_automata/'
def bm(s,p=1000003):
    C=[1];B=[1];L=0;m=1;b=1
    for n in range(len(s)):
        d=s[n]%p
        for i in range(1,L+1): d=(d+C[i]*s[n-i])%p if i<len(C) else d
        if d==0: m+=1; continue
        T=C[:]; co=d*pow(b,-1,p)%p
        C+= [0]*(len(B)+m-len(C))
        for i,v in enumerate(B): C[i+m]=(C[i+m]-co*v)%p
        if 2*L<=n: L=n+1-L;B=T;b=d;m=1
        else: m+=1
    return L
op=json.load(open(W+'open.json')); c=collections.defaultdict(list)
for a,r,t in op: c[(t if r=='other' else ('2D' if 'dimens' in t or 'axis' in t or 'diagonal' in t or 'two-' in t or 'active' in t or 'Partial' in t or 'First' in t else '1D'),r)].append((a,t[:38]))
C2={}
for l in open(W+'c2.jsonl'):
    d=json.loads(l); C2[d['rule']]=d
C1={}
for l in open(W+'c1.jsonl'):
    d=json.loads(l); C1[d['rule']]=d
for k in sorted(c,key=str):
    if k[1]=='other' : print(k,len(c[k])); continue
    if k[0]=='2D': 
        d=C2[k[1]]; s=d['cnt']; ax=[int(x,2) for x in d['ax']]; dg=[int(x,2) for x in d['dg']]
    else:
        d=C1[k[1]]; s=[r.count('1') for r in d['rows']]; ax=[int(r,2) for r in d['rows']]; dg=[int(r[len(r)//2]) for r in d['rows']]
    print(k,'BMorders count/axis/diag of',len(s),':',bm(s),bm(ax),bm(dg),len(c[k]),dict(collections.Counter(t[:30] for a,t in c[k])))
