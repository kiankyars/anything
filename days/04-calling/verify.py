#!/usr/bin/env python3
"""Four calling birds: checks for "13 birds need 17 telephone lines".

    python3 verify.py          (standard library only, well under a minute)
    python3 verify.py --full   (also compiles src/schedules.cpp with g++ and repeats the whole search that rules
                                out 16 lines for 13 birds; roughly 20 seconds more)

The rules.  n birds each know one piece of news.  Time passes in rounds.  In a round every bird takes part in at
most one call; a call shares everything both birds know.  Everybody must know everything after the smallest
possible number of rounds.  A "line" joins two birds and can be used again in later rounds.
Question: how few lines are enough?
"""
import json, os, subprocess, sys, tempfile, time
from fractions import Fraction
from itertools import combinations, product
from math import factorial, gcd

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = json.load(open(os.path.join(HERE, "data.json")))
failures = 0


def report(ok, text):
    global failures
    failures += not ok
    print(("PASS " if ok else "FAIL ") + text, flush=True)


def least_rounds(n):
    """Knodel 1975: ceil(log2 n) rounds for even n, one more for odd n > 1."""
    p = 0
    while 2 ** p < n:
        p += 1
    return p + 1 if n % 2 and n > 1 else p


# ---------------------------------------------------------------- 1. the networks that work
def play(n, rounds):
    """Play the calls; return (number of lines used, does everybody know everything?)."""
    knows = [1 << b for b in range(n)]
    lines = set()
    for calls in rounds:
        busy = set()
        for a, b in calls:
            if a == b or a in busy or b in busy or not (0 <= a < n and 0 <= b < n):
                return None, False
            busy |= {a, b}
            lines.add((min(a, b), max(a, b)))
            knows[a] = knows[b] = knows[a] | knows[b]
    return len(lines), all(k == 2 ** n - 1 for k in knows)


# ---------------------------------------------------------------- 2. can THIS network do it?  (exhaustive)
def popcount(x):
    return bin(x).count("1")


def bits(x):
    while x:
        b = x & -x
        yield b.bit_length() - 1
        x ^= b


class Network:
    def __init__(self, n, T, adj):
        self.n, self.T, self.adj, self.all = n, T, adj, 2 ** n - 1
        self.memo_t, self.memo_g = {}, {}

    def tree(self, w, parent, k):
        """Most birds that w (just told by parent) can be responsible for within k rounds if no two chains ever meet."""
        key = (w, parent, k)
        r = self.memo_t.get(key)
        if r is None:
            kids = [x for x in bits(self.adj[w]) if x != parent]
            best = {0: 0}
            top = 0
            for i in range(1, min(k, len(kids)) + 1):
                nxt = {}
                for mask, val in best.items():
                    for a, x in enumerate(kids):
                        if not mask >> a & 1:
                            v = val + self.tree(x, w, k - i)
                            m2 = mask | 1 << a
                            if nxt.get(m2, -1) < v:
                                nxt[m2] = v
                best = nxt
                top = max(top, max(best.values()))
            r = self.memo_t[key] = 1 + top
        return r

    def can_spread(self, S, k):
        """Can news known exactly to the set S reach everybody in k more rounds (ignoring all other news)?"""
        if S == self.all:
            return True
        if popcount(S) << k < self.n:
            return False
        r = self.memo_g.get((S, k))
        if r is None:
            r = self.memo_g[(S, k)] = self._spread(list(bits(S)), S, 0, k)
        return r

    def _spread(self, todo, S, got, k):
        for i, w in enumerate(todo):
            free = self.adj[w] & ~S & ~got
            if free:
                return any(self._spread(todo[i + 1:], S, got | 1 << x, k) for x in bits(free))
        return got != 0 and self.can_spread(S | got, k - 1)

    def first_round_possible(self, reach1, reach2):
        """Is there a set of disjoint calls covering every bird that cannot afford to stay silent in round 1?"""
        n = self.n
        must = [v for v in range(n) if not reach1(v)]
        ok = [0] * n
        for v in range(n):
            for w in bits(self.adj[v]):
                if w > v and reach2(v, w):
                    ok[v] |= 1 << w
                    ok[w] |= 1 << v

        def cover(must, free):
            if not must:
                return True
            v = min(must, key=lambda u: popcount(ok[u] & free))
            rest = [u for u in must if u != v]
            return any(cover([u for u in rest if u != w], free & ~(1 << v) & ~(1 << w)) for w in bits(ok[v] & free))

        return cover(must, self.all)

    def matchings(self):
        n, adj, out, mate = self.n, self.adj, [], list(range(self.n))

        def go(v, used, idle):
            while v < n and used >> v & 1:
                v += 1
            if v == n:
                out.append(tuple(mate))
                return
            for w in bits(adj[v] & ~used & ~idle & ~((2 << v) - 1)):
                mate[v], mate[w] = w, v
                go(v + 1, used | 1 << v | 1 << w, idle)
                mate[v], mate[w] = v, w
            if not adj[v] & idle:              # two neighbours never both stay silent: an extra call cannot hurt
                go(v + 1, used, idle | 1 << v)

        go(0, 0, 0)
        return out

    def solvable(self):
        n, T, tree = self.n, self.T, self.tree
        if any(tree(v, None, T) < n for v in range(n)):
            return False
        if not self.first_round_possible(lambda v: tree(v, None, T - 1) >= n,
                                         lambda v, w: tree(v, w, T - 1) + tree(w, v, T - 1) >= n):
            return False
        good = self.can_spread
        if not self.first_round_possible(lambda v: good(1 << v, T - 1), lambda v, w: good(1 << v | 1 << w, T - 1)):
            return False
        if not all(good(1 << v, T) for v in range(n)):
            return False
        M = self.matchings()

        def go(t, knows):                      # knows[i] = news known to bird i after t rounds
            for mate in M:
                new = [knows[i] | knows[mate[i]] for i in range(n)]
                if t + 1 == T:
                    if all(k == self.all for k in new):
                        return True
                    continue
                holders = [0] * n
                for i in range(n):
                    for a in bits(new[i]):
                        holders[a] |= 1 << i
                if all(good(h, T - t - 1) for h in holders) and go(t + 1, new):
                    return True
            return False

        return go(0, [1 << i for i in range(n)])


# ---------------------------------------------------------------- 3. ALL networks with n birds and m lines
# If a network works, it still works with extra lines; so "no network with m lines" also excludes fewer lines.
def canon(k, adj):
    """A name for the graph that does not depend on the numbering (colour refinement plus branching)."""
    def refine(col):
        while True:
            sig = [(col[v], tuple(sorted(col[w] for w in bits(adj[v])))) for v in range(k)]
            order = {s: i for i, s in enumerate(sorted(set(sig)))}
            new = [order[s] for s in sig]
            if len(order) == len(set(col)):
                return new
            col = new

    def go(col):
        col = refine(col)
        groups = {}
        for v in range(k):
            groups.setdefault(col[v], []).append(v)
        for c in sorted(groups):
            if len(groups[c]) > 1:
                best, tried = None, set()
                for v in groups[c]:
                    if adj[v] in tried:        # same friends as a bird already tried: nothing new
                        continue
                    tried.add(adj[v])
                    c2 = [2 * x + 1 for x in col]
                    c2[v] -= 1
                    r = go(c2)
                    if best is None or r < best:
                        best = r
                return best
        return tuple(sorted((min(col[v], col[w]), max(col[v], col[w])) for v in range(k) for w in bits(adj[v]) if w > v))

    return (k, go([0] * k))


def tree_name(k, adj):
    """The bracket code of a tree, rooted at its middle."""
    def code(v, parent):
        return "(" + "".join(sorted(code(w, v) for w in bits(adj[v]) if w != parent)) + ")"
    deg, left, layer = [popcount(a) for a in adj], k, [v for v in range(k) if popcount(adj[v]) <= 1]
    while left > 2:
        left -= len(layer)
        nxt = []
        for v in layer:
            deg[v] = 0
            for w in bits(adj[v]):
                if deg[w] > 1:
                    deg[w] -= 1
                    if deg[w] == 1:
                        nxt.append(w)
        layer = nxt
    return min(code(v, None) for v in layer)


def cores(extra, kmax):
    """All connected graphs with k <= kmax birds, k+extra lines and at least two lines at every bird.
    extra=0: rings.  extra+1 from extra: put back one "ear" (a chain between two birds, a loop, or a loop on a stalk)."""
    if extra == 0:
        return [(k, [1 << (i + 1) % k | 1 << (i - 1) % k for i in range(k)]) for k in range(3, kmax + 1)]
    seen, out = set(), []

    def add(k, adj, new_lines):
        a = adj + [0] * (k - len(adj))
        for x, y in new_lines:
            if x == y or a[x] >> y & 1:
                return
            a[x] |= 1 << y
            a[y] |= 1 << x
        c = canon(k, a)
        if c not in seen:
            seen.add(c)
            out.append((k, a))

    for k, adj in cores(extra - 1, kmax):
        for inner in range(0, kmax - k + 1):
            chain = list(range(k, k + inner))
            for u, v in combinations(range(k), 2):
                add(k + inner, adj, list(zip([u] + chain, chain + [v])))
            if inner >= 2:
                for u in range(k):
                    add(k + inner, adj, list(zip([u] + chain, chain + [u])))
            for loop in range(3, inner + 1):   # stalk of inner-loop birds, then a loop of `loop` birds
                for u in range(k):
                    a = chain[inner - loop]
                    add(k + inner, adj, list(zip([u] + chain[:-1], chain)) + [(chain[-1], a)])
    return out


def networks(n, m, T):
    """Every connected network with n birds and m >= n lines in which no two one-line birds share their friend
    (such a pair would both have to call the friend in round 1): a core, then layer upon layer of one-line birds.
    Networks with two birds more than T calls apart are skipped, they are hopeless."""
    def spheres(k, adj):
        balls = []
        for v in range(k):
            seen, b = 1 << v, [1 << v]
            for _ in range(T):
                new = seen
                for x in bits(seen):
                    new |= adj[x]
                seen = new
                b.append(seen)
            balls.append(b)
        return balls

    def rec(k, adj, leaves, left):
        if left == 0:
            yield adj
            return
        full, balls = 2 ** k - 1, spheres(k, adj)
        if any(b[T] != full for b in balls):
            return
        allow = [v for v in range(k) if balls[v][T - 1] == full]
        if any(v not in allow for v in leaves) or any(not balls[u][T - 2] >> v & 1 for u, v in combinations(leaves, 2)):
            return
        rest = [v for v in allow if v not in leaves]                       # last layer: at most one new bird each
        if len(leaves) <= left:
            for more in combinations(rest, left - len(leaves)):
                hosts = list(leaves) + list(more)
                if all(balls[u][T - 2] >> v & 1 for u, v in combinations(hosts, 2)):
                    yield attach(k, adj, hosts)
        for size in range(max(1, len(leaves)), left // 2 + 1):             # a layer that gets a further layer on top
            for more in multisets(range(k), size - len(leaves)):
                yield from rec(k + size, attach(k, adj, list(leaves) + list(more)), list(range(k, k + size)), left - size)

    def attach(k, adj, hosts):
        a = adj + [0] * len(hosts)
        for i, h in enumerate(hosts):
            a[h] |= 1 << k + i
            a[k + i] = 1 << h
        return a

    def multisets(items, r, start=0):
        items = list(items)
        if r == 0:
            yield ()
            return
        for i in range(start, len(items)):
            for t in multisets(items, r - 1, i):
                yield (items[i],) + t

    for k, adj in cores(m - n, n):
        yield from rec(k, adj, [], n - k)


def count_connected(n, m):
    """How many different connected networks with n birds and m lines exist?  (Polya counting, no list needed)"""
    def partitions(k, largest):
        if k == 0:
            yield []
        for p in range(min(k, largest), 0, -1):
            for rest in partitions(k - p, p):
                yield [p] + rest

    def times(a, b):
        c = [0] * (m + 1)
        for i, x in enumerate(a):
            if x:
                for j in range(m + 1 - i):
                    c[i + j] += x * b[j]
        return c

    graphs = [[Fraction(1)] + [Fraction(0)] * m]                  # graphs[k][e]: networks with k birds, e lines, connected or not
    for k in range(1, n + 1):
        total = [Fraction(0)] * (m + 1)
        for part in partitions(k, k):
            weight, cycles = 1, []                                # cycles of the renaming on the pairs of birds
            for p in set(part):
                weight *= p ** part.count(p) * factorial(part.count(p))
            for i, p in enumerate(part):
                cycles += [p] * ((p - 1) // 2) + ([p // 2] if p % 2 == 0 else [])
                for q in part[i + 1:]:
                    cycles += [p * q // gcd(p, q)] * gcd(p, q)
            poly = [1] + [0] * m
            for c in cycles:
                for e in range(m, c - 1, -1):
                    poly[e] += poly[e - c]
            total = [t + Fraction(x, weight) for t, x in zip(total, poly)]
        graphs.append(total)
    logs = [None]                                                 # logarithm of the generating function
    for k in range(1, n + 1):
        a = [k * x for x in graphs[k]]
        for i in range(1, k):
            a = [x - i * y for x, y in zip(a, times(logs[i], graphs[k - i]))]
        logs.append([x / k for x in a])
    mobius = [0, 1, -1, -1, 0, -1, 1, -1, 0, 0, 1, -1, 0, -1, 1, 1, 0, -1]
    return sum(Fraction(mobius[j], j) * logs[n // j][m // j] for j in range(1, n + 1) if n % j == 0 and m % j == 0)


def nobody_can(n, m):
    """True if no network with n birds and m lines works.  Returns also the number of networks examined."""
    T, count = least_rounds(n), 0
    for adj in networks(n, m, T):
        count += 1
        if Network(n, T, adj).solvable():
            return False, count
    return True, count


def main():
    t0 = time.time()
    table = {row["n"]: row for row in DATA["table"]}

    ok = True
    for n, row in table.items():
        lines, done = play(n, row["schedule"])
        ok &= done and lines == row["lines"] and len(row["schedule"]) == least_rounds(n) == row["rounds"]
    report(ok, "networks: for n=1..%d the listed calls tell everybody everything, in the minimum number of rounds, using %s lines"
           % (max(table), ",".join(str(table[n]["lines"]) for n in sorted(table))))
    lines, done = play(13, table[13]["schedule"])
    report(done and lines == 17, "13 birds: 17 lines are enough (5 rounds)")
    all13 = [[[(int(c[0], 13), int(c[1], 13)) for c in (r[i:i + 2] for i in range(0, len(r), 2))] for r in s.split("|")]
             for s in DATA["all13"]]
    ok = all(len(s) == 5 and play(13, s) == (17, True) for s in all13)
    names = {canon(13, adjacency(13, s)) for s in all13}
    report(ok and len(names) == len(all13) == 294, "13 birds: all %d listed 17-line networks work, and no two are the same" % len(names))

    near = DATA["near_miss13"]
    knows = [1 << b for b in range(13)]
    for calls in near["schedule"]:
        for a, b in calls:
            knows[a] = knows[b] = knows[a] | knows[b]
    ok = len(near["schedule"]) == 5 and play(13, near["schedule"])[0] == 16
    ok = ok and sum(map(popcount, knows)) == 168 and not knows[near["bird"]] >> near["misses"] & 1
    report(ok, "13 birds, 16 lines, 5 rounds: the near miss fills 168 of the 169 boxes (bird %d never hears the news of bird %d)" % (near["bird"], near["misses"]))
    report([count_connected(13, m) for m in (12, 13, 14, 15, 16)] == [1301, 13999, 93569, 489387, 2179949],
           "13 birds: Polya's formula gives 2,179,949 connected networks with 16 lines, as many as method 1 went through")
    s = DATA["search17"]
    report(count_connected(17, 19) == s["networks"] == 81134475 and s["work"] == 0,
           "17 birds: Polya's formula gives 81,134,475 connected networks with 19 lines, as many as the search went through")

    # fewer rounds are impossible: in an odd flock somebody is silent in round 1, and her news at most doubles afterwards
    report(all(2 ** (least_rounds(n) - 1 - (n % 2)) < n for n in range(2, 65)), "rounds: the doubling argument shows that fewer rounds never suffice (n<=64)")

    # counting: the first call with a friend in round i carries a bird's news to at most 2^(T-i) birds; a repeated call in round i
    # loses 2^(T-i) again, because the friend could have told somebody new.  Read backwards in time, the same sum bounds how
    # much news the bird can collect.  How few friends allow ANY pattern of calls (0 = silent) that reaches n in both directions?
    def degree_bound(n):
        T, d = least_rounds(n), 0

        def reach(pattern):
            met, total = set(), 1
            for i, friend in enumerate(pattern, 1):
                if friend:
                    total += -2 ** (T - i) if friend in met else 2 ** (T - i)
                    met.add(friend)
            return total
        while not any(min(reach(p), reach(p[::-1])) >= n for p in product(range(d + 1), repeat=T)):
            d += 1
        return -(-n * d // 2)
    report(all(degree_bound(n) == table[n]["lines"] for n in (2, 4, 6, 8, 12, 14, 16)), "counting alone proves the values for 2, 4, 6, 8, 12, 14 and 16 birds")

    # 5, 7, 9 and 11 birds need n lines, that is, a network with exactly one ring; a network without a ring (a tree) never works:
    for n in (5, 7, 9, 11):
        good = 0
        for adj in networks(n, n, least_rounds(n)):
            good += Network(n, least_rounds(n), adj).solvable()
        report(good > 0, "%d birds: some network with %d lines works" % (n, n))
    for n in (5, 7, 9, 11, 13):
        ok, c = no_tree(n)
        report(ok, "%d birds: %d lines are never enough (all %d trees tested)" % (n, n - 1, c))
    ok, c = nobody_can(10, 12)
    report(ok, "10 birds: 12 lines are never enough (%d networks tested)" % c)
    ok, c = nobody_can(13, 14)
    report(ok, "13 birds: 14 lines are never enough (%d networks tested)" % c)
    if "--full" in sys.argv:
        big_search()
    else:
        print("note: that 15 and 16 lines are not enough for 13 birds is the big search; run  python3 verify.py --full")
    print("time: %.0f s" % (time.time() - t0))
    sys.exit(1 if failures else 0)


def big_search():
    """Compile method 2 and let it try every schedule for 13 birds, 5 rounds, at most 16 lines."""
    with tempfile.TemporaryDirectory() as folder:
        program = os.path.join(folder, "schedules")
        subprocess.run(["g++", "-O3", "-march=native", "-Wno-psabi", "-o", program, os.path.join(HERE, "src", "schedules.cpp")], check=True)

        def run(*args):
            return subprocess.run([program] + [str(a) for a in args], stdout=subprocess.PIPE, universal_newlines=True, check=True).stdout
        for n in (5, 6, 7, 8, 9, 10, 11, 12, 14):
            T, m = least_rounds(n), table_lines(n)
            report("WORKS" in run(n, T, m) and "WORKS" not in run(n, T, m - 1), "program schedules: %d birds need %d lines" % (n, m))
        report("WORKS" in run(13, 5, 17, 48, 64), "program schedules: finds a way for 13 birds with 17 lines")
        text = run(13, 5, 16)
        report(text.count("-> impossible") == 64 and "WORKS" not in text and " 64 openings, 0 successful schedules" in text,
               "program schedules: 13 birds with 16 lines or fewer: all 64 openings are impossible")


def table_lines(n):
    return [row["lines"] for row in DATA["table"] if row["n"] == n][0]


def adjacency(n, rounds):
    adj = [0] * n
    for calls in rounds:
        for a, b in calls:
            adj[a] |= 1 << b
            adj[b] |= 1 << a
    return adj


def no_tree(n):
    """Every tree with n birds, built leaf by leaf."""
    level = {"": [0]}
    for k in range(1, n):
        nxt = {}
        for adj in level.values():
            for v in range(k):
                a = adj + [1 << v]
                a[v] |= 1 << k
                nxt.setdefault(tree_name(k + 1, a), a)
        level = nxt
    T = least_rounds(n)
    return not any(Network(n, T, a).solvable() for a in level.values()), len(level)


if __name__ == "__main__":
    main()
