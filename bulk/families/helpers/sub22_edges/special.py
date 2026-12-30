# Checks of METHOD.md: brute-force transfer counts against the proved formulas, against all published terms, and the characteristic polynomials. Writes the three JSON lines.
import json,subprocess,re,sys,itertools
D='/workdir/'
F=[0,1]
while len(F)<400: F.append(F[-1]+F[-2])
def terms(a):
    t=subprocess.run([D+'bin/oeis',a],capture_output=True,text=True).stdout
    return [int(x) for x in ''.join(re.sub(r'^%[STU] A\d+ ','',l).strip() for l in t.split('\n') if re.match(r'%[STU] ',l)).strip(',').split(',')]
def brute(m,l,q,ok):   # number of m X l arrays with every 2X2 block allowed, row by row
    rows=list(itertools.product(range(q),repeat=l)); good={r:[s for s in rows if all(ok(r[j],r[j+1],s[j],s[j+1]) for j in range(l-1))] for r in rows}
    c={r:1 for r in rows}
    for _ in range(m-1):
        d=dict.fromkeys(rows,0)
        for r,w in c.items():
            for s in good[r]: d[s]+=w
        c=d
    return sum(c.values())
def pat(P):
    S={w[i:]+w[:i] for w in P for i in range(4)}
    return lambda a,b,c,d: '%d%d%d%d'%(a,b,d,c) in S
T1=lambda n,k: F[n+3]+F[k+3]-1
z=lambda x: 3*2**(x//2+1) if x%2==0 else 2**((x-1)//2+3)
T2=lambda n,k: z(n)+z(k)-5
A3=lambda n: 4*2**n+F[n+3]**2-4*F[n+3]+2
ok1=pat(['0000','0011']); ok3=pat(['0000','0011','0101'])
ok2=lambda a,b,c,d: len({b-a,d-b,c-d,a-c}) in (1,4)
blocks={b for b in itertools.product(range(3),repeat=4) if ok2(*b)}
want={(e,e,e,e) for e in range(3)}|{(e,p,r,e) for e in (0,2) for p,r in ((1,2-e),(2-e,1))}|{(p,e,e,r) for e in (0,2) for p,r in ((1,2-e),(2-e,1))}
assert blocks==want and len(blocks)==11
for m in range(2,8):
    for l in range(2,7): assert brute(m,l,2,ok1)==T1(m-1,l-1)
    for l in range(2,5): assert brute(m,l,3,ok2)==T2(m-1,l-1),(m,l)
for n in range(1,8): assert brute(n+1,n+1,2,ok3)==A3(n)
def mul(p,q):
    r=[0]*(len(p)+len(q)-1)
    for i,x in enumerate(p):
        for j,y in enumerate(q): r[i+j]+=x*y
    return r
from functools import reduce
assert mul([1,-1],[1,-1,-1])==[1,-2,0,1] and mul([1,-1],[1,0,-2])==[1,-1,-2,2]
assert reduce(mul,[[1,-2],[1,-3,1],[1,1],[1,-1,-1],[1,-1]])==[1,-6,10,2,-16,6,5,-2]
assert all(5*F[n+3]**2==18*F[2*n+2]-7*F[2*n]+2*(-1)**n for n in range(1,150))
def table(T,cnt):   # antidiagonals T(1,1),T(1,2),T(2,1),...
    r=[]; s=2
    while len(r)<cnt: r+=[T(n,s-n) for n in range(1,s)]; s+=1
    return r[:cnt]
out=[]
def rec(id,vals,claims,method):
    t=terms(id); v=vals(len(t)); ma=sum(x==y for x,y in zip(t,v)); assert ma==len(t),(id,ma,len(t))
    out.append(json.dumps({"id":id,"family":"sub22_edges","method":method,"terms_checked":len(t),"terms_matched":ma,"claims":claims,"status":"PROVED"},separators=(',',':')))
M=" (proof written out in tm/fam/sub22_edges/METHOD.md, checked by special.py)"
rec("A258316",lambda c:table(T1,c),[{"claim":0,"text":"T(n,k) = Fibonacci(n+3)+Fibonacci(k+3)-1","status":"PROVED"},{"claim":1,"text":"rows, columns and nw-se diagonals: a(n) = 2*a(n-1)-a(n-3)","order":3,"from":4,"status":"PROVED"}],"structure: all rows equal or all columns equal, words without two adjacent 1s"+M)
rec("A209898",lambda c:table(T2,c),[{"claim":0,"text":"T(n,k)=z(n)+z(k)-5, z(x)=3*2^(x/2+1) for x even, 2^((x-1)/2+3) for x odd","status":"PROVED"},{"claim":1,"text":"rows and columns: a(n) = a(n-1)+2*a(n-2)-2*a(n-3)","order":3,"from":4,"status":"PROVED"}],"structure: constant arrays, or exactly one 1 in every 2X2 subblock and 0,2 alternating on the rest"+M)
rec("A259214",lambda c:[A3(n) for n in range(1,c+1)],[{"claim":0,"text":"a(n) = 6*a(n-1)-10*a(n-2)-2*a(n-3)+16*a(n-4)-6*a(n-5)-5*a(n-6)+2*a(n-7)","order":7,"from":8,"status":"PROVED"},{"claim":1,"text":"a(n) = 18*A001906(n+1)/5-7*A001906(n)/5+2+4*2^n-4*A000045(n+3)+2*(-1)^n/5","status":"PROVED"}],"structure: x(i,j)=r_i+c_j mod 2; a(n)=4*2^n+F(n+3)^2-4*F(n+3)+2"+M)
if len(sys.argv)>1 and sys.argv[1]=='write':
    p=D+'out/mass/sub22_edges.jsonl'; have=[json.loads(l) for l in open(p)]; done={d['id'] for d in have if d['status']=='PROVED'}
    with open(p,'a') as f:
        for l in out:
            if json.loads(l)['id'] not in done: f.write(l+'\n')
print('\n'.join(x[:230] for x in out))
