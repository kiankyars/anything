# A258454: Numbers n such that phi(n) = 2*phi(n-2).
# Conjecture: a prime p is in the sequence iff p is a Fermat prime (A019434).
# Result: DISPROVED. p = 83623937 is prime, not a Fermat prime, and phi(p) = 2*phi(p-2).
def factor(n):
    f={};d=2
    while d*d<=n:
        while n%d==0: f[d]=f.get(d,0)+1; n//=d
        d+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
def phi(n):
    r=n
    for p in factor(n): r=r//p*(p-1)
    return r
p=83623937
assert factor(p)=={p:1}                      # p is prime
assert all(p!=2**(2**k)+1 for k in range(8)) # not a Fermat number
print("factor(p-2) =",factor(p-2))
print("phi(p) =",phi(p)," 2*phi(p-2) =",2*phi(p-2))
assert phi(p)==2*phi(p-2)
print("counterexample confirmed")
