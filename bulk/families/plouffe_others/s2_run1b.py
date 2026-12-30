import sys,time
from prove import *
import manual
auto=json.load(open('set2/auto.json')); mine=json.load(open('set2/mine.json'))
out=open('set2/run1b.jsonl','a'); done=set(json.loads(l)['id'] for l in open('set2/run1b.jsonl')); t0=time.time()
from collections import Counter
C=Counter()
for r in mine:
    a=r[0]; t=r[2]
    if a in done: continue
    if not re.search(r'Sum_\{[nk]>=-?[01]\} a\([nk]\) ?/ ?exp\([nk] ?\* ?Pi\)',t): continue
    if a in manual.M: F,basis=manual.M[a]
    elif a in auto: F=parse(auto[a][0]); basis={'N':'name','F':'formula line','C':'comment line'}[auto[a][2]]+': '+auto[a][0]
    else: continue
    ok,n,sh=matches(F,a); assert ok
    off=entry(a)[2]
    R=rhs(t)
    try: V=parse_claim(R)
    except Exception as e: print(a,'PARSE',R,repr(e)); C['parse']+=1; continue
    try:
        st,info=prove(F,1,V,sh); conv='literal'
        if off<0 and st=='PROVED': conv='literal incl negative n'
        if st=='FALSE' and off!=0:
            st2,info2=prove(F,1,V,sh+off)
            if st2!='FALSE': st,info,conv=st2,info2,'position'
    except Exception as e:
        st,info,conv='ERR',repr(e),''
    C[(st,conv)]+=1
    out.write(json.dumps(dict(id=a,st=st,conv=conv,info=info,off=off,n=n,basis=basis,claim=t,rhs=R))+'\n'); out.flush()
    if st!='PROVED': print(a,st,conv,str(info)[:200],'|',R[:100])
print(C,round(time.time()-t0,1))
