#!/usr/bin/env python3
"""Why does a hall fail although everybody can have two partners?  Finds "rings" and weights that prove it.

  python3 rings.py n N        (needs ortools; everything it prints can be checked without it, see ring_proof in verify.py)

1. Linear program: x(leap) between 0 and 1, two leaps on every square, and every set of squares S found so far is left by
   at least t leaps in total; make t as large as possible.  New sets S come from minimum cuts.  A real tour needs t = 2.
2. If the best t is below 2, the sets S with a positive multiplier are the rings.
3. A second linear program finds the weights w.  They come out as small whole numbers."""
import sys
import numpy as np
from ortools.graph.python import max_flow
from ortools.linear_solver import pywraplp


def leaps_of(n, N):
    M, r, s = 2 * n + 1, n, n + 1
    return [(x * N + y, (x + dx) * N + y + dy) for x in range(M) for y in range(N) for dx, dy in ((r, s), (r, -s), (s, r), (s, -r))
            if 0 <= x + dx < M and 0 <= y + dy < N]


def find_rings(n, N, rounds=400):
    V, E = (2 * n + 1) * N, leaps_of(n, N)
    lp = pywraplp.Solver.CreateSolver("GLOP")
    X = [lp.NumVar(0, 1, "") for _ in E]
    t = lp.NumVar(0, 2, "")
    at = [[] for _ in range(V)]
    for i, (a, b) in enumerate(E):
        at[a].append(i); at[b].append(i)
    for v in range(V):
        lp.Add(sum(X[i] for i in at[v]) == 2)
    lp.Maximize(t)
    A = np.array([e[0] for e in E] + [e[1] for e in E]); B = np.array([e[1] for e in E] + [e[0] for e in E])
    cuts = []
    for _ in range(rounds):
        if lp.Solve() != 0:
            return 0, []
        best, x = t.solution_value(), [z.solution_value() for z in X]
        cap = np.array([int(round(z * 1e6)) for z in x] * 2)
        new = set()
        part, c = [-1] * V, 0                    # first look whether the leaps in use already fall apart
        for v0 in range(V):
            if part[v0] < 0:
                stack = [v0]; part[v0] = c
                while stack:
                    u = stack.pop()
                    for i in at[u]:
                        z = E[i][0] + E[i][1] - u
                        if x[i] > 1e-7 and part[z] < 0:
                            part[z] = c; stack.append(z)
                c += 1
        if c > 1:
            new = {frozenset(v for v in range(V) if part[v] == k) for k in range(c)}
        else:                                    # then ask for small cuts
            for v in range(1, V):
                f = max_flow.SimpleMaxFlow(); f.add_arcs_with_capacity(A, B, cap); f.solve(0, v)
                if f.optimal_flow() < best * 1e6 - 50:
                    new.add(frozenset(int(z) for z in f.get_source_side_min_cut()))
                if len(new) > 30:
                    break
        if not new:
            break
        for S in new:
            cuts.append((S, lp.Add(sum(X[i] for i, (a, b) in enumerate(E) if (a in S) != (b in S)) >= t)))
    rings = [S if 2 * len(S) <= V else frozenset(range(V)) - S for S, c in cuts if abs(c.dual_value()) > 1e-7]
    return best, sorted(map(sorted, rings))


def find_weights(n, N, rings, size=7):
    V, E = (2 * n + 1) * N, leaps_of(n, N)
    where = [-1] * V
    for i, S in enumerate(rings):
        for v in S:
            where[v] = i
    lp = pywraplp.Solver.CreateSolver("GLOP")
    w = [lp.NumVar(-size, size, "") for _ in range(V)]
    over = [lp.NumVar(0, 99, "") for _ in E]
    for (a, b), z in zip(E, over):
        lp.Add(z + w[a] + w[b] >= (0 if where[a] == where[b] else (where[a] >= 0) + (where[b] >= 0)))
    lp.Minimize(2 * sum(w) + sum(over)); lp.Solve()
    return [round(z.solution_value()) for z in w], lp.Objective().Value()


if __name__ == "__main__":
    n, N = int(sys.argv[1]), int(sys.argv[2])
    best, rings = find_rings(n, N)
    print("hall %d x %d: best possible t = %.4f (a tour needs 2)" % (2 * n + 1, N, best))
    if rings and best < 1.999:
        w, most = find_weights(n, N, rings)
        print(len(rings), "sets of sizes", sorted({len(S) for S in rings}), "need", 2 * len(rings), "leaps out, at most", round(most), "can leave")
        for i, S in enumerate(rings):
            print("set", i, "(row, column):", " ".join("%d,%d" % (v // N, v % N) for v in S))
