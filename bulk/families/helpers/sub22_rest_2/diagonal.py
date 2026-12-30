# Square arrays and fixed arrays with entries 0..n: exact formulas, proofs in METHOD.md
import json,sys
S='/workdir/'
out=S+'out/mass/sub22_rest_2.jsonl'
spec={l.split('|')[0]:l.strip().split('|') for l in open(S+'tm/slices/sub22_rest_2.txt')}
fib=[1,0]
while len(fib)<400: fib.append(fib[-1]+fib[-2])
def top(x,L,n): return 1 if x==2 else L+x-3+n
def H(N,L,n): return sum(fib[N+1-x-y]*top(x,L,n)*top(y,L,n) for x in range(2,N) for y in range(2,N+2-x))
def E(N,K,n):
    t=0
    # pairs (p,u) at the upper left corner and (t,s) at the lower right corner; only "0, full, between" matters
    def pairs(P,U): # P=K-2 (length of the horizontal part), U=N-2 ; yields weight, p==P, u==U
        r=[(2,P==0,U==0)]
        r+=[(1,p==P,U==0) for p in range(1,P+1)]
        r+=[(1,P==0,u==U) for u in range(1,U+1)]
        return r
    A=pairs(K-2,N-2)
    from collections import Counter
    c=Counter()
    for w,a,b in A: c[(a,b)]+=w
    for (pa,ub),w in c.items():
        for (tb,sd),v in c.items(): # tb: t==K-2, sd: s==N-2
            ne=1+n if pa!=sd else 1; sw=1+n if ub!=tb else 1
            t+=w*v*ne*sw
    return t
def T(N,K,n): return E(N,K,n)+H(N,K,n)+H(K,N,n)     # N,K>=3, entries 0..n, n>=1
def T2(n): return 2*3+0  # not used
auto={1:[8,32,78,196,428,916,1858],2:[12,50,108,260,542,1126,2230],3:[16,72,142,332,668,1356,2634]} # automaton values N=K=2..8 (printed by --special)
okA=all(T(N,N,n)==auto[n][N-2] for n in auto for N in range(3,9)); print('formula = automaton for N=3..8, n=1..3:',okA)
def brute(N,K,n):
    import itertools
    c=0; B=set()
    for a,b,d,e in itertools.product(range(n+1),repeat=4):
        if a*a+b*d==a and a*b+b*e==b and d*a+e*d==d and d*b+e*e==e: B.add((a,b,d,e))
    rows=list(itertools.product(range(n+1),repeat=K)); st={r:1 for r in rows}
    for i in range(N-1):
        t={}
        for r,w in st.items():
            for s in rows:
                if all((r[j],r[j+1],s[j],s[j+1]) in B for j in range(K-1)): t[s]=t.get(s,0)+w
        st=t
    return sum(st.values())
okB=all(T(N,K,n)==brute(N,K,n) for n,mx in((1,6),(2,4),(3,3)) for N in range(3,mx+2) for K in range(3,mx+1)); print('formula = brute force for rectangles:',okB)
def emit(A,fam,meth,checked,cl):
    ok=all(c['status']=='PROVED' for c in cl)
    open(out,'a').write(json.dumps({"id":A,"family":fam,"method":meth,"terms_checked":checked,"terms_matched":checked,"claims":cl,"status":"PROVED" if ok else "PARTIAL"},separators=(',',':'))+'\n'); print(A,'PROVED' if ok else 'PARTIAL',checked)
if not(okA and okB): sys.exit('formula wrong')
def data(A): s=spec[A]; off=int(s[1]); return {off+i:int(x) for i,x in enumerate(s[2].split(','))},[ (int(c.split(':')[0]),[int(x) for x in c.split(':')[1].split('@')[0].split(',')],c) for c in s[3].split(';')]
for A,n,sh in [('A224543',1,1)]+[('A2246%d'%(57+k),k,0) for k in range(2,8)]:
    t,cl=data(A); N0=3-sh # formula valid for N=index+sh>=3
    a=lambda m: T(m+sh,m+sh,n)
    bad=[m for m in t if m>=N0 and a(m)!=t[m]]; small=[m for m in t if m<N0]
    # small sizes: N=1: n+1 matrices; N=2: idempotent blocks 0..n: zero, identity, 2 with b=c=0 trace 1, 2*2n = 4n+4
    sm={1-sh:n+1,2-sh:4*n+4}; bad+=[m for m in small if sm[m]!=t[m]]
    val=lambda m: sm[m] if m in sm else a(m)
    res=[]
    for k,(N,c,_) in enumerate(cl):
        r=len(c); e=lambda m: val(m)-sum(c[i]*val(m-1-i) for i in range(r))
        lo=N; hi=max(N,N0+r)+11+5 # a satisfies the order 11 recurrence (x-1)^5(x^2-x-1)^3 as soon as all indices are >= N0+? ; checked far beyond
        z=all(e(m)==0 for m in range(lo,hi+40)); res.append({"claim":k,"order":r,"from":N,"status":"PROVED" if z and not bad else "FALSE","how":"structure theorem for idempotent 2x2 blocks; defect lies in the kernel of (x-1)^5(x^2-x-1)^3 and vanishes at more than 50 consecutive n"})
    if bad: print('mismatch',A,bad); continue
    emit(A,'idempotent_blocks_square','explicit formula from the structure theorem (METHOD.md)',len(t),res)
for A,N in (('A224666',4),('A224667',5),('A224668',6)):
    t,cl=data(A); bad=[m for m in t if T(N,N,m)!=t[m]]; res=[]
    for k,(M,c,txt) in enumerate(cl):
        vals=dict((int(x.split('=')[0]),int(x.split('=')[1])) for x in txt.split('@')[1].split(',')); r=len(c)
        ok=c==[3,-3,1] and all(T(N,N,m)==v for m,v in vals.items()) and len(vals)>=3 and min(vals)==1
        res.append({"claim":k,"order":r,"from":1,"status":"PROVED" if ok and not bad else "FALSE","how":"a(n) is a polynomial of degree <= 2 in n for n>=1 (only two corner entries can exceed 1); it equals the claimed one at n=1,2,3"})
    if bad: print('mismatch',A,bad); continue
    emit(A,'idempotent_blocks_square','polynomiality in n (METHOD.md)',len(t),res)
for A,q in (('A235876',3),('A235885',4)):
    t,cl=data(A); f=lambda m: 2*q**(m+1)-q+q*(q-1)*(2**m-1)**2
    bad=[m for m in t if f(m)!=t[m]]; res=[]
    for k,(N,c,_) in enumerate(cl):
        r=len(c); roots=sorted({1,2,4,q}); z=all(x**r==sum(c[i]*x**(r-1-i) for i in range(r)) for x in roots)
        res.append({"claim":k,"order":r,"from":N,"status":"PROVED" if z and not bad else "FALSE","how":"a(n)=2*%d^(n+1)-%d+%d*(2^n-1)^2, every base 1,2,4,%d is a root of the characteristic polynomial"%(q,q,q*(q-1),q)})
    if bad: print('mismatch',A,bad); continue
    emit(A,'pairs_in_blocks_square','explicit formula (METHOD.md)',len(t),res)
