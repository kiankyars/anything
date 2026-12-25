#!/usr/bin/env python3
"""Builds data.json (for the web page) from tours.json. Also makes the 'join the dance' puzzles:
small boards where every lord already has two partners but the dance is split into loops; swapping the used and
unused leaps around a ring keeps everybody at two partners and merges or splits loops."""
import base64, bz2, collections, json, os, sys
D = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
sys.path.insert(0, D)
import verify as v


def graph(n, N):
    M = 2 * n + 1
    E = [(x * N + y, (x + dx) * N + y + dy) for x in range(M) for y in range(N) if (x + y) % 2 == 0
         for dx, dy in v.leaps(n) if 0 <= x + dx < M and 0 <= y + dy < N]
    return M * N, E


def factors(V, E):
    """all ways to give every square exactly two leaps"""
    inc = [[] for _ in range(V)]
    for i, (a, b) in enumerate(E):
        inc[a].append(i); inc[b].append(i)
    st, cnt, fr, out = [-1] * len(E), [0] * V, [len(x) for x in inc], []

    def setv(i, val, tr, Q):
        st[i] = val; tr.append(i)
        for u in E[i]:
            fr[u] -= 1; cnt[u] += val; Q.append(u)

    def prop(Q, tr):
        while Q:
            u = Q.pop()
            if cnt[u] > 2 or cnt[u] + fr[u] < 2:
                return False
            if fr[u] and (cnt[u] == 2 or cnt[u] + fr[u] == 2):
                val = 0 if cnt[u] == 2 else 1
                for i in inc[u]:
                    if st[i] < 0:
                        setv(i, val, tr, Q)
        return True

    def undo(tr):
        for i in reversed(tr):
            for u in E[i]:
                fr[u] += 1; cnt[u] -= st[i]
            st[i] = -1

    def rec():
        i = next((i for i in range(len(E)) if st[i] < 0), None)
        if i is None:
            out.append(tuple(i for i in range(len(E)) if st[i] == 1)); return
        for val in (1, 0):
            tr, Q = [], []
            setv(i, val, tr, Q)
            if prop(Q, tr):
                rec()
            undo(tr)
    tr = []
    if prop(list(range(V)), tr):
        rec()
    return out


def loops(V, E, F):
    nb = [[] for _ in range(V)]
    for i in F:
        a, b = E[i]; nb[a].append(b); nb[b].append(a)
    seen, c = [0] * V, 0
    for u in range(V):
        if not seen[u]:
            c += 1; p = -1
            while not seen[u]:
                seen[u] = 1
                w = nb[u][0] if nb[u][0] != p else nb[u][1]
                p, u = u, w
    return c


def rings(V, E, F, Lmax):
    """alternating rings with at most Lmax leaps, as ordered lists of leaps"""
    inF = [0] * len(E)
    for i in F:
        inF[i] = 1
    out = [[] for _ in range(V)]
    for i, (a, b) in enumerate(E):
        (out[b] if inF[i] else out[a]).append((a, i) if inF[i] else (b, i))
    res = {}
    for v0 in range(V):
        stack = [(v0, (), frozenset([v0]))]
        while stack:
            u, path, vis = stack.pop()
            for w, i in out[u]:
                if w == v0:
                    res.setdefault(frozenset(path + (i,)), path + (i,))
                elif w > v0 and w not in vis and len(path) + 1 < Lmax:
                    stack.append((w, path + (i,), vis | {w}))
    return res


def puzzle(n, N, Lmax, want_loops, want_dist):
    V, E = graph(n, N)
    Fs = factors(V, E)
    idx = {f: i for i, f in enumerate(Fs)}
    L = [loops(V, E, f) for f in Fs]
    ringid, order, adj = {}, [], []
    for f in Fs:
        s, a = set(f), []
        for r, o in sorted(rings(V, E, f, Lmax).items(), key=lambda t: t[1]):
            if r not in ringid:
                ringid[r] = len(order); order.append(o)
            a.append((idx[tuple(sorted(s ^ r))], ringid[r]))
        adj.append(a)
    dist, nxt, q = [-1] * len(Fs), [None] * len(Fs), collections.deque(i for i, l in enumerate(L) if l == 1)
    for i in q:
        dist[i] = 0
    while q:
        i = q.popleft()
        for j, r in adj[i]:
            if dist[j] < 0:
                dist[j], nxt[j] = dist[i] + 1, (i, r); q.append(j)
    start = next(i for i in range(len(Fs)) if L[i] == want_loops and dist[i] == want_dist)
    sol, i = [], start
    while dist[i]:
        i, r = nxt[i]; sol.append(r)
    xy = lambda u: [u // N, u % N]
    always = set(Fs[0]).intersection(*map(set, Fs))
    return {"n": n, "leaper": [n, n + 1], "rows": 2 * n + 1, "columns": N, "leaps": [xy(a) + xy(b) for a, b in E],
            "start_used": list(Fs[start]), "always_used": sorted(always), "rings": [list(o) for o in order],
            "loops_at_start": L[start], "fewest_swaps": dist[start], "one_solution": sol,
            "ways_to_pair_everybody": len(Fs), "closed_tours": L.count(1)}


def main():
    T = json.load(open(os.path.join(D, "tours.json")))["tours"]
    top = max(map(int, T))
    table = [{"n": n, "leaper": [n, n + 1], "rows": 2 * n + 1, "columns": T[str(n)]["columns"],
              "squares": (2 * n + 1) * T[str(n)]["columns"], "triangle_2n": n * (2 * n + 1),
              "known_before": n <= 11} for n in range(1, top + 1)]
    show = {}
    for n in range(1, 15):
        t = T[str(n)]
        show[str(n)] = {"rows": 2 * n + 1, "columns": t["columns"], "start": [0, 0],
                        "moves": bz2.decompress(base64.b64decode(t["bz2"])).decode()}
    obs = []
    for n, N in ((1, 3), (3, 18), (3, 20), (4, 34), (4, 36), (5, 54), (12, 300)):
        H, G = v.hosts_and_guests(n, N)
        need = 2 * (2 * n + 1) * len(H); seats = 2 * (2 * n + 1) * len(G)
        leak = need - seats - v.surplus(n, N, H, G, lambda d: 2 * d)
        obs.append({"n": n, "rows": 2 * n + 1, "columns": N, "host_columns": sorted(H), "guest_columns": sorted(G),
                    "leap_ends_needed": need, "guest_seats": seats, "leaps_to_other_columns_at_most": leak,
                    "short_by": need - seats - leak})
    data = {"door": 10, "title": "Ten lords a-leaping",
            "one_line": "A lord who leaps %d one way and %d the other can only dance through a whole hall %d squares wide and get home "
                        "if the hall is longer than 1+2+...+%d = %d." % (12, 13, 25, 24, 300),
            "formula": {"smallest_columns": "for n = 3, 5 and 7..%d: the smallest even number above 1+2+...+2n = n(2n+1)" % top,
                        "lower_bound": "proved for every n >= 1", "equality_checked_up_to_n": top,
                        "exceptions": {"1": 10, "2": 16, "4": 46, "6": 92}},
            "letters": {chr(97 + i): ["%s%s" % ("+" if a > 0 else "-", "n" if abs(a) == 1 else "(n+1)") for a in d]
                        for i, d in enumerate(v.leaps(1))},
            "letters_note": "each letter is one leap: [change of row, change of column]; start at row 0, column 0",
            "table": table, "tours": show, "too_narrow": obs,
            "join_the_dance": [puzzle(1, 10, 6, 5, 2), puzzle(2, 16, 8, 8, 5), puzzle(3, 22, 6, 7, 4)]}
    s = json.dumps(data, separators=(",", ":"))
    open(os.path.join(D, "data.json"), "w").write(s)
    print("data.json", len(s), "bytes; tours up to n =", top)


if __name__ == "__main__":
    main()
