#!/usr/bin/env python3
"""sat_sym.py W L SEA GROUP : third method, an independent count of perfect islands (no waste) filling a W x L box with SEA sea squares,
by a SAT solver. GROUP: id (all of them), or only those unchanged by q (quarter turn), r (half turn), v (left-right mirror), d (diagonal mirror).
It shares nothing with the transfer matrix: the rules are written as clauses, land that falls apart or closes a loop is forbidden when it
turns up, and every island found is blocked until none is left. Needs the python-sat package."""
import sys
from pysat.solvers import Glucose4
from pysat.card import CardEnc, EncType


def count(W, L, SEA, G):
    cells = [(r, c) for r in range(L) for c in range(W)]
    gen = {'id': [], 'r': [lambda r, c: (L-1-r, W-1-c)], 'v': [lambda r, c: (r, W-1-c)], 'q': [lambda r, c: (c, W-1-r)],
           'd': [lambda r, c: (c, r)]}[G]
    rep = {}                                   # squares that the symmetry forces to be equal share one variable
    for p in cells:
        orb, todo = {p}, [p]
        while todo:
            x = todo.pop()
            for g in gen:
                y = g(*x)
                if y not in orb:
                    orb.add(y); todo.append(y)
        rep[p] = min(orb)
    reps = sorted(set(rep.values()))
    ids = {p: i+1 for i, p in enumerate(reps)}; K = len(ids)
    land = lambda p: ids[rep[p]]               # variable: square is land
    sea = lambda p: ids[rep[p]] + K            # variable: square is open sea (neither: lake)
    inside = lambda p: 0 <= p[0] < L and 0 <= p[1] < W
    nb = lambda p: [(p[0]+1, p[1]), (p[0]-1, p[1]), (p[0], p[1]+1), (p[0], p[1]-1)]
    S = Glucose4()
    for p in cells:
        S.add_clause([-land(p), -sea(p)])
        for q in nb(p):                        # a lake square has land on all four sides, so it is never on the rim
            S.add_clause([land(p), sea(p)] + ([land(q)] if inside(q) else []))
    for r in range(L-1):
        for c in range(W-1):                   # no 2 x 2 block of land (it would be a closed loop)
            S.add_clause([-land((r, c)), -land((r+1, c)), -land((r, c+1)), -land((r+1, c+1))])
    for ps in [[(r, c) for c in range(W)] for r in range(L)] + [[(r, c) for r in range(L)] for c in range(W)]:
        S.add_clause([-sea(p) for p in ps])    # every row and column holds something that is not sea, and sea only at its two ends
        n, top = len(ps), S.nof_vars()
        a = [top+1+i for i in range(n)]; b = [top+1+n+i for i in range(n)]    # not-sea met at or before i / at or after i
        for i in range(n):
            S.add_clause([sea(ps[i]), a[i]]); S.add_clause([sea(ps[i]), b[i]])
            if i:
                S.add_clause([-a[i-1], a[i]]); S.add_clause([-b[i], b[i-1]])
            S.add_clause([-sea(ps[i]), -a[i], -b[i]])
    for cl in CardEnc.equals(lits=[sea(p) for p in cells], bound=SEA, top_id=S.nof_vars(), encoding=EncType.seqcounter).clauses:
        S.add_clause(cl)                       # one literal per square, so shared variables are weighted correctly
    found = 0
    while S.solve():
        m = set(x for x in S.get_model()[:2*K] if x > 0)
        A = {p for p in cells if land(p) in m}
        par, loops, pieces = {}, [], []        # spanning forest of the land; every extra edge closes a loop
        for s in sorted(A):
            if s in par:
                continue
            par[s] = None; todo = [s]; C = {s}
            while todo:
                x = todo.pop()
                for y in nb(x):
                    if y in A and y not in par:
                        par[y] = x; C.add(y); todo.append(y)
                    elif y in A and par[x] != y and par[y] != x:
                        loops.append((x, y))
            pieces.append(C)
        if loops:
            for x, y in loops[:20]:
                px, py = [x], [y]
                while par[px[-1]] is not None: px.append(par[px[-1]])
                while par[py[-1]] is not None: py.append(par[py[-1]])
                while len(px) > 1 and len(py) > 1 and px[-2] == py[-2]:
                    px.pop(); py.pop()
                S.add_clause(sorted({-land(z) for z in px+py}))               # this loop must not close
        elif len(pieces) > 1:
            for C in pieces:                   # this piece must lose a square or grow
                rim = {y for x in C for y in nb(x) if inside(y)} - C
                S.add_clause(sorted({-land(x) for x in C}) + sorted({land(y) for y in rim}))
        else:
            found += 1
            S.add_clause([-land(p) if p in A else land(p) for p in reps])
    return found


if __name__ == '__main__':
    w, l, sea_, g = *map(int, sys.argv[1:4]), sys.argv[4]
    print('sat', w, l, 'sea', sea_, 'group', g, 'count', count(w, l, sea_, g))
