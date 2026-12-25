from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
for idx in [int(x) for x in sys.argv[1].split(',')]:
    A,name,txt=pool[idx]; e=ent[A]; T=terms(e); o=offs(e)
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: print(A,idx,'parse',x); continue
    N=max(i for i in Pc if i is not None); res={}
    for d in range(-4,5):
        # does the claim hold for b(n)=a(n+d)?
        f=[]; tot=0
        for n in range(N,o+len(T)+6):
            idxs=[n-i+d-o for i in Pc if i is not None]
            if min(idxs)<0 or max(idxs)>=len(T): continue
            tot+=1
            if sum(qv(p,n)*(T[n-i+d-o] if i is not None else 1) for i,p in Pc.items())!=0: f.append(n)
        res[d]=(tot,len(f),f[:4])
    print(A,idx,'offset',o,'terms',T[:6],'O line',e['O'],{d:r for d,r in res.items() if r[1]<r[0]//2 or d==0})
