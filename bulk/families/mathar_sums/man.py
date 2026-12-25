from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/workdir/pools/mathar.tsv')]
# manual transcriptions of the definition in the entry: id -> (formula, line of the entry it transcribes)
MAN={
'A001338':('-1+Sum_{k=1..n} (k-1)!*binomial(n,k)','NAME'),
'A051195':('C(2*n+2,n)-(1+(-1)^n)/2*C(n+1,floor(n/2))','C(2n+2, n)-[n even]*C(n+1, n/2). - _Ralf Stephan_'),
'A121639':('n*a(n-1)+(n-1)!-(n-3)!','a(1)=0, a(2)=1, a(3)=5, a(n)=na(n-1)+(n-1)!-(n-3)! for n>=4.'),
'A112849':('1+(1/2)*binomial(2*n-1,n-1)+(1/2)*binomial(2*n-1,n)','|C(C_2n)| = 1 + (1/2)*binomial(2*n-1, n-1) + (1/2)*binomial(2*n-1, n), n > 1.'),
'A139262':('((n+1)*binomial(2*n,n)-4^n)/2','2*a(n) = (n+1)*A000984(n) - 4^n. - _J. M. Bergot_'),
'A001900':('2^n*(floor(n/2))!*(floor((n+1)/2))!','a(n) = 2^n * A010551(n) = 2^n * [n/2]! * [(n+1)/2]!. - _Ralf Stephan_'),
'A026021':('binomial(n,floor(n/2))-binomial(n,floor(n/2)-3)','a(n) = binomial(n, floor(n/2)) - binomial(n, floor(n/2)-3).'),
'A110707':('2*Sum_{k=0..n-1} binomial(n-1,k)^3+2*Sum_{k=0..n} binomial(n,k)^3','a(n) = 2*A000172(n-1)+2*A000172(n) - _Mark van Hoeij_, Jul 14 2010 (A000172(n) = Sum_{k=0..n} binomial(n,k)^3)'),
'A006343':('Sum_{k=0..floor((n-1)/2)} binomial(n+1,k)*binomial(2*n-3*k-2,n-2*k-1)/(n-k)','a(n-1) = Sum (n-k-1)^(-1)*binomial(n, k)*binomial(2*n-3*k-4, n-2*k-2); k = 0..[ (n-2)/2 ], n >= 3.'),
'A155587':('1+Sum_{k=0..n-1} binomial(2*k,k)/(k+1)','a(n) = 1 + Sum_{k=0..n-1} A000108(k).'),
'A152661':('B:2*n!^2*binomial(2*n-2,n);n!*(n+1)!*binomial(2*n,n-1)','a(2n) = 2*(n!)^2*binomial(2*n-2,n); a(2n+1) = n!*(n+1)!*binomial(2n,n-1).'),
'A116637':('B:2*(3*n)!/(n!*(2*n+1)!);2*(3*n+1)!/((n+1)!*(2*n+1)!)','a(2*n+1) = 2*(3*n+1)!/((n+1)!*(2*n+1)!) = 2*A006013(n), with a(0)=1 and a(2*n+2) = 2*(3*n+3)!/((n+1)!*(2*n+3)!) = 2*A001764(n+1).'),
'A158498':('0','x'),
}
def W(m,j,ws):
    u='2*k+%d'%j
    return 'Sum_{k=0..floor((n-%d)/2)} binomial(n-%d,%s)*(%s)'%(m+j,m,u,'+'.join('%d*binomial(%s,k-%d)'%(w,u,s) for s,w in enumerate(ws) if w).replace('+-','-'))
w_='NAME (walks: the count is a coefficient of (x+1/x)^r*(x+1+1/x)^(n-r))'
for A,m,j,ws in [('A025180',1,1,[1,1]),('A025181',1,2,[1,1]),('A025182',1,3,[1,1]),('A026070',2,1,[1,2,1]),('A026071',2,2,[1,2,1]),('A026083',3,1,[6,2]),('A026084',3,0,[3,4,1]),('A026085',3,1,[4,3,1]),('A026086',3,0,[1,3,3,1]),('A026087',3,1,[1,3,3,1]),('A026328',0,3,[1,0,0,-1]),('A026329',0,4,[1,0,0,-1])]:
    MAN[A]=(W(m,j,ws),w_ if A not in('A026328','A026329') else 'NAME (reflection principle: trinomial coefficient [x^j](x+1+1/x)^n minus the one for the reflected start)')
for A,s in (('A005560',2),('A005561',3),('A005562',4)):
    a=s+1; N='n' if s==0 else 'n'
    MAN[A]=('C(n+1,ceiling((n-%d)/2))*C(n,floor((n-%d)/2))-C(n+1,ceiling((n-%d)/2))*C(n,floor((n-%d)/2))'%(s,s,s+1,s+1),ent[A]['F'][0]+' (with n replaced by n-%d, to fit the offset)'%s)
MAN['A123922']=('B:binomial(3*n,n)/(2*n+1)*binomial(3*n+1,n+1)/(2*n+1);binomial(3*n+1,n+1)/(2*n+1)*binomial(3*n+3,n+1)/(2*n+3)','a(n) = A047749(n)*A047749(n+1), where (A047749) A047749(2m)=binomial(3m,m)/(2m+1), A047749(2m+1)=binomial(3m+1,m+1)/(2m+1)')
MAN['A151341']=('binomial(2*n,n)/(n+1)*Sum_{k=0..floor(n/2)} binomial(n,2*k)*binomial(2*k,k)/(k+1)','a(n) = A000108(n)*A001006(n), with A001006(n) = Sum_{k} binomial(n,2k)*A000108(k)')
MAN['A049608']=('Sum_{k=0..n-1} binomial(n+2+k,k)*binomial(n-1,k)','NAME, a(n)=T(n,n+2) with A049600: T(n,k) = Sum_{j=0..n-1} C(k+j,j)*C(n-1,j) (_Paul D. Hanna_)')
MAN['A049609']=('Sum_{k=0..n-1} binomial(n+3+k,k)*binomial(n-1,k)','NAME, a(n)=T(n,n+3) with A049600: T(n,k) = Sum_{j=0..n-1} C(k+j,j)*C(n-1,j) (_Paul D. Hanna_)')
MAN['A055837']=('Sum_{k=0..floor((n+3)/2)} binomial(n+3-k,k)*binomial(2*n+2-k,n)','NAME, a(n)=T(2n+3,n) with A055830: G.f. (1-y*z)/(1-y*(1+y+z)), expanded: T(N,K) = Sum_k C(N-K-k,k)*C(N-1-k,K)')
MAN['A055838']=('Sum_{k=0..floor((n+4)/2)} binomial(n+4-k,k)*binomial(2*n+3-k,n)','NAME, a(n)=T(2n+4,n) with A055830: G.f. (1-y*z)/(1-y*(1+y+z)), expanded: T(N,K) = Sum_k C(N-K-k,k)*C(N-1-k,K)')
MAN['A134635']=('2*binomial(2*n,n)/(n+1)+Sum_{k=0..n} 2^(n-k)*binomial(2*k,k)/(2*k-1)','a(n) = 2*A000108(n) - A126966(n), with A126966(n) = -Sum_{j=0..n} 2^j*binomial(2n-2j,n-j)/(2n-2j-1) (_Emeric Deutsch_)')
import drive2
if __name__=='__main__':
    out=open('r8_man.jsonl','a')
    only=sys.argv[1].split(',') if len(sys.argv)>1 else list(MAN)
    for idx,(A,name,txt) in enumerate(pool):
        if A not in MAN or A not in only: continue
        f,line=MAN[A]; e=dict(ent[A])
        if f.startswith('B:'):
            x,y=f[2:].split(';'); e['N']=['a(2n) = %s; a(2n+1) = %s'%(x,y)]; e['F']=[]
        else: e['N']=['a(n) = '+f]; e['F']=[]
        r=work2(A,idx,txt,e,5,10)
        r['transcribed']=f
        if r['st']=='PROVED': r['line']=(line if line!='NAME' else ent[A]['N'][0])+' [transcribed as a(n) = '+f+']'; r['tag']='N' if line=='NAME' else 'F'
        out.write(json.dumps(r)+'\n'); out.flush(); print(A,idx,r['st'],str(r.get('why',''))[:300],r.get('fails'))
