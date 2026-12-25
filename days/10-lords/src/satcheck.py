# exact yes/no: closed tour of the {n,n+1}-leaper on (2n+1) x N ?  SAT with lazily added "leave this loop" clauses.
import sys,time
from pysat.solvers import Solver
from pysat.card import CardEnc
def run(n,N,limit=10**9,verbose=True):
    r,s=n,n+1;M=2*n+1
    idx=lambda x,y:x*N+y
    var={};adj=[[] for _ in range(M*N)]
    for x in range(M):
        for y in range(N):
            if (x+y)%2==0:
                for dx,dy in ((r,s),(r,-s),(-r,s),(-r,-s),(s,r),(s,-r),(-s,r),(-s,-r)):
                    a,b=x+dx,y+dy
                    if 0<=a<M and 0<=b<N:
                        v=len(var)+1; u,w=idx(x,y),idx(a,b); var[(u,w)]=v; adj[u].append((w,v)); adj[w].append((u,v))
    S=Solver(name='cadical153')
    for u in range(M*N):
        vs=[v for _,v in adj[u]]
        d=len(vs)
        if d<2: return False,0
        # at least 2 : every subset of d-1 has one ; at most 2: every 3-subset has a false
        import itertools
        for c in itertools.combinations(vs,d-1): S.add_clause(list(c))
        for c in itertools.combinations(vs,3): S.add_clause([-v for v in c])
    it=0;cuts=0;t0=time.time()
    while True:
        if not S.solve(): 
            if verbose: print(n,N,"NO TOUR; rounds",it,"cuts",cuts,"%.1fs"%(time.time()-t0))
            return False,it
        it+=1
        mod=set(v for v in S.get_model() if v>0)
        seen=[-1]*(M*N);loops=[]
        for u0 in range(M*N):
            if seen[u0]>=0: continue
            L=[];u=u0;pv=0
            while seen[u]<0:
                seen[u]=len(loops);L.append(u)
                for w,v in adj[u]:
                    if v in mod and v!=pv: u=w;pv=v;break
            loops.append(L)
        if len(loops)==1:
            if verbose: print(n,N,"TOUR FOUND; rounds",it,"%.1fs"%(time.time()-t0))
            return True,it
        for i,L in enumerate(loops):
            cl=[v for u in L for w,v in adj[u] if seen[w]!=i]
            S.add_clause(cl);cuts+=1
        if verbose and it%200==0: print("   round",it,"loops",len(loops),"cuts",cuts,"%.1fs"%(time.time()-t0),flush=True)
if __name__=="__main__":
    n=int(sys.argv[1])
    for N in map(int,sys.argv[2:]): run(n,N)
