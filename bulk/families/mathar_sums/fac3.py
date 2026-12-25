from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
A='A091540'; e=ent[A]; T=terms(e); o=offs(e)
def f(n,s=0):
    u=Fr(3)**n*math.factorial(n); v=Fr(1)
    for j in range(1,n+1): v*=3*j-2
    return (u-3*v)/6
print(o,T[:5],[f(n) for n in range(o,o+5)])
for idx,(B,name,txt) in enumerate(pool):
    if B!=A: continue
    Pc,claim,rest,sh=parseP(txt); N=max(Pc)
    u=plaincomp(conv(Parser('3^n*n!/6').add(),None,Ctx())[0][1])
    v=dict(L=[ONE,lin(-3,2)],inh={},n0=1,J=1,P={i:p*fmpq(-1,2) for i,p in Pc.items()})
    ok=all(f(o+j)==t for j,t in enumerate(T))
    R,m,nb=decide(Pc,[v],[(u[0],u[1])])
    if R>0: nb=max(nb,maxroot(m[R])+1)
    top=max(nb,o+N)+R+3; st,ff=directP(Pc,lambda n:f(n),o,top)
    r=dict(id=A,idx=idx,claim=claim,sh=sh,rest=rest,line='a(n) = (fac3(3*n) - 3*fac3(3*n-2))/3! with fac3(3*n) := A032031(n)= n!*3^n and fac3(3*n-2) := A007559(n).',tag='F',R=R,nb=nb,start=st,top=top,fails=ff,J=[1],inh=[],plain=1,matched=len(T) if ok else 0,nt=len(T),deffail=[],cfg=(1,1),st='PROVED' if ok and not any(x>=nb for x in ff) else 'OPEN')
    print(idx,r['st'],R,nb,ff); open('r12_fac3.jsonl','a').write(json.dumps(r)+'\n')
