# Independent check with a general constraint solver (OR-tools CP-SAT): enumerate ALL placements of 2n-2 queens with
# every queen seeing exactly two others. No hand-made theory except (optionally) the redundant "4 empty lines" count.
import sys,time
from ortools.sat.python import cp_model
def run(n,red=True):
    M=cp_model.CpModel(); x={(i,j):M.new_bool_var(f'x{i}_{j}') for i in range(n) for j in range(n)}
    N=2*n-2 if n>2 else 3
    M.add(sum(x.values())==N)
    dirs=[(a,b) for a in(-1,0,1) for b in(-1,0,1) if a or b]
    r={}
    for (a,b) in dirs:
        order=sorted(x,key=lambda c:-(c[0]*a+c[1]*b))   # far end first
        for (i,j) in order:
            t=(i+a,j+b)
            if t not in x: r[i,j,a,b]=None; continue
            v=M.new_bool_var(f'r{i}_{j}_{a}_{b}'); nxt=r[t[0],t[1],a,b]
            lits=[x[t]]+([nxt] if nxt is not None else [])
            for l in lits: M.add_implication(l,v)
            M.add_bool_or(lits+[v.negated()]); r[i,j,a,b]=v
    for (i,j) in x:
        vs=[r[i,j,a,b] for a,b in dirs if r[i,j,a,b] is not None]
        M.add(sum(vs)==2).only_enforce_if(x[i,j])
    if red:
        occ=[]
        lines={}
        for (i,j) in x:
            for key in (('r',i),('c',j),('s',i+j),('d',i-j)): lines.setdefault(key,[]).append(x[i,j])
        for key,cells in lines.items():
            o=M.new_bool_var(str(key)); M.add_bool_or(cells+[o.negated()])
            for c in cells: M.add_implication(c,o)
            occ.append(o)
        M.add(sum(occ)==3*N)
    class C(cp_model.CpSolverSolutionCallback):
        def __init__(s): super().__init__(); s.S=set()
        def on_solution_callback(s): s.S.add(tuple(sorted(c for c in x if s.value(x[c]))))
    S=cp_model.CpSolver(); S.parameters.num_workers=1; S.parameters.enumerate_all_solutions=True; S.parameters.max_time_in_seconds=1700
    cb=C(); t=time.time(); st=S.solve(M,cb); m=n-1
    can=set()
    for s in cb.S:
        best=None
        for g in range(8):
            u=[]
            for i,j in s:
                if g&1:i=m-i
                if g&2:j=m-j
                if g&4:i,j=j,i
                u.append((i,j))
            u=tuple(sorted(u)); best=u if best is None or u<best else best
        can.add(best)
    print(f'n={n} N={N} status={S.status_name(st)} labelled={len(cb.S)} inequivalent={len(can)} time={time.time()-t:.1f}s',flush=True)
for k in map(int,sys.argv[1:]): run(k)
