from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
CL={
'A050181':(['(binomial(6*n+3,3*n)-binomial(2*n+1,n))/(6*n+3)','binomial(6*n+5,3*n+1)/(6*n+5)','binomial(6*n+7,3*n+2)/(6*n+7)'],'a(n) = (1/(2*n+3))*(binomial(2*n+3, n) - binomial((2*n/3)+1, n/3)) if 3|n; = (1/(2*n+3))*binomial(2*n+3, n) otherwise.'),
'A046633':(['(5^(3*n+2)+6)/31','(5^(3*n+3)+30)/31','(5^(3*n+4)+26)/31'],'31*a(n) = 5^(n+2)+2*b(n), where b(n)=3 if n==0 (mod 3), b(n)=15 if n==1 (mod 3) and b(n)=13 if n==2 (mod 3)'),
'A004395':(['((2*n)!/(4^n*n!))^2*n!*8^n','(2*n)!*(2*n+1)!/(16^n*n!)*8^n','((2*n+1)!/(4^n*n!))^2*n!*8^n'],'G.f.: hypergeom([1/2, 1/2, 1, 1], [], 8*x^3) + x*hypergeom([1/2, 1, 1, 3/2], [], 8*x^3) + x^2*hypergeom([1, 1, 3/2, 3/2], [], 8*x^3). - _Robert Israel_, Aug 05 2020 (coefficients read off for n mod 3)'),
}
def workcls(A,idx,txt,e,fs,line,maxJ,tl):
    Pc,claim,rest,sh=parseP(txt); T=terms(e); o=offs(e); d=len(fs); X=[flat(Parser(f).add()) for f in fs]
    f=lambda n: ev(X[n%d],{'n':Fr(n//d)})
    bad=[o+j for j,v in enumerate(T[:60]) if f(o+j)!=v]
    if len(bad)>2 or (bad and max(bad)>o+3): return dict(id=A,idx=idx,st='OPEN',claim=claim,why='mismatch %s'%bad[:5])
    r=prove2(None,Pc,maxJ,tl,cfgs=((d,1),),cls=X); val={}
    def a(n): return Fr(T[n-o]) if n in bad else f(n)
    N=max(i for i in Pc if i is not None); top=max(r['top'],o+N,(max(bad) if bad else 0)+N+1)+3
    st,ff=directP(Pc,a,o,top); lim=max(max(d*nb+rr for rr,R,nb in r['res']),(max(bad) if bad else 0)+N+1)
    rr=dict(id=A,idx=idx,claim=claim,sh=sh,rest=rest,line=line,tag='F',R=max(x[1] for x in r['res']),nb=lim,start=st,top=top,fails=ff,J=r['J'],inh=[],plain=r['np'],matched=len(T[:60])-len(bad),nt=len(T[:60]),deffail=bad,cfg=(d,1),defsh=0)
    return dict(rr,st='FALSE?' if ff and max(ff)>=lim else 'PROVED')
out=open('r11_cls.jsonl','a')
for idx,(A,name,txt) in enumerate(pool):
    if A in CL:
        try: r=workcls(A,idx,txt,ent[A],CL[A][0],CL[A][1],4,8)
        except (Fail,TO) as x: r=dict(id=A,idx=idx,st='OPEN',why=repr(x))
        out.write(json.dumps(r)+'\n'); print(A,idx,r['st'],r.get('why',''),r.get('fails'))
