#!/usr/bin/env python3
"""Builds data.json (for the web page) from tours.json and halls.json. Also makes the 'join the dance' puzzles:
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


def circles(V, E, F, N):
    """the loops of a pairing, each as an ordered list of squares"""
    nb = [[] for _ in range(V)]
    for i in F:
        a, b = E[i]; nb[a].append(b); nb[b].append(a)
    seen, out = [0] * V, []
    for u in range(V):
        if not seen[u]:
            p = -1; out.append([])
            while not seen[u]:
                seen[u] = 1; out[-1].append([u // N, u % N])
                w = nb[u][0] if nb[u][0] != p else nb[u][1]
                p, u = u, w
    return out


def unlucky(n, sample):
    """the 2n+1 rings on the hall of length 2(n+1)^2, and (small hall only) a pairing with just two loops"""
    N = 2 * (n + 1) ** 2
    walks = v.twice_a_square(n, show=True); count, most = v.twice_a_square(n)
    out = {"n": n, "leaper": [n, n + 1], "rows": 2 * n + 1, "columns": N, "rings": [[list(c) for c in w] for w in walks],
           "leaps_out_needed": 2 * count, "leaps_out_at_most": most}
    if sample:
        V, E = graph(n, N); Fs = factors(V, E); L = [loops(V, E, f) for f in Fs]
        k = L.index(min(L)); sets = [set(map(tuple, w)) for w in walks]
        cyc = circles(V, E, Fs[k], N)
        shut = [i for i, r in enumerate(sets) if any(set(map(tuple, c)) == r for c in cyc)]
        out.update({"ways_to_pair_everybody": len(Fs), "fewest_loops": min(L), "example_pairing": cyc, "closed_ring_in_example": shut})
    return out


def pack(words, first):
    """The long tours in few bytes (arithmetic coding). At each leap the lord has at most eight squares to choose from; walls and used
    squares take most of them away. The choice is guessed from the free ones and from his last leaps, and only the surprise is stored.
    The web page unpacks this with the same guesses (function `unpack` in site/js/toys/10.js) and then replays every tour."""
    p, c, out = [.5] * 1064960, [0] * 1064960, bytearray()     # for each situation: how likely is the answer 1, and how often was it seen
    lo, hi = 0, 2 ** 32 - 1
    for n, word in enumerate(words, first):
        M, mv = 2 * n + 1, v.leaps(n)
        N = len(word) // M
        seen, x, y, h = bytearray(M * N), 0, 0, 0
        for ch in word:
            letter = ord(ch) - 97
            free = sum(1 << i for i, (a, b) in enumerate(mv) if 0 <= x + a < M and 0 <= y + b < N and not seen[(x + a) * N + y + b])
            left, node = free, 1
            for half in (4, 2, 1):                             # halve the eight letters three times; ask only where both halves are possible
                low, high, b = left & (1 << half) - 1, left >> half, letter // half % 2
                if low and high:
                    i, j = (free * 8 + h % 8) * 8 + node, 16384 + (free * 512 + h) * 8 + node
                    s, t = c[i] + .3, c[j] * c[j] * 4 + .02
                    q = (p[i] * s + p[j] * t) / (s + t)
                    mid = lo + int((hi - lo) * min(.9995, max(.0005, q)))
                    if b:
                        hi = mid
                    else:
                        lo = mid + 1
                    while lo >> 24 == hi >> 24:
                        out.append(hi >> 24)
                        lo, hi = (lo & 0xffffff) << 8, (hi & 0xffffff) << 8 | 255
                    for k in (i, j):
                        p[k] += (b - p[k]) / (c[k] + 1.6)
                        c[k] += c[k] < 60
                left, node = high if b else low, 2 * node + b
            a, b = mv[letter]
            x, y, h = x + a, y + b, (h * 8 + letter) % 512
            seen[x * N + y] = 1
    return base64.b64encode(bytes(out + hi.to_bytes(4, "big"))).decode()


def main():
    T = json.load(open(os.path.join(D, "tours.json")))
    words = [""] + bz2.decompress(base64.b64decode(T["bz2"])).decode().split()
    cols = [0] + T["columns"]
    top = len(cols) - 1
    table = [{"n": n, "leaper": [n, n + 1], "rows": 2 * n + 1, "columns": cols[n], "squares": (2 * n + 1) * cols[n],
              "triangle_2n": n * (2 * n + 1), "known_before": n <= 11} for n in range(1, top + 1)]
    show = {str(n): {"rows": 2 * n + 1, "columns": cols[n], "start": [0, 0], "moves": words[n]} for n in range(1, 13)}
    obs = []
    for n, N in ((1, 3), (3, 18), (3, 20), (4, 34), (4, 36), (5, 54), (12, 300)):
        H, G = v.hosts_and_guests(n, N)
        need = 2 * (2 * n + 1) * len(H); seats = 2 * (2 * n + 1) * len(G)
        leak = need - seats - v.surplus(n, N, H, G, lambda d: 2 * d)
        obs.append({"n": n, "rows": 2 * n + 1, "columns": N, "host_columns": sorted(H), "guest_columns": sorted(G),
                    "leap_ends_needed": need, "guest_seats": seats, "leaps_to_other_columns_at_most": leak,
                    "short_by": need - seats - leak})
    hall = json.load(open(os.path.join(D, "halls.json")))
    proof = json.loads(bz2.decompress(base64.b64decode(hall["bz2"])))
    which = []
    for k, h in hall["halls"].items():
        n = int(k)
        which.append({"n": n, "leaper": [n, n + 1], "rows": 2 * n + 1, "works": h["lengths_that_work_below"],
                      "works_from": h["every_even_length_from"], "pairs_but_no_tour": h["pairings_but_no_tour"],
                      "too_few_seats": [[1, n * (2 * n + 1)], [2 * n * (n + 1) + 1, (n + 1) * (2 * n + 1)]]})
    more = {str(n): {N: w for N, w in proof["tour"][str(n)].items() if int(N) <= m} for n, m in ((1, 16), (2, 30), (3, 44), (4, 56))}
    data = {"door": 10, "title": "Ten lords a-leaping",
            "one_line": "A lord who leaps %d one way and %d the other can only dance through a whole hall %d squares wide and get home "
                        "if the hall is longer than 1+2+...+%d = %d." % (12, 13, 25, 24, 300),
            "formula": {"smallest_columns": "for n = 3, 5 and 7..%d: the smallest even number above 1+2+...+2n = n(2n+1)" % top,
                        "lower_bound": "proved for every n >= 1", "equality_checked_up_to_n": top,
                        "exceptions": {"1": 10, "2": 16, "4": 46, "6": 92},
                        "always_fails": "length 2(n+1)^2 (twice a square), proved for every n >= 1"},
            "letters": {chr(97 + i): ["%s%s" % ("+" if a > 0 else "-", "n" if abs(a) == 1 else "(n+1)") for a in d]
                        for i, d in enumerate(v.leaps(1))},
            "letters_note": "each letter is one leap: [change of row, change of column]; start at row 0, column 0",
            "table": table, "tours": show, "packed_tours": {"first_n": 13, "last_n": top, "base64": pack(words[13:], 13),
                                                            "note": "the tours for the longer legs, packed by src/make_data.py, unpacked by site/js/toys/10.js"},
            "which_lengths_work": which,
            "which_lengths_note": "even lengths only (an odd number of squares can never work); too_few_seats lists ranges of lengths",
            "tours_by_length": more, "too_narrow": obs, "unlucky_lengths": [unlucky(2, True), unlucky(3, False)],
            "join_the_dance": [puzzle(1, 10, 6, 5, 2), puzzle(2, 16, 8, 8, 5), puzzle(3, 22, 6, 7, 4)]}
    s = json.dumps(data, separators=(",", ":"))
    open(os.path.join(D, "data.json"), "w").write(s)
    print("data.json", len(s), "bytes; tours up to n =", top)


if __name__ == "__main__":
    main()
