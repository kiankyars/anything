# Recursive Pocklington (Lucas) primality certificates for the three factors of 2^1092-1 that are too big
# for deterministic Miller-Rabin.  N-1 is factored with sympy; leaves below 3.3e24 use 13-base Miller-Rabin.
# usage: python3 pocklington.py out.json
import sympy, math, json, sys
SW=3317044064679887385961981
B13=[2,3,5,7,11,13,17,19,23,29,31,37,41]
def mr(n,bases=B13):
    if n<2: return False
    for p in bases:
        if n%p==0: return n==p
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    for a in bases:
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def cert(N):
    """returns certificate dict: {'n':N,'a':a,'factors':[(q,e,subcert or None)]} with full factorisation of N-1"""
    if N<SW:
        assert mr(N); return {'n':str(N),'mr13':True}
    f=sympy.factorint(N-1)
    subs=[]
    for q,e in sorted(f.items()):
        subs.append({'q':str(q),'e':e,'cert':cert(q)})
    for a in range(2,1000):
        if pow(a,N-1,N)!=1: raise Exception("not prime")
        if all(math.gcd(pow(a,(N-1)//q,N)-1,N)==1 for q in f):
            return {'n':str(N),'a':a,'n_minus_1':subs}
    raise Exception("no witness")
out={}
for N in [275700717951546566946854497, 292653113147157205779127526827, 3194753987813988499397428643895659569]:
    c=cert(N); out[str(N)]=c; print("certified",N, flush=True)
json.dump(out,open(sys.argv[1] if len(sys.argv)>1 else 'pocklington_1092.json','w'),indent=1)
print(json.dumps(out)[:1500])
