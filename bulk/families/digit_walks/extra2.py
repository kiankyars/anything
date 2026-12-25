import json,re,itertools
from fractions import Fraction as Fr
from math import comb,factorial
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    from extra import emp,mac,terms,OUT
want=['A140901','A140925','A140934','A140935','A140938']; E={}
for l in open('/workdir/oeis/all.jsonl'):
    if l[2:9] in want: a,t=json.loads(l); E[a]=t
AB={'A140901':(3,5),'A140925':(2,10),'A140934':(2,11),'A140935':(3,11),'A140938':(6,11)}
FR='S. Fried noted in A140901 (Oct 18 2023) that the plane-partition product formula applies to A140901-A140943; what is proved here is that the "empirical" product equals that classical formula for all parameters.'
res=[]
def add(a,claim,ok,method,note,S,m): res.append(dict(id=a,family='digit_walks',status='PROVED' if ok else 'FALSE',claim=claim,basis='NAME (plane partitions in a box; MacMahon)' if a!='A140925' else 'comment "Number of 2 X 10 matrices ..." (NAME gives a closed form, which was checked too)',method=method,terms_checked=len(S),terms_matched=m,note=note))
def gfcheck(a,num,k,deg): # A(x)*(1-x)^k == num, a(n) polynomial of degree k-1
    vals=[a(n) for n in range(k)]
    co=[(-1)**i*comb(k,i) for i in range(k+1)]
    return [sum(co[i]*vals[m-i] for i in range(m+1)) for m in range(k)]==[Fr(x) for x in num]+[0]*(k-len(num))
def num(l):
    from barker import ev
    return ev(l).c
for a in want:
    t=E[a]; S=terms(t); A,B=AB[a]; f=lambda n,A=A,B=B: mac(A,B,n)
    m=sum(f(n)==x for n,x in enumerate(S)); assert m==len(S),a
    L=[l for l in t.get('F',[])+t.get('C',[]) if re.search(r'mpirical',l)]; assert len(L)==1
    mm=re.search(r'[Ss]et p,q,r to n,(\d+),(\d+) \(in any order\) in s=p\+q\+r-1; a\(n\) = [Pp]roduct',L[0]); assert (int(mm.group(1)),int(mm.group(2)))==(B,A)
    chk=all(emp(*w)==S[n] for n in range(min(len(S),12)) for w in itertools.permutations((n,A,B))); assert chk
    add(a,L[0],True,'formula reduced to MacMahon box formula by an explicit product identity, valid for all p,q,r in every order','METHOD.md part 3. '+FR,S,m)
# A140901 g.f.
S=terms(E['A140901']); L=[l for l in E['A140901']['F'] if 'G.f.' in l][0]
n1=[1,40,400,1456,2212,1456,400,40,1]; assert '(1 + 40*x + 400*x^2 + 1456*x^3 + 2212*x^4 + 1456*x^5 + 400*x^6 + 40*x^7 + x^8)/(1-x)^16' in L
add('A140901',L,gfcheck(lambda n: mac(3,5,n),n1,16,15),'a(n)=prod_{i<=3,j<=5}(n+i+j-1)/(i+j-1) is a polynomial of degree 15, so the g.f. is N(x)/(1-x)^16 with N determined by 16 exact coefficients','',S,len(S))
# A140934
t=E['A140934']; S=terms(t); f=lambda n: mac(2,11,n); A1=t.get('C',[])+t['F']
g=[l for l in A1 if 'G.f. conjectured' in l][0]; n2=[1,55,825,4950,13860,19404,13860,4950,825,55,1]
assert '(1 + 55*x + 825*x^2 + 4950*x^3 + 13860*x^4 + 19404*x^5 + 13860*x^6 + 4950*x^7 + 825*x^8 + 55*x^9 + x^10)/(1 - x)^23' in g
P='polynomial identity of degree at most 23 checked at 30 integer points'
add('A140934',g,gfcheck(f,n2,23,22),'a(n) is a polynomial of degree 22, so the g.f. is N(x)/(1-x)^23 with N determined by 23 exact coefficients','',S,len(S))
c=[l for l in A1 if '12th column' in l][0]
add('A140934',c,all(Fr(comb(n+11,11)*comb(n+12,11),12)==f(n) for n in range(30)),P,'a(n)=A001263(n+12,12); the diagonal statement follows from the symmetry of A001263',S,len(S))
c=[l for l in A1 if 'binomial(n+11,11)^2' in l][0]
add('A140934',c,all(Fr(n+12,12*n+12)*comb(n+11,11)**2==f(n) for n in range(30)),P,'',S,len(S))
c=[l for l in A1 if 'Product_{i=1..11} A002378(n+i)/A002378(i)' in l][0]
def pr(n):
    v=Fr(1)
    for i in range(1,12): v*=Fr((n+i)*(n+i+1),i*(i+1))
    return v
add('A140934',c,all(pr(n)==f(n) for n in range(30)),P,'',S,len(S))
# sums: 1/a(n)=K/((n+1)(n+12)prod_{i=2..11}(n+i)^2)
K=factorial(11)*factorial(12); mult={i:(1 if i in(1,12) else 2) for i in range(1,13)}
assert all(Fr((n+1)*(n+12)*__import__('math').prod((n+i)**2 for i in range(2,12)),K)==f(n) for n in range(30))
A_={};B_={}
for i in range(1,13):
    h=Fr(K); dl=Fr(0)
    for j in range(1,13):
        if j!=i: h/=Fr(j-i)**mult[j]; dl-=Fr(mult[j],j-i)
    if mult[i]==1: A_[i]=h; B_[i]=Fr(0)
    else: B_[i]=h; A_[i]=h*dl
assert all(sum(A_[i]/(n+i)+B_[i]/Fr(n+i)**2 for i in A_)==1/f(n) for n in range(40)) and sum(A_.values())==0
r=-sum(A_[i]*sum(Fr(1,m) for m in range(1,i)) for i in A_)-sum(B_[i]*sum(Fr(1,m*m) for m in range(1,i)) for i in A_); p2=sum(B_.values())/6
print('sum 1/a =',r,'+',p2,'pi^2')
c=[l for l in A1 if 'Sum_{n>=0} 1/a(n)' in l][0]; assert '3538258540001/8820 - 40646320*Pi^2' in c
add('A140934',c,(r,p2)==(Fr(3538258540001,8820),-40646320),'exact partial fractions; sum = rational + rational*Pi^2 with exact coefficients','',S,len(S))
sg=lambda i:(-1)**i
r2=sum(A_[i]*sg(i)*-sum(Fr(sg(m),m) for m in range(1,i)) for i in A_)+sum(B_[i]*sg(i)*-sum(Fr(sg(m),m*m) for m in range(1,i)) for i in A_)
lg=sum(-A_[i]*sg(i) for i in A_); pi2=sum(-B_[i]*sg(i) for i in A_)/12
print('alt sum =',r2,'+',lg,'log2 +',pi2,'pi^2')
c=[l for l in A1 if '(-1)^n/a(n)' in l][0]; assert '1678950598/2205 - 23068672*log(2)/21' in c
add('A140934',c,(r2,lg,pi2)==(Fr(1678950598,2205),Fr(-23068672,21),0),'exact partial fractions; sum = rational + rational*log 2 + rational*Pi^2 with exact coefficients','',S,len(S))
print([(x['id'],x['status'],x['claim'][:60]) for x in res])
base=[json.loads(x) for x in open(OUT)]; base=[x for x in base if x['id'] not in want]
for x in base:
    if x['id'].startswith('A1409') and 'S. Fried' not in x['note']: x['note']+=' '+FR
open(OUT,'w').write(''.join(json.dumps(x,ensure_ascii=False)+'\n' for x in base+res)); print('written',len(base)+len(res))
