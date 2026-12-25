# Needs the package python-sat (pip install python-sat).
# Is the longest ring on the n x n torus (n = 2 mod 3) unique up to shifts, turns, mirror images?  Forbid the rule pattern and all
# its images, then ask SAT for ANY other set with all degrees 2 and >= n(2n-1)/3 cells (even several loops together).
import sys,time,itertools
from pysat.solvers import Solver
from pysat.card import CardEnc,EncType
n=int(sys.argv[1]); K=n*(2*n-1)//3; t=time.time()
idx=lambda i,j:(i%n)*n+(j%n)+1; cells=[(i,j) for i in range(n) for j in range(n)]
cl=[]
for i,j in cells:
    N=[idx(i+1,j),idx(i-1,j),idx(i,j+1),idx(i,j-1)]
    for q in itertools.combinations(N,3): cl.append([-idx(i,j)]+[-a for a in q]); cl.append([-idx(i,j)]+list(q))
c=CardEnc.atmost(lits=[-idx(i,j) for i,j in cells],bound=n*n-K,top_id=n*n,encoding=EncType.totalizer); cl+=c.clauses
R={(i,j) for i,j in cells if (j-2*i)%n%3}; imgs=set()
for f in range(8):
    M=[((-i if f&1 else i),(-j if f&2 else j)) for i,j in R]; M=[(j,i) if f&4 else (i,j) for i,j in M]
    for a in range(n):
        for b in range(n): imgs.add(frozenset(((i+a)%n,(j+b)%n) for i,j in M))
print("n",n,"K",K,"distinct images of the rule ring:",len(imgs),"(4n =",4*n,")",flush=True)
for S in imgs: cl.append([-idx(i,j) for i,j in S])   # not all of these cells
s=Solver(name='cadical195',bootstrap_with=cl)
r=s.solve(); print("another ring (or union of rings) with >=",K,"cells exists:",r,"%.1fs cpu"%time.process_time())
if r:
    m=s.get_model()
    for i in range(n): print("".join("X" if m[idx(i,j)-1]>0 else "." for j in range(n)))
