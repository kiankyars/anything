#!/usr/bin/env python3
"""Day 10 - Ten lords a-leaping. Checks every claim in README.md with the Python standard library only.

Board: rows x = 0..2n, columns y = 0..N-1.  An {n,n+1}-leaper moves n one way and n+1 the other.
Run:  python3 verify.py
"""
import base64, bz2, json, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
T0 = time.time()
CPU = time.process_time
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
def closed_tour(n, N, word, start=(0, 0), stop=None):
    """follow the letters: legal leaps, every square exactly once, back home (or, for an open tour, ending at stop)"""
    M, mv = 2 * n + 1, leaps(n)
    seen = bytearray(M * N)
    x, y = start
    if stop:
        seen[x * N + y] = 1
    for ch in word:
        dx, dy = mv[ord(ch) - 97]
        x += dx
        y += dy
        if not (0 <= x < M and 0 <= y < N) or seen[x * N + y]:
            return False
        seen[x * N + y] = 1
    return (x, y) == (stop or start) and len(word) == M * N - (1 if stop else 0)


# ---------------------------------------------------------------- 2. why shorter halls fail
def blocked(n, N):
    """the lengths N ruled out by counting: up to 1+2+..+2n, and from 2n(n+1)+1 up to 1+2+..+(2n+1)"""
    return N <= n * (2 * n + 1) or 2 * n * (n + 1) < N <= (n + 1) * (2 * n + 1)


def hosts_and_guests(n, N):
    """The two sets of columns from the proof in README.md, for every blocked length N."""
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


# ---------------------------------------------------------------- 4. which lengths work, for narrow halls
def lengthen(n, p, tile, word):
    """Put a tile (open tour of p columns) to the left of a hall with a closed tour.  The corner square (0,0) has only
    two leaps, so every closed tour uses the leap (0,0)-(n+1,n).  Take it out and send the dancer through the tile."""
    if word[0] != "e":                           # walk the tour the other way round, so that it starts with that leap
        word = word[::-1].translate(str.maketrans("abcdefgh", "dcbahgfe"))
    return "f" + tile + "a" + word[1:], (0, p)


def ring_proof(n, N, rings, digits):
    """Disjoint rings of squares; one closed tour has to leave each of them at least twice.  The weights w show that any
    way of giving every square two leaps leaves the rings fewer times than that in total, so some ring stays closed:
    leaps out <= 2*sum(w) + sum over all leaps ab of max(0, rings that ab leaves - w[a] - w[b])."""
    M = 2 * n + 1
    w = [int(digits[min(x, 2 * n - x) * N + y], 16) - 7 for x in range(M) for y in range(N)]
    ring = [-1] * (M * N)
    for i, rows in enumerate(rings):
        for x in range(M):
            for y in rows[min(x, 2 * n - x)]:
                if ring[x * N + y] != -1:
                    return False
                ring[x * N + y] = i
    most = 2 * sum(w)
    for x in range(M):
        for y in range(N):
            if (x + y) % 2 == 0:
                a = x * N + y
                for dx, dy in leaps(n):
                    if 0 <= x + dx < M and 0 <= y + dy < N:
                        b = (x + dx) * N + y + dy
                        leaves = 0 if ring[a] == ring[b] else (ring[a] >= 0) + (ring[b] >= 0)
                        most += max(0, leaves - w[a] - w[b])
    return ring.count(-1) == M * N - len(rings) * 2 * M and most < 2 * len(rings)


def complete_answer(n, info, tile, tours, rings):
    """True if the proof objects settle every even length for this n"""
    p, first = info["tile_columns"], info["every_even_length_from"]
    works = set(info["lengths_that_work_below"])
    ok = closed_tour(n, p, tile, (n + 1, p - n), (1, p - 1))          # the tile
    corner = [d for d in leaps(n) if d[0] >= 0 and d[1] >= 0 and d[0] < 2 * n + 1]
    ok &= sorted(corner) == [(n, n + 1), (n + 1, n)]                  # the corner has exactly two leaps
    need = works | set(range(first, first + p, 2))
    ok &= all(closed_tour(n, N, tours[str(N)]) for N in need)         # these lengths work; adding tiles gives the rest
    word, start = lengthen(n, p, tile, tours[str(first)])
    ok &= closed_tour(n, first + p, word, start)                      # (one glued tour, replayed as a test)
    for N in range(2, first, 2):                                      # and every other shorter length fails
        if N not in works and not blocked(n, N):
            ok &= ring_proof(n, N, rings[str(N)]["rings"], rings[str(N)]["w"])
    return ok


# ---------------------------------------------------------------- 5. twice a square is always unlucky: N = 2(n+1)^2
def twice_a_square(n, show=False):
    """The explicit rings and weights from README.md.  Returns (number of rings, most leaps that can leave rings)."""
    M, N = 2 * n + 1, 2 * (n + 1) ** 2
    w, inside = [], []
    for x in range(M):
        f = min(x, 2 * n - x)                    # row, counted from the nearer long wall
        for y in range(N):
            z = min(y, N - 1 - y)                # column, counted from the nearer end
            j = (z - n - 1) % M
            p = -2 if z < n else 0 if z == n or j in (n, 2 * n) else 1 if j < n else -1
            ring = f + z < n if z < n else p == 0 or z <= n + f
            w.append(p + (n < z <= n + f))
            inside.append(ring)
    nb = [[] for _ in range(M * N)]
    pairs = []
    for x in range(M):
        for y in range(N):
            if (x + y) % 2 == 0:
                for dx, dy in leaps(n):
                    if 0 <= x + dx < M and 0 <= y + dy < N:
                        a, b = x * N + y, (x + dx) * N + y + dy
                        pairs.append((a, b))
                        if inside[a] and inside[b] and w[a] + w[b] < 2:
                            nb[a].append(b)
                            nb[b].append(a)
    if any(len(nb[a]) != 2 for a in range(M * N) if inside[a]):
        return None
    name, rings, walks = [0] * (M * N), 0, []
    for a in range(M * N):
        if inside[a] and not name[a]:
            rings += 1
            b = a
            walks.append([])
            while b is not None:                 # walk once around the ring
                name[b] = rings
                walks[-1].append((b // N, b % N))
                b = next((c for c in nb[b] if not name[c]), None)
    most = 2 * sum(w)
    for a, b in pairs:
        leaves = 0 if name[a] == name[b] else (name[a] > 0) + (name[b] > 0)
        most += max(0, leaves - w[a] - w[b])
    return walks if show else (rings, most)


def main():
    known = {1: 10, 2: 16, 3: 22, 4: 46, 5: 56, 6: 92, 7: 106, 8: 138, 9: 172, 10: 212, 11: 254}
    data = json.load(open(os.path.join(HERE, "tours.json")))
    words = bz2.decompress(base64.b64decode(data["bz2"])).decode().split()
    tours = {n + 1: (data["columns"][n], w) for n, w in enumerate(words)}
    top = max(tours)

    ok = all(closed_tour(n, N, w) for n, (N, w) in tours.items())
    report(ok, "closed tours: %d boards, n = %d..%d, every square visited once (largest %d x %d = %d squares)"
           % (len(tours), min(tours), top, 2 * top + 1, tours[top][0], (2 * top + 1) * tours[top][0]))
    report(all(tours[n][0] == N for n, N in known.items()), "hall lengths for n = 1..11 equal the known OEIS values "
           + ",".join(str(tours[n][0]) for n in sorted(known)))
    new = [n for n in tours if n > 11]
    report(sorted(tours) == list(range(1, top + 1)) and all(tours[n][0] == bound(n) for n in tours if n >= 7),
           "for n = 7..%d the hall length is the smallest even number above n(2n+1)" % top)

    report(all(brute_count(n, d) == 2 * d for n in range(1, top + 1) for d in (n, n + 1)),
           "two columns d = n or n+1 apart are joined by exactly 2d leaps (counted, n <= %d)" % top)
    ok, checked, top_checked = True, 0, 0
    for n in range(1, top + 1):
        if CPU() > 35:                           # very slow machine: stop early, but say so in the line below
            break
        for N in range(1, (n + 1) * (2 * n + 1) + 1):
            if blocked(n, N):
                H, G = hosts_and_guests(n, N)
                ok &= all(0 <= y < N for y in H | G) and surplus(n, N, H, G, lambda d: 2 * d) > 0
                checked += 1
        top_checked = n
    report(ok and top_checked >= min(top, 12), "forbidden lengths: hosts outnumber seats in all %d halls of length N <= n(2n+1)"
           " or 2n(n+1) < N <= (n+1)(2n+1), n = 1..%d" % (checked, top_checked))

    small = {1: [2, 4, 6, 8], 2: [12, 14, 18], 4: [38, 40]}
    ok = not any(exact(n, N) for n in small for N in small[n]) and exact(1, 10) and exact(2, 16)
    report(ok, "exact search that uses no theory: no tour on 3x2..3x8, 5x12, 5x14, 5x18, 9x38, 9x40; tours on 3x10, 5x16")

    report(all(twice_a_square(n) == (2 * n + 1, 4 * n) for n in range(1, 17)),
           "length 2(n+1)^2 = 8, 18, 32, ...: 2n+1 rings need 4n+2 leaps out, at most 4n can leave (counted, n <= 16)")

    hall = json.load(open(os.path.join(HERE, "halls.json")))
    proof = json.loads(bz2.decompress(base64.b64decode(hall["bz2"])))
    for k, info in hall["halls"].items():
        n = int(k)
        some = ", ".join(map(str, info["lengths_that_work_below"]))
        report(complete_answer(n, info, proof["tile"][k], proof["tour"][k], proof["rings"][k]),
               "complete answer %2d wide: closed tours exactly for %severy even length from %d on"
               % (2 * n + 1, "length " + some + ", and " if some else "", info["every_even_length_from"]))

    print("new values:", ", ".join("a(%d)=%d" % (n, tours[n][0]) for n in sorted(new)))
    print("%.1f s of computing, %.1f s on the clock" % (CPU(), time.time() - T0))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
