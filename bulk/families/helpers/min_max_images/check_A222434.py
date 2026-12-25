# independent check of A222434 (0..4, convolved with 1,1,1): terms by subset construction, then the published order-25 formula and the same with -a(n-26)
from collections import defaultdict
q=4
def step(st,x):
    a,b,up=st            # a=x(i-1), b=x(i) ; z(i)=x(i)+x(i-1)+x(i-2) kept as c
    return None
def nxt(st,x):
    a,b,c,up=st          # last three values, up = z last changed upwards (or never changed)
    z1=a+b+c; z2=b+c+x
    return (b,c,x, True if z2>z1 else False if z2<z1 else up), (1 if z1>z2 and up else 0)
def terms(N):
    cur={frozenset([(0,0,0,True)]):1}; out=[]
    for n in range(1,N+1):
        new=defaultdict(int)
        for S,w in cur.items():
            by=defaultdict(set)
            for st in S:
                for x in range(q+1):
                    t,o=nxt(st,x); by[o].add(t)
            for o,T in by.items(): new[frozenset(T)]+=w
        cur=new; tot=0
        for S,w in cur.items():
            ends=set()
            for st in S:
                y=[]; t=st
                for _ in range(4):
                    t,o=nxt(t,0); y.append(o)
                ends.add(tuple(y))
            tot+=w*len(ends)
        out.append(tot)
    return out
a=[None]+terms(75)
c=[1,1,-1,1,1,-1,1,1,-1,1,1,-1,2,-1,-1,1,-1,-1,1,-1,-1,1,-1,-1,1]
pub="2,3,4,5,9,14,21,35,56,89,145,234,377,610,986,1594,2577,4167,6738,10894,17616,28484,46057,74473,120420,194714,314846,509094,823186,1331062,2152279,3480156,5627286,9099119,14712946,23790302,38468059,62201462"
print("terms agree with OEIS:",a[1:39]==list(map(int,pub.split(','))))
f=lambda n:sum(c[i]*a[n-1-i] for i in range(25))
print("published formula fails at n =",[n for n in range(26,76) if f(n)!=a[n]])
print("n=26: true",a[26],"formula",f(26))
print("with -a(n-26): fails at n =",[n for n in range(27,76) if f(n)-a[n-26]!=a[n]])
