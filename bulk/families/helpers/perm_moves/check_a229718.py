# brute force for the ends of alternating permutations of 0..n (A229718), n=1..8, against the formula proved in METHOD.md
from itertools import permutations
def f(n): return 2 if n==1 else n*(n+1)-(2 if n%2==0 else 4)
pub=[2,4,8,18,26,40,52,70,86,108,128,154,178,208]
for n in range(1,9):
    ends=set(); sums=set(); T=n*(n+1)//2
    for p in permutations(range(n+1)):
        if all((p[i]<p[i+1])!=(p[i+1]<p[i+2]) for i in range(n-1)):
            ends.add((p[0],p[-1])); sums.add((sum(p[:n]),sum(p[1:])))
    print(n,len(ends),len(sums),f(n),pub[n-1])
print([f(n) for n in range(1,15)]==pub, all(f(n)==2*f(n-1)-2*f(n-3)+f(n-4) for n in range(6,500)), f(5)-(2*f(4)-2*f(2)+f(1)))
