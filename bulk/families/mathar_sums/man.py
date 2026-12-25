from drive2 import *
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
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
