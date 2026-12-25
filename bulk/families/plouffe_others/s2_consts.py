import sys,time
from prove import *
import manual
auto=json.load(open('set2/auto.json'))
from special_models import EXTRA
manual.M.update(EXTRA)
rows=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/plouffe.tsv')]
mine=json.load(open('set2/mine.json')); ids=set(r[0] for r in mine)
from collections import Counter
C=Counter(); done=set()
NAMED={'A002193':'sqrt(2)','A010767':'2^(1/4)','A014549':'2*Gamma(5/4)/(sqrt(Pi)*Gamma(3/4))','A096427':'Gamma(3/4)^2/sqrt(Pi)','A228497':'2^(-1/4)','A293238':'Gamma(3/4)^4/Pi'}
try: done=set((json.loads(l)['id'],json.loads(l)['seq']) for l in open('set2/consts.jsonl') if json.loads(l)['st']!='PARSE')
except Exception: pass
out=open('set2/consts.jsonl','a'); t0=time.time()
for r in rows:
    if not r[1].startswith('Decimal expansion'): continue
    m=re.search(r'Sum_\{[nk]>=-?[01]\} \(?(A\d{6})\([nk]\) ?/ ?exp\([nk] ?\* ?Pi\)',r[2])
    if not m: 
        if 'Plouffe' in r[2]: print('NOFORM',r[0],r[1][:80],r[2][:120]); C['noform']+=1
        continue
    a=m.group(1)
    if a not in ids: continue
    if (r[0],a) in done: continue
    if a in manual.M: F,basis=manual.M[a]
    elif a in auto: F=parse(auto[a][0]); basis=auto[a][0]
    else: print('NOMODEL',r[0],a); C['nomodel']+=1; continue
    ok,n,sh=matches(F,a); assert ok
    off=entry(a)[2]
    e=re.sub(r'^Decimal expansion of\s*','',r[1]).strip().rstrip('.')
    e=NAMED.get(r[0],e)
    e2=re.split(r', where|, with| \(|: ',e)[0] if not re.match(r'^[\(\d\-PGesE]',e) else e
    st=None
    try: V=parse_claim(e)
    except Exception as ex:
        try: V=parse_claim(re.split(r', |\. ',e)[0])
        except Exception as ex2:
            print('PARSE',r[0],a,e[:120]); C['parse']+=1
            out.write(json.dumps(dict(id=r[0],seq=a,st='PARSE',conv='',info='',off=off,n=n,basis=basis,claim=r[2],rhs=e))+'\n'); continue
    try:
        st,info=prove(F,1,V,sh); conv='literal'
        if st=='FALSE' and off!=0:
            st2,info2=prove(F,1,V,sh+off)
            if st2!='FALSE': st,info,conv=st2,info2,'position'
    except Exception as ex: st,info,conv='ERR',repr(ex),''
    C[(st,conv)]+=1
    out.write(json.dumps(dict(id=r[0],seq=a,st=st,conv=conv,info=info,off=off,n=n,basis=basis,claim=r[2],rhs=e))+'\n'); out.flush()
    if st!='PROVED': print(r[0],a,st,conv,str(info)[:200],'|',e[:100])
print(C,round(time.time()-t0,1))
