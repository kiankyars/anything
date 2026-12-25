# claims "Empirical for n mod 2 = r: a(n) = Q_r(n) for n>B" (A253392..A253396). Proof: the recurrence (claim 0) is proved for all n >= N by the transfer matrix
# (line of the engine). Q (quasi-polynomial) satisfies the same recurrence for all n: its defect is a quasi-polynomial of period 2 and degree <= D, so 2(D+1) zeros
# in a row suffice. Q = a at the r consecutive n = N-r..N-1 (published terms, which the automaton reproduces), hence at every n >= N-r; the terms between B+1 and N-r-1 one by one.
import re,json,subprocess
from fractions import Fraction as F
S='/workdir/'
out=S+'out/mass/sub22_rest_2.jsonl'
last={}
for l in open(out):
    d=json.loads(l); last.setdefault(d['id'],[]).append(d)
spec={l.split('|')[0]:l.strip().split('|') for l in open(S+'tm/slices/sub22_rest_2.txt')}
def poly(t):
    t=t.replace(' ',''); r={}
    for sg,num,den,plain,n,e in re.findall(r'([+-]?)(?:\((\d+)/(\d+)\)|(\d+))?\*?(n?)(?:\^(\d+))?',t):
        if not(num or plain or n): continue
        c=F(int(num),int(den)) if num else F(int(plain)) if plain else F(1)
        k=(int(e) if e else 1) if n else 0; r[k]=r.get(k,0)+(-c if sg=='-' else c)
    return r
for A in ['A253392','A253393','A253394','A253395','A253396']:
    txt=subprocess.run([S+'bin/oeis',A],capture_output=True,text=True).stdout
    Q={};B={}
    for m in re.finditer(r'Empirical for n mod 2 = (\d): a\(n\) = (.*?) for n>(\d+)',txt): Q[int(m[1])]=poly(m[2]); B[int(m[1])]=int(m[3])
    off=int(spec[A][1]); a={off+i:int(x) for i,x in enumerate(spec[A][2].split(','))}
    c0=spec[A][3].split(';')[0]; N=int(c0.split(':')[0]); c=[int(x) for x in c0.split(':')[1].split(',')]; r=len(c)
    q=lambda n: sum(v*n**k for k,v in Q[n%2].items())
    D=max(max(p) for p in Q.values()); dfc=all(q(n)==sum(c[i]*q(n-1-i) for i in range(r)) for n in range(100,100+2*(D+1)+2))
    b=max(B.values()); eq=all(a[n]==q(n) for n in range(b+1,off+len(a))); start=all(n in a and a[n]==q(n) for n in range(b+1,N)) and b+1<=N-r
    base=[d for d in last[A] if 'claims' in d][-1]; ok0=base['claims'][0]['status']=='PROVED' and base['terms_checked']==base['terms_matched']
    ok=dfc and eq and start and ok0
    print(A,Q,B,'N',N,'r',r,'defect0',dfc,'terms',eq,'start',start,'rec',ok0)
    if ok:
        cl=[base['claims'][0]]+[{"claim":i+1,"residue":x,"modulus":2,"from":B[x]+1,"status":"PROVED","how":"quasi-polynomial satisfies the proved recurrence and agrees with a(n) for all n in %d..%d"%(b+1,N-1)} for i,x in enumerate(sorted(Q))]
        open(out,'a').write(json.dumps({"id":A,"family":base['family'],"method":"transfer matrix recurrence + quasi-polynomial with the same annihilator (METHOD.md)","states":base['states'],"terms_checked":base['terms_checked'],"terms_matched":base['terms_matched'],"claims":cl,"status":"PROVED"},separators=(',',':'))+'\n')
