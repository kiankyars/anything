# Needs the package python-sat (pip install python-sat).
# Count ALL longest open snakes with SAT: one end is moved to the corner and leaves to the right; then
#   number of snakes on the board = 2 n^2 * (number of solutions).      usage: count_sat.py n K
import sys,time,itertools
from pysat.solvers import Solver
from pysat.card import CardEnc,EncType
n,K=int(sys.argv[1]),int(sys.argv[2]); idx=lambda i,j:(i%n)*n+(j%n)+1; cells=[(i,j) for i in range(n) for j in range(n)]
E=lambda i,j:n*n+idx(i,j); cl=[]; top=2*n*n
for i,j in cells:
    x,e,N=idx(i,j),E(i,j),[idx(i+1,j),idx(i-1,j),idx(i,j+1),idx(i,j-1)]
    for t in itertools.combinations(N,3): cl.append([-x]+[-a for a in t]); cl.append([-x,e]+list(t))
    for t in itertools.combinations(N,2): cl.append([-e]+[-a for a in t])
    cl.append([-e]+N); cl.append([-e,x])
cl.append([E(0,0)]); cl.append([idx(0,1)])
c=CardEnc.equals(lits=[E(i,j) for i,j in cells],bound=2,top_id=top,encoding=EncType.seqcounter); cl+=c.clauses; top=max(top,c.nv)
c=CardEnc.atmost(lits=[-idx(i,j) for i,j in cells],bound=n*n-K,top_id=top,encoding=EncType.totalizer); cl+=c.clauses
s=Solver(name='cadical195',bootstrap_with=cl); found=set(); loops=0; seen_loops=set()
def images(L):
    out=set()
    for f in range(8):
        M=[((-i if f&1 else i),(-j if f&2 else j)) for i,j in L]; M=[(j,i) if f&4 else (i,j) for i,j in M]
        for a in range(n):
            for b in range(n): out.add(frozenset(((i+a)%n,(j+b)%n) for i,j in M))
    return out
while s.solve():
    m=s.get_model(); S={c for c in cells if m[idx(*c)-1]>0}; left=set(S); comps=[]
    while left:
        st=[left.pop()]; C=set(st)
        while st:
            i,j=st.pop()
            for y in ((i+1)%n,j),((i-1)%n,j),(i,(j+1)%n),(i,(j-1)%n):
                if y in left: left.discard(y); C.add(y); st.append(y)
        comps.append(C)
    if len(comps)==1:
        found.add(frozenset(S)); s.add_clause([-idx(*c) for c in S])   # degree rules make a proper superset impossible
    else:
        for C in comps:
            if not any(m[E(*c)-1]>0 for c in C):
                for im in images(C)-seen_loops: seen_loops.add(im); s.add_clause([-idx(*c) for c in im])
                loops+=1
print("n=%d cells>=%d: %d snakes from the corner -> %d on the board, /n^2 = %d; sizes %s; loops cut %d; %.1fs cpu"%(n,K,len(found),2*n*n*len(found),2*len(found),sorted({len(S) for S in found}),loops,time.process_time()),flush=True)
