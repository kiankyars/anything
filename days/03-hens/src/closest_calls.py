import sys
a=[int(x.split()[-1]) for x in open(sys.argv[1]) if x.strip()]   # one Poulet number per line (or the OEIS b-file b001567.txt)
N=len(a)
# closest calls: consecutive triples with smallest |g2-g1|; also smallest relative |g2-g1|/max(g)
best=[]
for i in range(1,N-1):
    g1=a[i]-a[i-1]; g2=a[i+1]-a[i]
    best.append((abs(g2-g1), a[i-1],a[i],a[i+1],g1,g2))
best.sort()
print("smallest |g2-g1| among consecutive triples <=1e12:")
for t in best[:12]: print(t)
rel=sorted(((abs(t[5]-t[4])/max(t[4],t[5]),)+t for t in best))[:12]
print("smallest relative mismatch:")
for t in rel: print(f"{t[0]:.3e}", t[1:])
# record progression of |g2-g1| minimum as numbers grow? : first triple with |g2-g1|<=D for D=2,4,...
