import json,re
from alg import *
from ep import entry
from prove import rhs
S='/workdir/'
mine=json.load(open('mine.json'))+json.load(open('set2/mine.json')); ids=set(r[0] for r in mine)
rows=[l.rstrip('\n').split('\t') for l in open(S+'pools/plouffe.tsv')]
out=[json.loads(l) for l in open(S+'out/mass/plouffe_others.jsonl')]
have=set(o['id'] for o in out)
from final import SKIP
print('uncovered seqs',sorted(ids-have-SKIP))
cs={}
for r in rows:
    if r[1].startswith('Decimal'):
        k=re.search(r'(A\d{6})\([nk]\)',r[2])
        if k and k.group(1) in ids: cs[r[0]]=k.group(1)
print('uncovered consts',[(c,s) for c,s in cs.items() if c not in have and c not in SKIP])
import ast
NAMED={'A002193':'sqrt(2)','A010767':'2^(1/4)','A014549':'2*Gamma(5/4)/(sqrt(Pi)*Gamma(3/4))','A096427':'Gamma(3/4)^2/sqrt(Pi)','A228497':'2^(-1/4)','A293238':'Gamma(3/4)^4/Pi','A010466':'sqrt(8)','A134972':'4/(1+sqrt(5))','A144981':'cos(Pi/8)','A201488':'cos(Pi/8)^2','A309948':'sqrt((1+sqrt(2))/2)'}
ctx.prec=1000
bad=0;okc=0;dig=0;baddig=[]
E_=arb.pi().neg().exp() if hasattr(arb,'neg') else (-arb.pi()).exp()
for o in out:
    a=o['id']; m=re.search(r'(A\d{6})\([nk]\) ?/ ?exp',o['claim']); const=bool(m) and a in cs
    seq=m.group(1) if const else a
    if not const and not re.search(r'a\([nk]\) ?/ ?exp\([nk] ?\* ?Pi\)',o['claim']): continue
    D,v,off=entry(seq)
    if const:
        e=re.sub(r'^Decimal expansion of\s*','',[r[1] for r in rows if r[0]==a][0]).strip().rstrip('.'); e=NAMED.get(a,e)
    else: e=rhs(o['claim'])
    try: R=parse_claim(e).num(1000)
    except Exception as ex: print('parse',a,e[:60],ex); continue
    st=0 if (o['status']=='PROVED') else off   # index shift
    if o['status']=='FALSE' and 'index shift' not in o['note']: st=0
    s=arb(0)
    for i,x in enumerate(v): s+=x*(-arb.pi()*(i+(off if st==0 else 0))).exp()
    d=abs(s-R); tail=arb(max([1]+[abs(z) for z in v[-9:]]))*20*(-arb.pi()*(len(v)-1+(off if st==0 else 0))).exp()+arb(10)**(-250)
    good=bool(d<tail*50)
    if o['status']=='FALSE' and 'index shift' not in o['note']: print('really false:',a,'partial sum',s.str(30,radius=False),'claimed',R.str(30,radius=False)); continue
    if good: okc+=1
    else: bad+=1; print('MISMATCH',a,seq,o['status'],float(d),float(tail))
    if const:
        D2,dg,of2=entry(a)
        # constant = 0.d1d2... * 10^offset
        n=len(dg); val=arb(0)
        x=int(''.join(map(str,dg)))
        val=arb(x)*arb(10)**(of2-n)
        ab=abs(R)
        if bool(abs(val-ab)<arb(10)**(of2-n)*2): dig+=1
        else: baddig.append((a,val.str(20,radius=False),ab.str(20,radius=False)))
print('partial-sum check ok',okc,'bad',bad,'; digits ok',dig,'digits bad',baddig)
