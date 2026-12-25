# A317587: a(n) = smallest m > n with Sum_{k=1..n-1} k^(m-1) == n-1 (mod m).
# Conjecture (T. Ordowski, Aug 06 2018): if p is prime, then odd a(p) is the next prime after p.
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
def ok(n,m): return sum(pow(k,m-1,m) for k in range(1,n))%m==(n-1)%m
# check the published terms a(2..70)
data=[3,5,5,6,7,11,11,11,11,13,13,16,17,17,17,19,19,23,23,23,23,29,29,29,29,29,29,31,31,37,37,37,36,37,37,40,41,41,41,43,43,47,47,47,47,53,53,53,53,53,53,59,59,59,59,59,59,61,61,67,67,67,67,67,67,71,71,71,71]
def a(n):
    m=n+1
    while not ok(n,m): m+=1
    return m
assert [a(n) for n in range(2,2+len(data))]==data
p=198139
assert isprime(p)
r=[(m,ok(p,m)) for m in range(p+1,198152)]
print(r)
m=a(p)
print("p=",p,"prime; a(p)=",m,"odd:",m%2==1,"prime:",isprime(m),"=19*10429:",19*10429==m)
print("primes in (p,m]:",[q for q in range(p+1,m+1) if isprime(q)])
