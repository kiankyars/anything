# independent brute count of A236647: (n+1)X3 arrays 0..2, f=max+um-lm-min of horizontally/vertically neighbouring blocks unequal; row transfer over (row, f-row)
import itertools,re,subprocess
from collections import defaultdict
def f(a,b,c,d):
    s=sorted((a,b,c,d)); return s[3]+s[2]-s[1]-s[0]
rows=list(itertools.product(range(3),repeat=3))
st={ (r,None):1 for r in rows }
a=[]
for n in range(1,81):
    t=defaultdict(int)
    for (r,g),w in st.items():
        for s in rows:
            x=f(r[0],r[1],s[0],s[1]); y=f(r[1],r[2],s[1],s[2])
            if x==y: continue
            if g and (g[0]==x or g[1]==y): continue
            t[(s,(x,y))]+=w
    st=t; a.append(sum(st.values()))
print(a[:16])
T='/workdir/tm/slices/sub22_rest_2.txt'
l=[x for x in open(T) if x.startswith('A236647|')][0].strip().split('|')
print([int(x) for x in l[2].split(',')]==a[:16])
c=[int(x) for x in l[3].split(':')[1].split(',')]
A=lambda n:a[n-1]
for n in range(35,81):
    p=sum(c[i]*A(n-1-i) for i in range(len(c)))
    if p!=A(n): print(n,'true',A(n),'formula',p,'diff',p-A(n))
    if n>42 and p==A(n): break
# minimal recurrence over Q by Berlekamp-Massey mod a prime
P=(1<<61)-1
def bm(s):
    C=[1];B=[1];L=0;m=1;b=1
    for n in range(len(s)):
        d=s[n]%P
        for i in range(1,L+1): d=(d+C[i]*s[n-i])%P if i<len(C) else d
        if d==0: m+=1; continue
        t=C[:]; co=d*pow(b,-1,P)%P
        C=C+[0]*(len(B)+m-len(C))
        for i,x in enumerate(B): C[i+m]=(C[i+m]-co*x)%P
        if 2*L<=n: L=n+1-L;B=t;b=d;m=1
        else: m+=1
    return L,C[:L+1]
for skip in range(0,4):
    L,C=bm(a[skip:]); print('skip',skip,'order',L,[(-x)%P if (-x)%P<P//2 else (-x)%P-P for x in C[1:]])
