import drive2
from drive2 import *
import gf
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
raw=json.load(open('raw.json'))
op=drive2.parseP
out=open('r9_false.jsonl','w')
for A,idx,tot,nf,ff,sh2 in raw:
    txt=pool[idx][2]; e=ent[A]; T=terms(e); o=offs(e)
    Pc,claim,rest,sh=op(txt); N=max(i for i in Pc if i is not None); n=ff[0]
    val=sum(qv(p,n)*(T[n-i-o] if i is not None else 1) for i,p in Pc.items())
    note='false as printed: with the published terms (offset %d) the left side is %s, not 0, at n=%d; it fails at %d of the %d values of n that the published terms allow'%(o,val,n,nf,tot)
    cor=''
    for d,(t,g) in sh2.items():
        d=int(d); l=lin(1,-d)
        P2={i:p(l) for i,p in Pc.items()}
        def fake(t_,P2=P2,claim=claim,rest=rest,sh=sh): return P2,claim,rest,sh
        for mod,fn in ((drive2,lambda:drive2.work2(A,idx,'x',e,4,5)),(gf,lambda:gf.workg(A,idx,'x',e,5))):
            mod.parseP=fake
            try: r=fn()
            except Exception as x: r={'st':repr(x)}
            finally: mod.parseP=op
            if r['st']=='PROVED': break
        cor='. It is correct after replacing a(m) by a(m%+d) throughout (index shift): %s'%(d,'this corrected form was proved from: '+r['line'][:200]+(' (all n>=%d in the shifted index%s)'%(r['start'],', except n='+','.join(map(str,r['fails'])) if r['fails'] else '')) if r['st']=='PROVED' else 'this holds for the published terms (%d of %d values of n), not proved here'%(t-g,t))
        break
    row=dict(id=A,idx=idx,st='FALSE',claim=claim,basis='published terms (DATA) of the entry, offset %d'%o,method='exact evaluation of the left side on the published terms',nt=tot,matched=tot-nf,note=note+cor)
    out.write(json.dumps(row)+'\n'); print(A,idx,note[:150],cor[:260])
