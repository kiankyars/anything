# "Peeling" upper bound for a(n) = covering radius of the kernel code K of the n x n Lights Out board.
# Split lemma: rho(C) <= rho(C restricted to S) + rho(subcode vanishing on S, restricted to the other cells).
# Peel the cells whose column type lies in the next layer of a flag 0=W0<W1<...<Wk=F2^k of type space:
# layer i = M_i cells that all carry the same coordinate of the current quotient code, a 1-dim code with
# covering radius floor(M_i/2).  So a(n) <= z + sum floor(M_i/2), z = cells that are 0 in every kernel vector.
import sys, random
def load(n):
    f=open(f"types{n}.txt"); n_,k,N,z,T=map(int,f.readline().split())
    m={}
    for _ in range(T):
        p=f.readline().split(); m[int(p[0])]=int(p[1])
    return k,N,z,m
def reduce(t,basis):           # basis: dict pivotbit -> vector (echelon form)
    for p in sorted(basis,reverse=True):
        if t>>p&1: t^=basis[p]
    return t
def run(k,m,rnd):
    basis={}; flag=[]; Ms=[]
    classes=dict(m)                     # canonical representative -> multiplicity (current quotient)
    for i in range(k):
        odd=[r for r,M in classes.items() if M&1]
        pool=odd if odd else list(classes)
        v=rnd.choice(pool); M=classes[v]
        flag.append(v); Ms.append(M)
        p=v.bit_length()-1; basis[p]=v
        # re-echelon: reduce other basis vectors (keeps pivots distinct)
        new={}
        for r,MM in classes.items():
            if r==v: continue
            rr=reduce(r,basis); new[rr]=new.get(rr,0)+MM
        classes=new
    return flag,Ms
if __name__=="__main__":
    tries=int(sys.argv[1])
    for n in map(int,sys.argv[2:]):
        k,N,z,m=load(n); rnd=random.Random(1); best=None
        for _ in range(tries):
            flag,Ms=run(k,m,rnd); odd=sum(M&1 for M in Ms)
            if best is None or odd>best[0]: best=(odd,flag,Ms)
            if odd==k: break
        odd,flag,Ms=best
        print(f"n={n} k={k} z={z} averaging={z+(N-z)//2} odd_layers={odd}/{k} peel_bound={z+sum(M//2 for M in Ms)} flag={flag} M={Ms}",flush=True)
