import sys,time
from prove import *
import manual
from manual import fit
auto=json.load(open('auto.json')); mine=json.load(open('mine.json'))
def model(a):
    if a in manual.M: return manual.M[a]
    return parse(auto[a][0]),{'N':'name','F':'formula line','C':'comment line'}[auto[a][2]]+': '+auto[a][0]
res=[]
def rec(a,claim,st,conv,info,basis,method,n,note=''):
    res.append(dict(id=a,st=st,conv=conv,info=info,off=entry(a)[2],n=n,basis=basis,claim=claim,method=method,note=note)); print(a,st,conv,str(info)[:150])
def claimtext(a,key):
    L=[r[2] for r in mine if r[0]==a and key in r[2]]
    assert len(L)==1,(a,key,len(L)); return L[0]
def go(a,key,s,rhs_,conv='literal',neg=False):
    F,b=model(a); ok,n,sh=matches(F,a); assert ok
    if neg: F=negq(F)
    st,info=prove(F,s,parse_claim(rhs_),sh)
    if st=='FALSE':
        off=entry(a)[2]
        st2,info2=prove(F,s,parse_claim(rhs_),sh+off) if off else (st,info)
        if st2!='FALSE': st,info,conv=st2,info2,'position'
    rec(a,claimtext(a,key),st,conv,info,b,'',n)
go('A005798','2*Pi*n',2,'17/16 - 3*sqrt(2)/4')
go('A007096','exp(-Pi)^(n-1)',1,'2^(1/4)','position1')
go('A007096','exp(-2*Pi)^(n-1)',2,'1/2*(8+6*2^(1/2))^(1/4)','position1')
go('A014969','2*Pi*n',2,'(1/4)*sqrt(8 + 6*sqrt(2))')
go('A014972','exp(-2*Pi)^(n-1)',2,'-16+12*2^(1/2)','position1',True)
go('A115977','exp(-2*Pi)^n',2,'17 - 12*sqrt(2)')
go('A123649','exp(Pi*n)',1,'7/4 + (3/4)*sqrt(3) - (1/4)*sqrt(72 + 42*sqrt(3))')
go('A127391','exp(Pi*(n-1))',1,'3 + 2*sqrt(2) - 2*sqrt(4 + 3*sqrt(2))','position1')
for a,r in {'A128636':'-(3/8)*sqrt(3) + (3/8)*sqrt(9 + 6*sqrt(3))','A128637':'9 + 3*sqrt(3) - 3*sqrt(9+6*sqrt(3))','A128639':'1/3 + (1/9)*sqrt(3) + (1/9)*sqrt(9+6*sqrt(3))','A128640':'1/3 + (2/9)*sqrt(3) - (2/9)*sqrt(6)*3^(1/4)','A128641':'2/3 - (2/9)*sqrt(3) + (2/9)*sqrt(6)*3^(1/4)','A128642':'-2 - 2*3^(1/2) + 2*6^(1/2)*3^(1/4)','A128643':'1/4 + (1/8)*sqrt(3) + (1/8)*sqrt(9+6*sqrt(3))'}.items():
    go(a,'2*Pi*n',2,r)
go('A128692','exp(-2*Pi)^(n-1)',2,'-16+12*2^(1/2)','position1')
go('A132136','2*Pi*n',2,'-1/2 + (3/8)*sqrt(2)')
go('A134746','2*Pi*n',2,'34 + 24*sqrt(2) - 4*sqrt(140 + 99*sqrt(2))')
go('A141094','exp(-Pi)^(n-1)',1,'(-2+2*3^(1/2))^(1/3)','position1',True)
# A286329 : inverse of A007267
F,b=model('A007267'); st,info=prove(F,2,parse_claim('648'),0)
v=entry('A286329')[1]; w=entry('A007267')[1]
inv=[]; 
for i in range(min(len(v),len(w))): inv.append((1 if i==0 else 0)-sum(inv[j]*w[i-j] for j in range(i)))
ok=inv==v[:len(inv)]; print('A286329 inverse ok',ok,len(inv),entry('A286329')[2],info)
rec('A286329',claimtext('A286329','2*Pi*n'),st if ok else 'OPEN','literal',info,'name: convolution inverse of A007267, whose g.f. is (A+64/A)^2, A = (eta(tau)/eta(2tau))^12','inverse',len(inv),'')
# Glaisher U, J: V(q) = theta_3(q)^2*(eta(2tau)eta(4tau))^8
V=th3(1)**2*(eta(2)*eta(4))**8
ok,n,sh=matches(V,'A002611'); print('A002611',ok,n,sh)
def fitc(c,w):
    d=w//2+1; bas=[th3(1)**(2*w-4*j)*(th2(1)**4*Fr(1,16))**j for j in range(d)]; S=[]
    for j,x in enumerate(bas):
        v0,cc_=series(x,d+1); S.append([Fr(0)]*int(v0)+cc_)
    rem=[Fr(x) for x in c[:d]]; F=EP({})
    for j in range(d):
        k=rem[j]/S[j][j]; F=F+k*bas[j]; rem=[rem[i]-k*S[j][i] for i in range(d)]
    return F
_,vc=series(V,400); vc=[0,0]+vc   # V = q^2+...
U=[vc[2*n]+16*vc[n] for n in range(60)]; J=[64*vc[n]-Fr(vc[4*n],4) for n in range(60)]
for a,c in (('A002612',U),('A002613',J)):
    pub=entry(a)[1]; ok0=[Fr(x) for x in pub]==[Fr(x) for x in c[1:len(pub)+1]]
    F=fitc(c,9); ok,n,sh=matches(F,a); r=rhs(claimtext(a,'n'))
    st,info=prove(F,1,parse_claim(r),sh); conv='literal'
    if st=='FALSE': st,info=prove(F,1,parse_claim(r),sh+1); conv='position'
    print(a,'definition reproduces terms',ok0,'fit',ok,n,sh)
    if ok0 and ok: rec(a,claimtext(a,'n'),st,conv,info,'formula lines of A002612/A002613, A002609 and A002611 (Irvine): V = theta_3^2*(eta(2t)*eta(4t))^8, U(n) = V(2n)+16*V(n), J(n) = 64*V(n)-V(4n)/4','fit9',n)
# A052241: square is A007247
F,b=model('A007247'); a='A052241'; w=entry(a)[1]; u=entry('A007247')[1]
sq=[sum(w[j]*w[i-j] for j in range(i+1)) for i in range(min(len(w),len(u)))]
_,ser=series(F,len(w)); 
sqw=[sum(w[j]*w[i-j] for j in range(i+1)) for i in range(len(w))]; print('A052241 square = A+64q/A:',sqw==[int(x) for x in ser],len(w))
r=rhs(claimtext(a,'n')); Vv=parse_claim(r).pow(2); ok,n,sh=matches(F,'A007247')
st,info=prove(F,1,Vv,sh); rec(a,claimtext(a,'n'),st if sqw==[int(x) for x in ser] else 'OPEN','literal',info,'program line (Somos): sqrt(A+64*x/A), A = (eta(x)/eta(x^2))^12','sqrt',len(w))
json.dump(res,open('special.json','w'),indent=0)
