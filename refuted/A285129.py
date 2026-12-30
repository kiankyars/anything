# A285129: Positions of 0 in A285128 (1-limiting word of the morphism 0->10, 1->0000).
# Conjecture (Clark Kimberling, entry A285129): -1 < n*r - a(n) < 1 for n>=1, where r = 1.3903...
# Result: DISPROVED. Already n=2 fails (a(2)=4, 2r-4 = -1.219...), and the discrepancy is unbounded:
# the substitution matrix [[1,4],[1,0]] has second eigenvalue (1-sqrt(17))/2 = -1.56, |.|>1.
# This script rebuilds the word from the definition, checks the published data, and prints
# counterexamples using only the bounds 1.3903 <= r <= 1.3904 (exact interval arithmetic).
from fractions import Fraction as F
def word(iters):
    s='0'
    for _ in range(iters): s=''.join('10' if c=='0' else '0000' for c in s)
    return s
w=word(15)                    # odd number of iterations -> the 1-limiting word
data128=[1,0,1,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,1,0,1,0,1,0]
assert [int(c) for c in w[:len(data128)]]==data128
a=[i+1 for i,c in enumerate(w) if c=='0']
data129=[2,4,6,8,9,10,11,12,14,16,18,20,22,23,24,25,26,28,30,32,34,36,37,38,39,40,42,44,46,48,50,51,52,53,54,56,57,58,59,60,62,63,64,65,66,68,69,70,71,72,74,75,76,77,78,80,82,84,86,88,89,90,91,92,94,96]
assert a[:len(data129)]==data129
rlo,rhi=F(13903,10000),F(13904,10000)
# true r = (3+sqrt17)/(1+sqrt17) = 1.39038820...; check it lies in [rlo,rhi]: r<=rhi <=> 3+s <= rhi(1+s) <=> s(rhi-1) >= 3-rhi
assert F(17)*(rhi-1)**2 >= (3-rhi)**2 and F(17)*(rlo-1)**2 <= (3-rlo)**2
fails=[n for n in range(1,len(a)+1) if n*rhi-a[n-1] <= -1 or n*rlo-a[n-1] >= 1]
print('number of n <= %d violating the bound for every r in [1.3903,1.3904]: %d'%(len(a),len(fails)))
print('smallest counterexample n =',fails[0],' a(n) =',a[fails[0]-1])
worst=min(range(1,len(a)+1),key=lambda n:n*rhi-a[n-1])
print('worst: n =',worst,' a(n) =',a[worst-1],' n*r - a(n) <=',float(worst*rhi-a[worst-1]))
