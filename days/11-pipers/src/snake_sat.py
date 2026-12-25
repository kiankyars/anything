# Needs the package python-sat (pip install python-sat).
# snake_sat.py : second, unrelated method.  Is there a snake with >= K cells on the n x n torus?   (SAT + loop cutting)
# usage: snake_sat.py n K closed(0/1)
# x[c] = cell c is snake, e[c] = c is an end.  Degree rules are clauses; "at least K cells" is a plain cardinality
# constraint on the cells (no waste identity).  A model may contain separate closed loops: each loop found is forbidden,
# together with all its shifts, turns and mirror images, and the solver continues.
import sys, time, itertools
from pysat.solvers import Solver
from pysat.card import CardEnc, EncType
n,K,closed=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]); t0=time.time()
idx=lambda i,j:(i%n)*n+(j%n)+1
cells=[(i,j) for i in range(n) for j in range(n)]
nb=lambda i,j:[idx(i+1,j),idx(i-1,j),idx(i,j+1),idx(i,j-1)]
E=lambda i,j:n*n+idx(i,j)
cl=[]; top=2*n*n
for i,j in cells:
    x,e,N=idx(i,j),E(i,j),nb(i,j)
    for t in itertools.combinations(N,3): cl.append([-x]+[-a for a in t]); cl.append([-x,e]+list(t))   # degree <=2 ; >=2 unless end
    for t in itertools.combinations(N,2): cl.append([-e]+[-a for a in t])                              # end: degree <=1
    cl.append([-e]+N); cl.append([-e,x])                                                                # end: degree >=1
if closed:
    for i,j in cells: cl.append([-E(i,j)])
    # shift a snake cell with an empty left neighbour to the corner; every non-straight loop has one
    cl.append([idx(0,0)]); cl.append([-idx(0,-1)])
else:
    ends=[E(i,j) for i,j in cells]
    cl.append([E(0,0)]); cl.append([idx(0,1)])          # shift/turn: one end is the corner cell and it leaves to the right
    c=CardEnc.equals(lits=ends,bound=2,top_id=top,encoding=EncType.seqcounter); cl+=c.clauses; top=max(top,c.nv)
c=CardEnc.atmost(lits=[-idx(i,j) for i,j in cells],bound=n*n-K,top_id=top,encoding=EncType.totalizer); cl+=c.clauses
s=Solver(name='cadical195',bootstrap_with=cl)
def images(L):
    out=set()
    for f in range(8):
        M=[]
        for i,j in L:
            if f&1:i=-i
            if f&2:j=-j
            if f&4:i,j=j,i
            M.append((i,j))
        for a in range(n):
            for b in range(n): out.add(tuple(sorted(idx(i+a,j+b) for i,j in M)))
    return out
it=0; cuts=0
while True:
    if not s.solve():
        print(f"n={n} closed={closed}: NO snake with >= {K} cells  (loops cut: {it}, clauses added: {cuts}, {time.time()-t0:.1f}s)"); break
    m=s.get_model(); S={(i,j) for i,j in cells if m[idx(i,j)-1]>0}; seen=set(); loops=[]; whole=None
    for c0 in sorted(S):
        if c0 in seen: continue
        st=[c0]; comp={c0}
        while st:
            i,j=st.pop()
            for y in ((i+1)%n,j),((i-1)%n,j),(i,(j+1)%n),(i,(j-1)%n):
                if y in S and y not in comp: comp.add(y); st.append(y)
        seen|=comp
        if not any(m[E(i,j)-1]>0 for i,j in comp): loops.append(comp)
        if len(comp)==len(S): whole=comp
    if whole is not None:
        print(f"n={n} closed={closed}: FOUND snake with {len(S)} cells (asked >= {K}; loops cut: {it}, {time.time()-t0:.1f}s)")
        for i in range(n): print("  "+"".join("X" if (i,j) in S else "." for j in range(n)))
        break
    for L in loops:
        if closed and len(L)>=K: continue
        it+=1
        for im in images(L): s.add_clause([-v for v in im]); cuts+=1
    if it%50<len(loops): print("  loops cut",it,"clauses",cuts,f"{time.time()-t0:.1f}s",file=sys.stderr,flush=True)
