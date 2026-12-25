import json,re
from ep import *
M={}
def add(a,F,basis): M[a]=(F,basis)
t3=th3(1);N='name of the entry'
for a,k in {'A000132':5,'A000152':16,'A008451':7,'A008452':9,'A008453':11,'A276285':13,'A276286':14,'A276287':15,'A302856':32}.items():
    add(a,t3**k,'name: number of representations by %d squares, g.f. theta_3(q)^%d'%(k,k))
for i in range(4404,4426):
    k=i-4401; add('A%06d'%i,t3**(-k),'name: expansion of (Sum x^(n^2))^(-%d) = theta_3(x)^(-%d)'%(k,k))
kinds={'A000712':2,'A000716':3}
for i in range(23003,23011): kinds['A%06d'%i]=i-22999
for i in range(23011,23022): kinds['A%06d'%i]=i-22998
for a,k in kinds.items(): add(a,fm(1)**(-k),'name: partitions into parts of %d kinds, g.f. Product 1/(1-x^k)^%d'%(k,k))
D1=eta(1)**24
add('A000521',E4(1)**3/D1,'name: j = E_4^3/Delta')
add('A000594',D1,'name: tau(n), Delta = eta(q)^24')
add('A001940',(fm(4)/fm(1))**6,'g.f. line: Product (1-x^k)^(-c(k)), c = 6,6,6,0,...')
add('A001941',(fm(4)/fm(1))**7,'g.f. line: Product (1-x^k)^(-c(k)), c = 7,7,7,0,...')
add('A002470',t3**14*(eta(1)*eta(4)/eta(2)**2)**24,'formula line: rho^7*(eta(q)*eta(q^4)/eta(q^2)^2)^24, rho = theta_3^2')
add('A002483',2*eta(8)**3,'formula line (Somos): g.f. 2*x*Product (1-x^(8*k))^3')
add('A004024',4*fm(4)**4/fm(1),'comment line: 4*eta(32z)^4/eta(8z)')
add('A005869',2*psi(1)**3,'Mathematica line: 2*(QP[q^2]^2/QP[q])^3 = 2*psi(q)^3')
add('A005877',4*fm(2)**3*fm(4)**2/fm(1)**2,'Mathematica line: 4*(QP[q^2]^3*QP[q^4]^2)/QP[q]^2')
add('A005878',8*psi(1)**3,'formula line: theta_2^3; program 8*(eta(x^2)^2/eta(x))^3')
add('A005880',2*psi(1)**4,'name: the coset D_4+(1/2,1/2,0,0) has theta series theta_2(q)^2*theta_3(q)^2/2 = 2*q^(1/2)*psi(q)^4')
add('A005884',2*fm(2)**3*fm(4)**2/fm(1)**2,'Mathematica line: 2*QP[q^2]^3*QP[q^4]^2/QP[q]^2')
add('A005886',4*psi(1)**3,'Mathematica line: 4*(QP[q^2]^2/QP[q])^3')
A12=(eta(1)/eta(2))**12
add('A007247',A12+64/A12,'program line (Somos): A + 64*x/A, A = (eta(x)/eta(x^2))^12')
add('A007248',(eta(1)/eta(4))**8 if False else (fm(1)/fm(4))**8*EP.mono(1,Fr(-1,2)*0,{})+8*EP.mono(1,1,{}),'x')
add('A007267',(A12+64/A12)**2,'program line (Somos): (A + 64*x/A)^2, A = (eta(x)/eta(x^2))^12')
A=th3(2);B=th2(2)
add('A008428',A**6+15*A**4*B**2+15*A**2*B**4+B**6,'name: D_6 = even sublattice of Z^6, theta = (theta_3^6+theta_4^6)/2 in powers of q^2')
D4=A**4+6*A**2*B**2+B**4
for a,k in {'A008660':4,'A008661':5,'A008662':6}.items(): add(a,D4**k,'name: theta series of D_4^%d, theta(D_4) = (theta_3^4+theta_4^4)/2 in powers of q^2'%k)
for a,k in {'A008439':5,'A008440':6,'A014787':12,'A226252':7,'A226253':9,'A226254':10,'A226255':11,'A287990':36,'A287991':48}.items():
    add(a,psi(1)**k,'name: psi(q)^%d, i.e. (theta_2(q^(1/2))/(2*q^(1/8)))^%d'%(k,k))
add('A014452',phi(1)*ca(2),'name: x^2 + 2*(y^2+y*z+z^2), theta = theta_3(q)*a(q^2)')
add('A022065',th2(1)**12+th3(1)**12,'name: D_12^* = Z^12 union (Z^12 + (1/2,...,1/2)), theta = theta_3^12+theta_2^12')
add('A004533',(th2(1)**12+th3(1)**12+th4(1)**12)*Fr(1,2),'formula line: (theta2^12+theta3^12+theta4^12)/2')
add('A029594',phi(1)*phi(2)*phi(3),'name: x^2+2*y^2+3*z^2')
add('A029595',phi(1)*(phi(2)*phi(10)+th2(2)*th2(10)),'name: x^2 + (2*y^2+2*y*z+3*z^2); 2*(2y^2+2yz+3z^2) = (2y+z)^2+5z^2')
add('A035150',D1**4,'name'); add('A035190',D1**5,'name')
add('A035363',1/fm(2),'name: Product 1/(1-x^(2k))'); add('A035444',1/fm(4),'name: Product 1/(1-x^(4k))'); add('A035457',fm(4)/fm(2),'name: Product 1/(1-x^(4k+2))')
S3=(A**7*B+7*A**5*B**3+7*A**3*B**5+A*B**7)*Fr(1,2)
add('A045823',S3,'formula line: (theta_3(q)^8-theta_4(q)^8)/(32*q) = Sum sigma_3(2n+1) q^(2n)')
add('A318937',16*S3,'name: 16*sigma_3(2n+1)')
add('A089798',th4(2),N); add('A089799',2*psi(1),N); add('A089800',2*psi(2),N)
add('A092924',(21*negq(E4(1))-16*E4(2))*Fr(1,5),'formula line: (21*E_4(-q)-16*E_4(q^2))/5')
add('A096960',(th3(1)**4+th2(1)**4)*th2(Fr(1,2))**8*Fr(1,256),'Mathematica line (Somos): (theta_3^4+theta_2^4)*theta_2(q^(1/2))^8/256')
add('A096961',(E4(1)**2-E4(2)**2)*Fr(1,480),'formula line: (E_8(q)-E_8(q^2))/480, E_8 = E_4^2')
add('A100535',2*fm(2)**2*fm(8)**2/(fm(1)**5*fm(4)),'formula line (Somos): q^(-11/24)*2*eta(q^2)^2*eta(q^8)^2/(eta(q)^5*eta(q^4))')
add('A112604',phi(3)*psi(2),N); add('A112610',phi(1)**2*psi(1)**2,N)
add('A127391',th2(4)/th3(4),'name: theta_2/theta_3 in powers of q^(1/4)')
add('A169784',phi(1)**2*phi(5),N); add('A182803',fm(8)**8/fm(1),'8-cores: Product (1-x^(8k))^8/(1-x^k)'); add('A182805',fm(10)**10/fm(1),'10-cores: Product (1-x^(10k))^10/(1-x^k)')
add('A182818',fm(2)/fm(1)**3,'name with sigma(2n) = 3*sigma(n)-2*sigma(n/2)'); add('A182820',fm(2)**3/fm(1)**7,'name with sigma(4n) = 7*sigma(n)-6*sigma(n/2)')
add('A283120',fm(2)**7/fm(1)**15,'name with sigma(8n) = 15*sigma(n)-14*sigma(n/2)')
add('A283163',fm(1)**7/fm(2)**3,'name with sigma(4n) = 7*sigma(n)-6*sigma(n/2)'); add('A283168',fm(1)**15/fm(2)**7,'name with sigma(8n) = 15*sigma(n)-14*sigma(n/2)')
add('A192096',2*(fm(2)/fm(1))**2,'g.f. line: 2*Product (1+x^k)^2'); add('A219601',fm(6)/fm(1),N)
add('A236926',phi(1)**3*phi(3),N); add('A236928',phi(1)**3*phi(2),N); add('A236929',phi(1)**2*phi(5)**2,N); add('A236930',phi(1)**3*phi(5),N)
add('A239052',3*psi(1)**4,'name: sigma(4n-2) = 3*sigma(2n-1), Sum sigma(2n+1)q^n = psi(q)^4'); add('A239053',4*(psi(1)*psi(2))**2,'name: sigma(4n-1); g.f. of A097723: (psi(x)*psi(x^2))^2')
add('A246584',1/(th4(1)*th4(2)),'overcubic partitions: Product (1+x^k)(1+x^(2k))/((1-x^k)(1-x^(2k)))')
add('A265256',chi(3)/chi(1)/fm(1),'program line: Product (1+x^(6k-3))/((1+x^(2k-1))*(1-x^k))')
add('A273226',psim(1)**(-3),'name: cube of g.f. of A006950 = 1/psi(-q)')
lam4=lam(1); add('A290404',(1-lam4+lam4*lam4)**3,N)
add('A293422',fm(2)*fm(3)**2*fm(12)**2/(fm(1)**2*fm(6)),'g.f. line: q*Product (1-q^(2k))(1-q^(3k))^2(1-q^(12k))^2/((1-q^k)^2(1-q^(6k)))')
add('A299473',3/fm(1),N); add('A299474',4/fm(1),N)
D2=eta(1)**24
add('A319306',(7*th4(1)**20*th2(1)**8+7*th4(1)**24*th2(1)**4+2*th4(1)**28)/(2*eta(2)**48),'name with delta = eta(q^2)^24 at q = exp(Pi i t)')
add('A319822',phi(1)*phi(2)*phi(5)**2,N); add('A320069',1/(phi(1)*phi(2)),N); add('A320070',1/(phi(1)*phi(2)*phi(3)),N); add('A320239',phi(1)*phi(3)*phi(5),N)
Ah=eta(1)*eta(3)/(eta(4)*eta(12)); add('A058584',Ah-4/Ah,'formula line: A - 4*q/A, A = q^(1/2)*eta(q)*eta(q^3)/(eta(q^4)*eta(q^12))')
Ah=(eta(3)*eta(4)/(eta(1)*eta(12)))**2; add('A112162',Ah-1/Ah,'formula line: A - q/A, A = q^(1/2)*(eta(q^3)*eta(q^4)/(eta(q)*eta(q^12)))^2')
Ah=eta(4)*eta(5)/(eta(1)*eta(20)); add('A112180',Ah-1/Ah,'formula line: A - q/A, A = q^(1/2)*eta(q^4)*eta(q^5)/(eta(q)*eta(q^20))')
add('A107080',(eta(2)**2/(eta(1)*eta(4)))**24-24,'program line (Somos): (eta(x^2)^2/(eta(x)*eta(x^4)))^24 - 24*x')
# 4C in powers of q (theta at nome q^(1/2)): 16/lambda - 8 at nome q^(1/2): (eta(q^(1/2))/eta(q^2))^8+8 ; use theta_3(q^(1/2))=A+B, theta_2(q^(1/2))^2 = 2 theta_2(q) theta_3(q)
k_=th2(1)**2/th3(1)**2
add('A007248',4*(k_+1/k_),'formula line (Somos): 4*q^(1/2)*(k(q)+1/k(q)), k = theta_2^2/theta_3^2')
def fit(a,w,maxd=None):
    D,v,off=entry(a); d=w//2+1
    bas=[th3(1)**(2*w-4*j)*(th2(1)**4*Fr(1,16))**j for j in range(d)]
    ser=[series(b,d)[1] if False else None for b in bas]
    F=EP({}); S=[]
    for j,b in enumerate(bas):
        v0,c=series(b,d+1); S.append([Fr(0)]*int(v0)+c)
    rem=[Fr(v[i]) if i<len(v) else 0 for i in range(d)]
    for j in range(d):
        c=rem[j]/S[j][j]
        F=F+c*bas[j]
        rem=[rem[i]-c*S[j][i] for i in range(d)]
    return F
for a,w in (('A047626',7),('A239917',8),('A006914',6)):
    try: add(a,fit(a,w),'comment line: the theta series lies in M_%d(Gamma_1(4)) = polynomials of weight %d in theta_3(q)^2 and theta_2(q)^4; fixed by the first %d coefficients'%(w,w,w//2+1))
    except Exception as e: print(a,e)
if __name__=='__main__':
    bad=[]
    for a,(F,b) in M.items():
        try: ok,n,sh=matches(F,a)
        except Exception as e: ok,n,sh=False,0,repr(e)
        if not ok: bad.append((a,n,str(sh)))
    print(len(M),'bad:',bad)
    res=json.load(open('auto.json')); mine=json.load(open('mine.json'))
    ids=sorted(set(r[0] for r in mine)); print('unmodelled:',[a for a in ids if a not in M and a not in res])
