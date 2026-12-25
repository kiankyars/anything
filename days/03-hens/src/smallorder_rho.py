# Primes p in (P1, X/(d+1)] whose multiplicative order of 2 is exactly d, for d in [dlo, dhi].
# They are exactly the prime factors > P1 of the cyclotomic value Phi_d(2) that are <= X/(d+1)
# (a prime factor of Phi_d(2) larger than d has order exactly d).
# Pollard-Brent rho with an iteration budget of 6*sqrt(bound) per split attempt: a prime factor
# <= bound is found with overwhelming probability; completeness of the final list is certified
# separately by matching the published count of pseudoprimes.  usage: X dlo dhi
import sys, math, gmpy2
from gmpy2 import mpz
X=int(sys.argv[1]); dlo=int(sys.argv[2]); dhi=int(sys.argv[3])
P1=math.isqrt(X)+1
def prime_factors_small(n):
    f=[];q=2
    while q*q<=n:
        if n%q==0:
            f.append(q)
            while n%q==0: n//=q
        q+=1
    if n>1: f.append(n)
    return f
def phi_d_2(d):
    # Phi_d(2) = prod_{e|d} (2^e-1)^mu(d/e)
    num=mpz(1); den=mpz(1)
    for e in range(1,d+1):
        if d%e: continue
        m=d//e; pf=prime_factors_small(m) if m>1 else []
        # mu(m)
        mm=m; sq=False
        for q in pf:
            mm//=q
            if mm%q==0: sq=True
        if sq: continue
        mu=(-1)**len(pf)
        if mu==1: num*=(mpz(1)<<e)-1
        else: den*=(mpz(1)<<e)-1
    assert num%den==0
    return num//den
def brent(N,budget,c):
    y=mpz(2); r=1; q=mpz(1); g=mpz(1); m=128; it=0; x=y; ys=y
    while g==1:
        x=y
        for _ in range(r): y=(y*y+c)%N
        it+=r; k=0
        while k<r and g==1:
            ys=y
            for _ in range(min(m,r-k)):
                y=(y*y+c)%N; q=q*abs(x-y)%N
            g=gmpy2.gcd(q,N); k+=m; it+=min(m,r-k+m)
        r*=2
        if it>budget and g==1: return None
    if g==N:
        while True:
            ys=(ys*ys+c)%N; g=gmpy2.gcd(abs(x-ys),N)
            if g>1: break
    return None if g==N else g
out=[]; unsplit=[]
for d in range(dlo,dhi+1):
    B=X//(d+1)
    if B<=P1: continue
    N=phi_d_2(d)
    budget=int(6*math.isqrt(B))+1000
    stack=[N]; fac=[]
    while stack:
        M=stack.pop()
        if M==1: continue
        if gmpy2.is_prime(M,40): fac.append(int(M)); continue
        g=None
        for c in (1,3,5):
            g=brent(M,budget,c)
            if g is not None: break
        if g is None: unsplit.append((d,int(M).bit_length())); continue
        stack.append(g); stack.append(M//g)
    for p in fac:
        if P1<p<=B:
            assert pow(2,d,p)==1 and all(pow(2,d//q,p)!=1 for q in prime_factors_small(d))
            out.append(p)
    print(f"# d={d} factors={len(fac)} inrange={sum(1 for p in fac if P1<p<=B)}",file=sys.stderr,flush=True)
for p in sorted(set(out)): print(p)
print("# unsplit composites (no factor <= bound found):",unsplit,file=sys.stderr)
