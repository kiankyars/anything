# Hybrid upper bound for a(n): split off a small "block" (cells whose column type lies in a d-dimensional
# subspace W, at most ~16 cells) and solve it EXACTLY by brute force; then peel the quotient code
# one class at a time.  a(n) <= z + rho(block) + sum floor(M_i/2)   (split lemma, twice).
import sys, random, json, time
sys.path.insert(0,'.'); sys.path.insert(0,'src')
from peel import load
def reduce(t,piv):
    for p in sorted(piv,reverse=True):
        if t>>p&1: t^=piv[p]
    return t
def rho_cpsat(coords,d):
    from ortools.sat.python import cp_model
    from collections import Counter
    cnt=Counter(coords); vs=list(cnt); ms=[cnt[v] for v in vs]
    md=cp_model.CpModel(); a=[md.NewIntVar(0,M,"") for M in ms]
    for u in range(1,1<<d):
        S=[j for j,v in enumerate(vs) if bin(u&v).count('1')&1]
        if S: md.Add(sum(a[j] for j in S)<=sum(ms[j] for j in S)//2)
    md.Maximize(sum(a)); s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=5; s.parameters.num_workers=1
    st=s.Solve(md)
    return int(s.ObjectiveValue()) if st==cp_model.OPTIMAL else None
def rho_brute(coords,d):
    """exact covering radius of the code {v.coords(cell)} (v in F2^d) on the block cells (brute force)"""
    L=len(coords); cws=[]
    for v in range(1<<d):
        c=0
        for i,x in enumerate(coords):
            if bin(v&x).count('1')&1: c|=1<<i
        cws.append(c)
    best=0
    for x in range(1<<L):
        mn=min(bin(x^c).count('1') for c in cws)
        if mn>best: best=mn
    return best
def quotient_peel(q,piv,rnd,tries):
    best=None
    for _ in range(tries):
        cl=dict(q); p2=dict(piv); s=0; fl=[]; Ms=[]
        while cl:
            o=[r for r,M in cl.items() if M&1]
            v=rnd.choice(o if o else list(cl)); s+=cl[v]//2; fl.append(v); Ms.append(cl[v])
            vv=reduce(v,p2); p2[vv.bit_length()-1]=vv
            new={}
            for r,M in cl.items():
                if r==v: continue
                rr=reduce(r,p2); new[rr]=new.get(rr,0)+M
            cl=new
        if best is None or s<best[0]: best=(s,fl,Ms)
    return best
if __name__=="__main__":
    n=int(sys.argv[1]); tlim=float(sys.argv[2]); maxcells=int(sys.argv[3]); seed=int(sys.argv[4])
    k,N,z,m=load(n); rnd=random.Random(seed); types=list(m); best=None; t0=time.time()
    while time.time()-t0<tlim:
        d=rnd.randint(3,7)
        piv={}; B=[]
        odd=[t for t in types if m[t]&1]
        pool=odd[:] if rnd.random()<0.7 else types[:]; rnd.shuffle(pool)
        for t in pool:
            r=reduce(t,piv)
            if r: piv[r.bit_length()-1]=r; B.append(t)
            if len(B)==d: break
        span={0:0}
        for i,c in enumerate(B): span.update({x^c: y|(1<<i) for x,y in list(span.items())})
        cells=[(span[t]) for t in types if t in span for _ in range(m[t])]
        if len(cells)>maxcells or len(cells)<d: continue
        val=rho_cpsat(cells,d)
        if val is None: continue
        avg=len(cells)/2
        q={}
        for t in types:
            if t in span: continue
            r=reduce(t,piv); q[r]=q.get(r,0)+m[t]
        s,fl,Ms=quotient_peel(q,piv,rnd,15)
        tot=z+val+s
        if best is None or tot<best[0]:
            vb=rho_brute(cells,d); assert vb==val, (vb,val)
            best=(tot,B,val,len(cells),fl,Ms)
            print(f"bound {tot}  block d={d} cells={len(cells)} rho={val}  ({time.time()-t0:.0f}s)",flush=True)
            json.dump({"n":n,"bound":tot,"block_types":B,"block_rho":val,"block_cells":len(cells),"flag":B+fl,"quotient_layer_sizes":Ms},open(f"hyb{n}_s{seed}.json","w"))
