# A231548: conjecture "there are no numbers n such that antisigma(n) < antisigma(n-3)" (J. Krizek, Nov 12 2013)
# antisigma(n) = A024816(n) = sum of k in 1..n with k not dividing n.
N=332640
s=[0]*(N+1)
for d in range(1,N+1):
    for m in range(d,N+1,d): s[m]+=d
anti=lambda n: n*(n+1)//2 - s[n]
bad=[n for n in range(4,N+1) if anti(n)<anti(n-3)]
print("n<=%d with antisigma(n)<antisigma(n-3):"%N, bad)
def direct(n): return sum(k for k in range(1,n+1) if n%k)
a,b=direct(332640),direct(332637)
print("direct antisigma(332640)=",a," antisigma(332637)=",b," a<b:",a<b)
assert bad==[332640] and a<b
