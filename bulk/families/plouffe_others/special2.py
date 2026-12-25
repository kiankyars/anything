import json
from prove import *
from sympy import bernoulli, divisor_sigma
mine=json.load(open('mine.json')); allrows=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/plouffe.tsv')]
res=[]
def ct(a,key):
    L=[r[2] for r in allrows if r[0]==a and key in r[2]]; assert len(L)==1,(a,key,len(L)); return L[0]
def rec(a,claim,st,conv,info,basis,method,n,seq=''):
    res.append(dict(id=a,st=st,conv=conv,info=info,off=entry(a)[2] if not seq else entry(seq)[2],n=n,basis=basis,claim=claim,method=method,seq=seq)); print(a,seq,st,conv,n)
def eqv(A,B):   # exact equality of two product-form values without sums, after Gamma reduction
    Q_=A*B.pow(-1); al=gamma_reduce(Q_.gam,Q_.pi)
    if Q_.ex!=0 or al is None: return False
    z=al*Q_.alg
    return z.sg==1 and not z.pr and not z.nd
# (a) zeros of E_k at i
for a,k,val in (('A001160',6,'1/504'),('A013961',14,'1/24'),('A013965',18,'43867/28728')):
    D,v,off=entry(a); assert off==1 and all(int(divisor_sigma(i+1,k-1))==x for i,x in enumerate(v))
    b=bernoulli(k); assert Fr(int(b.p),int(b.q))/(2*k)==Fr(val)
    if a=='A013965': assert Fr(int(b.p),int(b.q))/36==Fr(val)
    rec(a,ct(a,'exp(2*Pi*n)'),'PROVED','literal','E_%d(i)=0'%k,'name: sigma_%d(n)'%(k-1),'E_%d(tau) = 1-(2k/B_k)*Sum sigma_{k-1}(n) q^n is modular of weight k=%d for SL_2(Z), k = 2 mod 4, so tau=i gives E_k(i) = i^k E_k(i) = -E_k(i), E_k(i)=0; hence Sum sigma_{k-1}(n) exp(-2*Pi*n) = B_k/(2k) = %s'%(k,k,val),len(v))
T3=parse_claim('Pi^(1/4)/Gamma(3/4)')
inv8pi=parse_claim('1/(8*Pi)')
def squares(n): return [1 if i==0 else (2 if math.isqrt(i)**2==i else 0) for i in range(n)]
def mul(a,b,n): return [sum(a[j]*b[i-j] for j in range(i+1)) for i in range(n)]
N0=130
hq=[i if (i>0 and math.isqrt(i)**2==i) else 0 for i in range(N0)]   # sum k^2 q^(k^2)
DER='Theta(y)=theta_3(exp(-Pi*y)) satisfies Theta(1/y)=sqrt(y)*Theta(y); differentiating at y=1 gives Theta\'(1)=-Theta(1)/4, i.e. (q d/dq theta_3)(exp(-Pi)) = theta_3(exp(-Pi))/(4*Pi), theta_3(exp(-Pi)) = Pi^(1/4)/Gamma(3/4)'
def addpair(a,V,claimkey,basis,method,terms):
    """V: exact Val of Sum_{n>=off} a(n) exp(-n Pi)"""
    D,v,off=entry(a); ok=all(terms[off+i]==x for i,x in enumerate(v)); assert ok,(a,)
    c=ct(a,claimkey); R=parse_claim(rhs(c)); 
    def cl(R): 
        if eqv(R,V): return 'literal'
        if eqv(R,V*Val(ex=off)): return 'position'
        return None
    k=cl(R); assert k,(a,R.num().str(20),V.num().str(20))
    rec(a,c,'PROVED',k,'exact',basis,method,len(v))
    m=re.search(r'= (A\d{6})',c)
    if m:
        cc=m.group(1); r=[x for x in allrows if x[0]==cc and a in x[2]]
        if r:
            R2=parse_claim(re.sub(r'^Decimal expansion of\s*','',r[0][1]).strip().rstrip('.')); k2=cl(R2); assert k2
            rec(cc,r[0][2],'PROVED',k2,'exact',basis,method,len(v),a)
p=hq
for a,m in (('A347801',2),('A347802',3),('A347803',4)):
    p=mul(p,hq,N0); addpair(a,(T3*inv8pi).pow(m),'exp(n*Pi)','name',DER+'; the bracket is (1/2)*q*theta_3\'(q) = theta_3/(8*Pi)',p)
r2=mul(squares(N0),squares(N0),N0)
addpair('A111938',T3.pow(2)*inv8pi,'exp(n*Pi)','formula line (Somos): g.f. x*d/dx(theta_3(x)^2)/4',DER+'; so the sum is theta_3^2/(8*Pi)',[i*x//4 for i,x in enumerate(r2)])
# A186690: (1/2) q theta3'/theta3
s=squares(N0); d=[Fr(i*x,2) for i,x in enumerate(s)]; t=[]
for i in range(N0): t.append(d[i]-sum(t[j]*s[i-j] for j in range(i)))
addpair('A186690',inv8pi,'exp(n*Pi)','formula line: (1/2)*x*(d phi(x)/dx)/phi(x)',DER+'; so the sum is 1/(8*Pi)',t)
# A330373: q d/dq Prod(1+q^(2k+1))
_,h=series(chi(1),N0)
CH='H(q)=Product(1+q^(2k-1)) = q^(1/24)*g(tau), g = eta(2t)^2/(eta(t)*eta(4t)), g(-1/(4t)) = g(t), fixed point t=i/2, so g\'(i/2)=0 and (q dH/dq)(exp(-Pi)) = H(exp(-Pi))/24 = 2^(1/4)*exp(-Pi/24)/24'
addpair('A330373',parse_claim('(1/24)*exp(-Pi/24)*2^(1/4)'),'exp(n*Pi)','name: n times the number of self-conjugate partitions of n (= partitions into distinct odd parts)',CH,[i*x for i,x in enumerate(h)])
# H(exp(-Pi)) = 2^(1/4) exp(-Pi/24) by the general prover
print('chi check',prove(chi(1),1,parse_claim('2^(1/4)*exp(-Pi/24)'),0))
# A115607: (theta_2^4-theta_4^4+1)/24
F=(th2(1)**4-th4(1)**4+1)*Fr(1,24); _,c=series(F,N0); v0,_=series(F,3)
_,a2=series(th2(1)**4-th4(1)**4,N0); a2=[Fr(x)/24 for x in a2]; a2[0]+=Fr(1,24)
M4='formula line: g.f. (theta_2(q)^4-theta_4(q)^4+1)/24; theta_2(exp(-Pi)) = theta_4(exp(-Pi)) by the Jacobi imaginary transformation, so the value is 1/24'
addpair('A115607',parse_claim('1/24'),'exp(-Pi)^n','formula line: g.f. (theta_2(q)^4-theta_4(q)^4+1)/24',M4,a2)
addpair('A115607',parse_claim('1/24'),'exp(n*Pi)','formula line: g.f. (theta_2(q)^4-theta_4(q)^4+1)/24',M4,a2)
# singular moduli
o=arb  # numeric cross-check only
n=len(entry('A007096')[1])
rec('A007096',ct('A007096','sqrt(2))^(n-1)'),'PROVED','position1','k_2 = sqrt(2)-1','name: theta_3/theta_4','at -q the series is theta_4(q)/theta_3(q) = (1-k^2)^(1/4), q=exp(-Pi*sqrt(2)); Landen: k(q^2)=(1-k\'(q))/(1+k\'(q)) with q=exp(-Pi/sqrt(2)), k\'(exp(-Pi/sqrt(2))) = k(exp(-Pi*sqrt(2))) gives k=(1-k)/(1+k), k=sqrt(2)-1, 1-k^2 = 2*sqrt(2)-2',n)
n=len(entry('A128692')[1])
rec('A128692',ct('A128692','sqrt(3))^(n-1)'),'PROVED','position1','k_3^2 = (2-sqrt(3))/4','name: (theta_4/theta_3)^4','at -q the series is (theta_3/theta_4)^4 = 1/(1-k^2), q=exp(-Pi*sqrt(3)); the modular equation of degree 3, sqrt(k*l)+sqrt(k\'*l\')=1, at q=exp(-Pi/sqrt(3)) (l = k(q^3), k\' = l, l\' = k) gives k*k\'=1/4, k^2=(2-sqrt(3))/4 (k<k\'), 1/(1-k^2) = 4/(2+sqrt(3)) = 8-4*sqrt(3)',n)
json.dump(res,open('special2.json','w'),indent=0)
