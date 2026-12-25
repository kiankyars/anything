#!/usr/bin/env python3
"""Day 10 - Ten lords a-leaping. Checks every claim in README.md with the Python standard library only.

Board: rows x = 0..2n, columns y = 0..N-1.  An {n,n+1}-leaper moves n one way and n+1 the other.
Run:  python3 verify.py
"""
import base64, bz2, json, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
T0 = time.time()
bad = 0


def report(ok, text):
    global bad
    bad += not ok
    print(("PASS " if ok else "FAIL ") + text, flush=True)


def leaps(n):
    """the eight leaps, in the order of the letters a..h"""
    r, s = n, n + 1
    return [(r, s), (r, -s), (-r, s), (-r, -s), (s, r), (s, -r), (-s, r), (-s, -r)]


def bound(n):
    """smallest even number larger than n(2n+1)"""
    return n * (2 * n + 1) // 2 * 2 + 2


# ---------------------------------------------------------------- 1. the closed tours
def closed_tour(n, N, word):
    """follow the letters from the corner: legal leaps, every square exactly once, back home"""
    M, mv = 2 * n + 1, leaps(n)
    seen = bytearray(M * N)
    x = y = 0
    for ch in word:
        dx, dy = mv[ord(ch) - 97]
        x += dx
        y += dy
        if not (0 <= x < M and 0 <= y < N) or seen[x * N + y]:
            return False
        seen[x * N + y] = 1
    return (x, y) == (0, 0) and len(word) == M * N


# ---------------------------------------------------------------- 2. why narrower boards fail
def blocked(n, N):
    """the widths ruled out by counting: up to 1+2+..+2n, and from 2n(n+1)+1 up to 1+2+..+(2n+1)"""
    return N <= n * (2 * n + 1) or 2 * n * (n + 1) < N <= (n + 1) * (2 * n + 1)


def hosts_and_guests(n, N):
    """The two sets of columns from the proof in README.md, for every blocked width N."""
    r, s, k = n, n + 1, 1
    while N > 2 * s * k + k:
        k += 1
    H, G = set(), set()
    if k <= n and N <= 2 * s * k - k or k == s:  # stripes: k stripes of k host columns, guests in between
        c = max(0, N - (2 * k - 1) * s)
        for i in range(k):
            for j in range(k):
                H.add(c + 2 * s * i + j)
                if i < k - 1:
                    G.add(c + s + 2 * s * i + j)
    else:                                        # two triangles and a bridge, on the grid y = p*s + q*r
        j = N - 2 * s * k
        t = min(k + 1, n)                        # side of the triangles
        cells = set()
        for p in range(t):
            for q in range(-p, 1):
                cells |= {(p, q), (2 * k + j - 1 - p, 1 - j - q)}
        cells |= {(p, q) for p in range(t, 2 * k + j - t) for q in range(1 - j, 1)}
        cells |= {(p, q) for p in range(2 * k + j - t, t) for q in range(1, 1 - j)}
        for p, q in cells:
            (G if (p + q) % 2 else H).add(p * s + q * r)
    return H, G


def surplus(n, N, H, G, count_leaps):
    """leap-ends the host squares need, minus the most that guests and leaks can offer (halved)"""
    leak = 0
    for y in H:
        for d in (n, n + 1):
            for z in (y - d, y + d):
                if 0 <= z < N and z not in G:
                    leak += count_leaps(d)
    return 2 * (2 * n + 1) * (len(H) - len(G)) - leak


def brute_count(n, d):
    """number of leaps between two columns that are d apart, counted square by square"""
    M = 2 * n + 1
    return sum(1 for x in range(M) for (dx, dy) in leaps(n) if dy == d and 0 <= x + dx < M)


# ---------------------------------------------------------------- 3. small exact searches (no theory)
def exact(n, N):
    """Is there a closed tour?  Plain search: every square picks two leaps, loops must not close early."""
    M = 2 * n + 1
    V = M * N
    nb = [[] for _ in range(V)]
    for x in range(M):
        for y in range(N):
            for dx, dy in leaps(n):
                if 0 <= x + dx < M and 0 <= y + dy < N:
                    nb[x * N + y].append((x + dx) * N + y + dy)
    sys.setrecursionlimit(10000)
    state = {}                 # edge -> 1 used / 0 forbidden
    used = [0] * V
    free = [len(a) for a in nb]
    end = list(range(V))       # other end of the path that ends here
    trail = []
    nused = [0]

    def setv(u, v, val, queue):
        e = (u, v) if u < v else (v, u)
        if e in state:
            return state[e] == val
        if val:
            if used[u] == 2 or used[v] == 2:
                return False
            if end[u] == v and nused[0] + 1 < V:      # would close a loop too early
                return False
            a, b = end[u], end[v]
            trail.append((e, 1, a, end[a], b, end[b]))
            end[a], end[b] = b, a
            used[u] += 1
            used[v] += 1
            nused[0] += 1
        else:
            trail.append((e, 0, 0, 0, 0, 0))
        state[e] = val
        free[u] -= 1
        free[v] -= 1
        queue += [u, v]
        return True

    def undo(mark):
        while len(trail) > mark:
            e, val, a, ea, b, eb = trail.pop()
            u, v = e
            del state[e]
            free[u] += 1
            free[v] += 1
            if val:
                used[u] -= 1
                used[v] -= 1
                nused[0] -= 1
                end[a], end[b] = ea, eb

    def settle(queue):
        while queue:
            u = queue.pop()
            if used[u] + free[u] < 2:
                return False
            if free[u] and (used[u] == 2 or used[u] + free[u] == 2):
                val = 0 if used[u] == 2 else 1
                for v in nb[u]:
                    e = (u, v) if u < v else (v, u)
                    if e not in state and not setv(u, v, val, queue):
                        return False
        return True

    def solve():
        best, bu = 9, -1
        for u in range(V):
            if free[u] and free[u] < best:
                best, bu = free[u], u
        if bu < 0:
            return True
        v = next(w for w in nb[bu] if ((bu, w) if bu < w else (w, bu)) not in state)
        for val in (1, 0):
            mark = len(trail)
            queue = []
            if setv(bu, v, val, queue) and settle(queue) and solve():
                return True
            undo(mark)
        return False

    return settle(list(range(V))) and solve()


def main():
    known = {1: 10, 2: 16, 3: 22, 4: 46, 5: 56, 6: 92, 7: 106, 8: 138, 9: 172, 10: 212, 11: 254}
    data = json.load(open(os.path.join(HERE, "tours.json")))["tours"]
    tours = {int(k): (v["columns"], bz2.decompress(base64.b64decode(v["bz2"])).decode()) for k, v in data.items()}
    top = max(tours)

    ok = all(closed_tour(n, N, w) for n, (N, w) in tours.items())
    report(ok, "closed tours: %d boards, n = %d..%d, every square visited once (largest %d x %d = %d squares)"
           % (len(tours), min(tours), top, 2 * top + 1, tours[top][0], (2 * top + 1) * tours[top][0]))
    report(all(tours[n][0] == N for n, N in known.items()), "tour widths for n = 1..11 equal the known OEIS values "
           + ",".join(str(tours[n][0]) for n in sorted(known)))
    new = [n for n in tours if n > 11]
    report(sorted(tours) == list(range(1, top + 1)) and all(tours[n][0] == bound(n) for n in tours if n >= 7),
           "for n = 7..%d the tour width is the smallest even number above n(2n+1)" % top)

    report(all(brute_count(n, d) == 2 * d for n in range(1, top + 1) for d in (n, n + 1)),
           "two columns d = n or n+1 apart are joined by exactly 2d leaps (counted, n <= %d)" % top)
    ok, checked, top_checked = True, 0, 0
    for n in range(1, top + 1):
        if time.time() - T0 > 35:                # slow machine: stop early, but say so in the line below
            break
        for N in range(1, (n + 1) * (2 * n + 1) + 1):
            if blocked(n, N):
                H, G = hosts_and_guests(n, N)
                ok &= all(0 <= y < N for y in H | G) and surplus(n, N, H, G, lambda d: 2 * d) > 0
                checked += 1
        top_checked = n
    report(ok and top_checked >= min(top, 12), "forbidden widths: hosts outnumber seats on all %d boards with N <= n(2n+1)"
           " or 2n(n+1) < N <= (n+1)(2n+1), n = 1..%d" % (checked, top_checked))

    small = {1: [2, 4, 6, 8], 2: [12, 14], 4: [38, 40]}
    ok = not any(exact(n, N) for n in small for N in small[n]) and exact(1, 10) and exact(2, 16)
    report(ok, "exact search from scratch: no tour on 3x2..3x8, 5x12, 5x14, 9x38, 9x40 (so a(1),a(2),a(4) = 10,16,46)")

    print("new values:", ", ".join("a(%d)=%d" % (n, tours[n][0]) for n in sorted(new)))
    print("%.1f s" % (time.time() - T0))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
