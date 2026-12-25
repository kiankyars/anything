# a(n) = b(2n+off) where the generating function of b is even or odd
import json
from main import *
FINE='(1-sqrt(1-4*x))/(3-sqrt(1-4*x))'; FM='(1-sqrt(1+4*x))/(3-sqrt(1+4*x))'
J=[('A302181','Sum_{k=0..2*n} binomial','e',0,'besseli(1,2*x)/x*besseli(0,2*x)^2'),
('A302178','a(n) = Sum_{i=0..n,j=0..n-i}','e',0,'(besseli(1,2*x)/x)^2*besseli(0,2*x)'),
('A308815','odd powers only','o',1,'2*x/(sqrt(1+64*x^2+16*x*sqrt(16*x^2+1))+sqrt(1+64*x^2-16*x*sqrt(16*x^2+1)))'),
('A138413','A bisection','o',0,'(%s+%s)/2'%(FINE,FM)),('A138413','A bisection','o',1,'(%s-%s)/2'%(FINE,FM)),('A138413','A bisection','o',2,'(%s+%s)/2'%(FINE,FM)),('A138413','A bisection','o',-1,'(%s-%s)/2'%(FINE,FM)),
('A151341','xx','o',0,'1')]
out=open('raw_bisect.jsonl','w')
for a,frag,kind,off,x in J:
    r=D[a]; o=int(re.match(r'-?\d+',r['O'][0]).group()); t=terms(r)
    L=[(tg,y) for tg in('N','F','C') for y in r.get(tg,[]) if frag in y]
    if not L: print('no line',a); continue
    ser.setcap(2*len(t)+20); fresh()
    try:
        ast,pos,p=parse_prefix(x,['x'],[]); v=ev(ast,{'x':vx(),'__var__':'x'},{})
        o2=2*o+off; n2=2*len(t)-1
        b=[seq(kind,v.s,m) for m in range(o2,o2+n2)]
        ok=sum(b[2*i]==t[i] for i in range(len(t))); zero=all(b[2*i+1]==0 for i in range(len(t)-1))
        print(a,off,'terms',ok,'/',len(t),'other parity zero:',zero)
        if ok!=len(t) or not zero: continue
        low=[m for m in range(v.s.v,o2) if seq(kind,v.s,m)!=0]
        if low: print('  low terms',low); continue
        res=[]
        for nm,txt in pool[a]:
            pr=parse_rec(txt)
            if not pr: continue
            rec={2*k:p(fmpq_poly([fmpq(-off,2),fmpq(1,2)])) for k,p in pr[0].items() if k is not None}
            if None in pr[0]: print('  inhomogeneous'); continue
            signal.setitimer(signal.ITIMER_REAL,20)
            try: st=test(rec,kind,v.k,v.s,o2,[int(q) for q in b])
            finally: signal.setitimer(signal.ITIMER_REAL,0)
            print('  ',st[0],st[1],str(st[2])[:60])
            n0=None if st[1] is None else (st[1]-off+1)//2
            kk=max(k for k in pr[0] if k is not None)
            if st[0]=='PROVED': n0=max(n0,o+kk)
            res.append({'txt':txt,'rec':pr[1],'st':st[0],'n0':n0,'x':str(st[2]) if st[0]!='PROVED' else str([ (q-off)//2 for q in st[2]]),'info':dict(tag=L[0][0],line=L[0][1],used='a(n) = b(2n%+d), g.f. of b: %s'%(off,x),kind=kind,shift=0,bad=[],ok=ok,nt=len(t),cor={},lev=[],gens=len(GEN))})
        out.write(json.dumps({'id':a,'status':'done','res':res})+'\n')
    except (Fail,SFail,PE,ZeroDivisionError,IndexError,TO) as e: print(a,off,type(e).__name__,e)
