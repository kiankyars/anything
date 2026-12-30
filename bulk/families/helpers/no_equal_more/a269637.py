# A269637: length-n 0..5 arrays, every repeated value minus the previous repeated value in {+2,-1}. Exact terms and the true minimal recurrence.
from fractions import Fraction
q=5
def terms(N,q):
    from collections import Counter
    st=Counter({(-1,-1):1}); out=[]
    for _ in range(N):
        n=Counter()
        for (l,r),w in st.items():
            for v in range(q+1):
                if v==l:
                    if r>=0 and v-r not in (2,-1): continue
                    n[(v,v)]+=w
                else: n[(v,r)]+=w
        st=n; out.append(sum(st.values()))
    return out
def bm(s):
    C=[Fraction(1)];B=[Fraction(1)];L=0;m=1;b=Fraction(1)
    for n in range(len(s)):
        d=Fraction(s[n])+sum(C[i]*s[n-i] for i in range(1,L+1) if i<len(C))
        if d==0: m+=1; continue
        T=C[:]; co=d/b
        C=C+[Fraction(0)]*(len(B)+m-len(C))
        for i,x in enumerate(B): C[i+m]-=co*x
        if 2*L<=n: L=n+1-L;B=T;b=d;m=1
        else: m+=1
    return L,[-x for x in C[1:L+1]]
pub=[6,36,210,1209,6876,38738,216528,1202353,6639294,36486190,199677806,1088813760,5918190122,32077034918,173421804818,935474530883,5035906367464,27059901888584,145161762258568,777537033208493]
t=terms(80,q); assert t[:20]==pub
L,c=bm(t); print('minimal order',L,[str(x) for x in c])
f=[29,-330,1730,-2815,-9981,36088,31192,-161403,-158561,291970]
for n in range(11,21):
    v=sum(f[i]*t[n-2-i] for i in range(10)); print(n,'true',t[n-1],'published formula',v,'difference',t[n-1]-v)
