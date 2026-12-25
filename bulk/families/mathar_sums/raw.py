from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
out=[]
for idx,(A,name,txt) in enumerate(pool):
    e=ent[A]; T=terms(e); o=offs(e)
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: continue
    N=max(i for i in Pc if i is not None); f=[]; tot=0
    for n in range(o+N,o+len(T)):
        tot+=1
        if sum(qv(p,n)*(T[n-i-o] if i is not None else 1) for i,p in Pc.items())!=0: f.append(n)
    if tot and f and (max(f)>o+N+6 or len(f)>tot//2):
        sh2={}
        for d in (-3,-2,-1,1,2,3):
            g=0; t=0
            for n in range(o+N-d,o+len(T)-d):
                t+=1
                if sum(qv(p,n)*(T[n-i+d-o] if i is not None else 1) for i,p in Pc.items())!=0: g+=1
            if g<=1 and t>4: sh2[d]=(t,g)
        out.append((A,idx,tot,len(f),f[:5],sh2)); print(A,idx,'tot',tot,'fail',len(f),f[:5],'shift',sh2,'|',claim[:150])
json.dump(out,open('raw.json','w'))
