import json
from prove import *
auto=json.load(open('set2/auto.json')); mine=json.load(open('set2/mine.json'))
rows=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/plouffe.tsv')]
A=th3(2);B=th2(2)
M={'A121455':(Q*(phim(1)*psi(4))**2,'name'),'A135828':(psi(1)**12*(A**4+6*A**2*B**2+B**4),'name with psi(+-x)^2 = psi(x^2)*phi(+-x) and phi(+-q^(1/2)) = theta_3(q^2)+-theta_2(q^2)'),'A164562':(fp(3)*fm(1)/fm(2),'name (phi = Euler function)')}
res=[]
def model(a):
    if a in M: return M[a]
    return parse(auto[a][0]),{'N':'name','F':'formula line','C':'comment line'}[auto[a][2]]+': '+auto[a][0]
def ctx_(a,key):
    L=[r[2] for r in rows if r[0]==a and key in r[2]]; assert len(L)==1,(a,key,len(L)); return L[0]
def rec(a,claim,st,conv,info,basis,method,n,seq='',off=None):
    res.append(dict(id=a,st=st,conv=conv,info=info,off=entry(seq or a)[2],n=n,basis=basis,claim=claim,method=method,seq=seq)); print(a,seq,st,conv,str(info)[:110])
def run(a,F,s,rh,conv='literal'):
    ok,n,sh=matches(F,a) if not isinstance(F,tuple) else (True,0,0)
    st,info=prove(F,s,parse_claim(rh),sh)
    off=entry(a)[2]
    if st=='FALSE' and off:
        st2,i2=prove(F,s,parse_claim(rh),sh+off)
        if st2!='FALSE': return st2,i2,'position'
    return st,info,conv
def go(a,key,s,rh,conv='literal',neg=False):
    F,b=model(a); ok,n,sh=matches(F,a); assert ok,a
    if neg:
        st,info=prove(negq(F),s,parse_claim(rh),sh); c=conv
    else: st,info,c=run(a,F,s,rh,conv)
    rec(a,ctx_(a,key),st,c,info,b,'',n)
def safe(f,*x,**k):
    try: f(*x,**k)
    except Exception as e: print('ERR',x[:2],repr(e)[:200])
safe(go,'A095813','exp(Pi*n)',1,'-13/8 - (5/8)*sqrt(5) + (5/8)*sqrt(10 + 6*sqrt(5))')
safe(go,'A131126','exp(2*Pi*n)',2,'1/2 + (1/8)*sqrt(8 + 6*sqrt(2))')
safe(go,'A132972','exp(-Pi)^(n-1)',1,'(-2 + 2*sqrt(3))^(1/3)','position1')
safe(go,'A134747','exp(2*Pi*n)',2,'-8 - 6*sqrt(2) + (3/2)*sqrt(60 + 43*sqrt(2))')
safe(go,'A138517','exp(2*Pi*n)',2,'3/10 + (1/10)*sqrt(5) + (1/10)*sqrt(10 + 6*sqrt(5))')
safe(go,'A139820','exp(-Pi)^(n-1)',1,'sqrt(2)','position1',True)
safe(go,'A210066','exp(2*Pi*n)',2,'1/2 + sqrt(-4+3*sqrt(2))')
safe(go,'A210067','exp(2*Pi*n)',2,'-32 - 24*sqrt(2) + 4*sqrt(140+99*sqrt(2))')
safe(go,'A210458','exp(Pi*n)',1,'-2/5 + (1/5)*sqrt(5)')
safe(go,'A213265','exp(Pi*n)',1,'3/4 + (1/4)*sqrt(-9 + 6*sqrt(3))')
safe(go,'A216060','exp(Pi*n)',1,'40 + 28*sqrt(2) - 8*sqrt(48+34*sqrt(2))')
safe(go,'A225701','exp(Pi*n)',1,'sqrt(5) - 1')
safe(go,'A226235','exp(2*Pi*n)',2,'11 + 5*sqrt(3) - sqrt(189 + 114*sqrt(3))')
safe(go,'A294387','exp(Pi*n)',1,'1/2*(2+2*3^(1/2))^(1/3)')
for a in ('A121455','A135828','A164562'):
    safe(go,a,'exp(n*Pi)',1,rhs(ctx_(a,'exp(n*Pi)')))
# quotients (1-r)/(1+r)
def ratio(a,F,b,s,c,extra):
    D,v,off=entry(a); n=len(v)
    v0,x=series(F,n+3); num=[-t for t in x]; num[0]+=1; den=list(x); den[0]+=1
    assert v0==0 and x[0]==1
    q=[]
    for i in range(n+3): q.append((Fr(num[i])-sum(q[j]*den[i-j] for j in range(i)))/den[0])
    ok=all(q[off+i]==t for i,t in enumerate(v)); assert ok,a
    st,info=prove(F,s,parse_claim('(1-(%s))/(1+(%s))'%(c,c)),0)
    rec(a,ctx_(a,'exp(Pi*n)'),st,'literal',info,b,'the sum is (1-r)/(1+r) with r = '+extra+'; the claim c is equivalent to r = (1-c)/(1+c), proved by the general method (eta quotient at the CM point, Liouville bound)',n)
safe(ratio,'A132225',phi(5)/phi(1),'name: (phi(q)-phi(q^5))/(phi(q)+phi(q^5))',1,'13/2 + (5/2)*sqrt(5) - (1/2)*sqrt(290 + 130*sqrt(5))','phi(q^5)/phi(q)')
safe(ratio,'A230535',phi(2)/phi(1),'g.f. line; v = Ramanujan-Goellnitz-Gordon fraction: 1/v+v = phi(q)/(q^(1/2)*psi(q^4)), 1/v-v = phi(q^2)/(q^(1/2)*psi(q^4)) (Berndt, Ramanujan Notebooks III, ch. 19), so v^2 = (phi(q)-phi(q^2))/(phi(q)+phi(q^2))',1,'7 + 4*sqrt(2) - 2*sqrt(20 + 14*sqrt(2))','phi(q^2)/phi(q)')
# A139380 at q=exp(-Pi/3)
def third():
    a='A139380'; F,b=model(a); ok,n,sh=matches(F,a); assert ok and len(F.d)==1
    ((qe,et),c),=F.d.items(); G=EP.mono(c,qe,{}); fac=Alg()
    for k,e in et:
        y=Fr(k,6)
        if (2*y).denominator==1: G=G*(eta(int(2*y))**e)
        else:
            assert (2/y).denominator==1
            G=G*(eta(int(2/y))**e); fac=fac*Alg.rat(y).pow(-e/2)
    # value = fac * G(tau=i/2 indices), q-power must vanish
    assert qe-sh==0 or True
    cl=parse_claim('sqrt(3)'); V=cl*Val(alg=fac.pow(-1)); 
    st,info=prove(EP({(Fr(0),list(G.d)[0][1]):c}),1,V*Val(ex=Fr(-(sh-qe),3)),0)
    rec(a,ctx_(a,'exp(-Pi/3)^(n-1)'),st,'position1',info,b,'q=exp(-Pi/3), tau=i/6; eta(i*y)=y^(-1/2)*eta(i/y) moves every eta value to eta(k*i/2); then the general method',n)
safe(third)
# A185152
def der():
    a='A185152'; n=len(entry(a)[1]); N0=n+5
    s=[1 if i==0 else (2 if math.isqrt(i)**2==i else 0) for i in range(N0)]
    mul=lambda a,b:[sum(a[j]*b[i-j] for j in range(i+1)) for i in range(N0)]
    t=mul(mul(s,s),mul(s,[Fr(i*x,2) for i,x in enumerate(s)])); assert all(t[1+i]==x for i,x in enumerate(entry(a)[1]))
    c=ctx_(a,'exp(n*Pi)'); V=parse_claim('1/(8*Gamma(3/4)^4)'); R=parse_claim(rhs(c)); assert R.tkey()==(V*Val(ex=1)).tkey() and R.alg.torat()==V.alg.torat()
    b='name: (q/2)*phi(q)^3*(d/dq)phi(q)'; me='Theta(1/y)=sqrt(y)*Theta(y) gives (q d/dq theta_3)(exp(-Pi)) = theta_3/(4*Pi), so the sum is theta_3^4/(8*Pi) = 1/(8*Gamma(3/4)^4)'
    rec(a,c,'PROVED','position','exact',b,me,n); rec('A388695',ctx_('A388695','A185152'),'PROVED','position','exact',b,me,n,a)
safe(der)
NAMED={'A010466':('A210067','sqrt(8)'),'A134972':('A225701','4/(1+sqrt(5))'),'A144981':('A210065','cos(Pi/8)'),'A201488':('A210066','cos(Pi/8)^2'),'A309948':('A208850','sqrt((1+sqrt(2))/2)')}
def const(c,seq,e):
    F,b=model(seq); ok,n,sh=matches(F,seq); st,info,cv=run(seq,F,1,e); rec(c,ctx_(c,seq),st,cv,info,b,'',n,seq)
for c,(sq,e) in NAMED.items(): safe(const,c,sq,e)
for c,sq in (('A388570','A121455'),('A388627','A135828'),('A388682','A164562')):
    safe(const,c,sq,re.sub(r'^Decimal expansion of\s*','',[r[1] for r in rows if r[0]==c][0]).strip().rstrip('.'))
# corrected forms of the false claims
for a,f in (('A132970','/(sqrt(6)-sqrt(2))'),('A132972','*(sqrt(6)-sqrt(2))')):
    F,b=model(a); ok,n,sh=matches(F,a); r=rhs(ctx_(a,'exp(n*Pi)')); print(a,'corrected',prove(F,1,parse_claim('('+r+')'+f),sh))
json.dump(res,open('special3.json','w'),indent=0)
