#!/usr/bin/env python3
"""Checks for "Five gold rings: ringing five bells".  Python 3 standard library only.

    python3 verify.py          about half a minute: the checks below
    python3 verify.py --deep   a few minutes more: also recomputes the first NEW closed count (19 rows) in full

What is checked
  1. the graph: 120 rows, 7 changes, every change can be undone, all rows look alike
  2. counts recomputed from nothing by a method that shares no code with src/ (Python big integers used as bit sets)
     and compared with the table in data.json and with the terms published in the OEIS
  3. pieces of the new closed counts recomputed exactly (all touches that are in a given row half way round)
  4. the new large counts against an honest random sample (this can catch a blunder, it is not a proof)
  5. divisibility: closed counts must divide evenly into necklaces
  6. every touch printed in data.json is rung through, row by row
"""
import json, os, random, sys, time
from itertools import permutations

T0 = time.process_time()
HERE = os.path.dirname(os.path.abspath(__file__))
DATA = json.load(open(os.path.join(HERE, "data.json")))
OPEN = [int(x) for x in DATA["counts"]["open"]]      # OPEN[n-1]: n different rows, not coming home
LOOP = [int(x) for x in DATA["counts"]["closed"]]    # LOOP[n-1]: n different rows, then home
OEIS_LOOP = [1, 7, 18, 50, 120, 418, 2114, 10140, 41544, 164022, 730136, 3770982, 20541820, 110476618, 580834748,
             3013771544, 15539996378, 79715421726]                                                   # A324944
OEIS_OPEN = [1, 7, 42, 234, 1264, 6776, 36094, 190560, 997774, 5199588, 27025854, 140092710, 723510594, 3720320512,
             19044051770, 97051434120, 492383872912, 2486705768206]                                  # A324945
bad = 0


def check(ok, text):
    global bad
    bad += not ok
    print(("PASS " if ok else "FAIL ") + text + "   [%.0fs]" % (time.process_time() - T0), flush=True)
    return ok


popcount = int.bit_count if hasattr(int, "bit_count") else (lambda x: bin(x).count("1"))

# ---------------------------------------------------------------- 1. the graph
ROWS = ["".join(p) for p in permutations("12345")]
ID = {r: i for i, r in enumerate(ROWS)}
CHANGES = [((0, 1),), ((1, 2),), ((2, 3),), ((3, 4),), ((0, 1), (2, 3)), ((0, 1), (3, 4)), ((1, 2), (3, 4))]


def ring(row, change):
    r = list(row)
    for i, j in change:
        r[i], r[j] = r[j], r[i]
    return "".join(r)


NB = [[ID[ring(r, c)] for c in CHANGES] for r in ROWS]
moves_ok = all(abs(ROWS[v].index(b) - ROWS[t].index(b)) <= 1 for v in range(120) for t in NB[v] for b in "12345")
all_moves = sum(1 for r in ROWS for s in ROWS if r != s and all(abs(r.index(b) - s.index(b)) <= 1 for b in "12345"))
check(len(ROWS) == 120 and moves_ok and all_moves == 120 * 7 and all(v in NB[t] and len(set(NB[v])) == 7 for v in range(120) for t in NB[v]),
      "graph: 120 rows; exactly 7 changes from each row; every change can be undone")


def mul(a, b):
    return ID["".join(ROWS[a][int(c) - 1] for c in ROWS[b])]


def inv(a):
    return ID["".join(str(ROWS[a].index(c) + 1) for c in "12345")]


W0 = ID["54321"]
seen, CLASSES = set(), []   # rows x that must give equal counts: x, its inverse, and their mirror images
for x in range(1, 120):
    if x not in seen:
        o = {x, inv(x)}
        o |= {mul(mul(W0, y), W0) for y in o}
        seen |= o
        CLASSES.append((x, len(o)))

# ---------------------------------------------------------------- 2. counting by halves
def grow(states):
    """one more change: states maps (set of rows rung, last row) -> number of ways"""
    out = {}
    for (m, v), w in states.items():
        for t in NB[v]:
            if not m >> t & 1:
                k = (m | 1 << t, t)
                out[k] = out.get(k, 0) + w
    return out


def members(m):
    r = []
    while m:
        low = m & -m
        r.append(low.bit_length() - 1)
        m ^= low
    return r


def disjoint(A, B):
    """sum of wA*wB over all pairs of sets that share no row"""
    if len(A) > len(B):
        A, B = B, A
    n = len(B)
    cols = [bytearray(n // 8 + 1) for _ in range(120)]
    planes = {}
    for j, (m, w) in enumerate(B.items()):
        q, bit, p = j >> 3, 1 << (j & 7), 0
        for v in members(m):
            cols[v][q] |= bit
        while w:
            if w & 1:
                planes.setdefault(p, bytearray(n // 8 + 1))[q] |= bit
            w >>= 1
            p += 1
    cols = [int.from_bytes(c, "little") for c in cols]
    planes = [(p, int.from_bytes(c, "little")) for p, c in planes.items()]
    whole, total = sum(B.values()), 0
    for m, w in A.items():
        hit = 0
        for v in members(m):
            hit |= cols[v]
        total += w * (whole - sum(popcount(c & hit) << p for p, c in planes))
    return total


def supports(states):
    out = {}
    for (m, v), w in states.items():
        out[m & ~1] = out.get(m & ~1, 0) + w
    return out


def arriving(states, x):
    """half touches that step into row x next: the rows strictly between the start and x"""
    out, near, bx = {}, set(NB[x]), 1 << x
    for (m, v), w in states.items():
        if v in near and not m & bx:
            out[m & ~1] = out.get(m & ~1, 0) + w
    return out


STATES = [{(1, 0): 1}]
while len(STATES) < 9:
    STATES.append(grow(STATES[-1]))
BYEND = []   # the same states, sorted by last row, to find arrivals quickly
for S in STATES:
    d = [dict() for _ in range(120)]
    for (m, v), w in S.items():
        d[v][m] = w
    BYEND.append(d)


def arrive(k, x):
    """all k-change walks from rounds to x, as {rows in between: ways}"""
    out, bx = {}, 1 << x
    for v in NB[x]:
        for m, w in BYEND[k - 1][v].items():
            if not m & bx:
                out[m & ~1] = out.get(m & ~1, 0) + w
    return out


SUP = [supports(S) for S in STATES[:8]]
got = [disjoint(SUP[k // 2], SUP[k - k // 2]) for k in range(1, 15)]
check(got == OPEN[1:15] == OEIS_OPEN[1:15], "open counts for 2..15 rows recomputed from nothing: ... %d" % got[-1])

got = []
for n in range(3, 18):
    a = n // 2
    got.append(sum(c * disjoint(arrive(a, x), arrive(n - a, x)) for x, c in CLASSES))
check(got == LOOP[2:17] == OEIS_LOOP[2:17], "closed counts for 3..17 rows recomputed from nothing: ... %d" % got[-1])
check(OPEN[:18] == OEIS_OPEN and LOOP[:18] == OEIS_LOOP, "all 18 + 18 published OEIS terms agree with the table")

# ---------------------------------------------------------------- 3. exact pieces of the first new closed count
part = {int(k): [int(z) for z in v] for k, v in DATA["closed_by_halfway_row"]["table"].items()}
first = DATA["closed_by_halfway_row"]["first_n"]
ok = all(sum(c * part[x][n - first] for x, c in CLASSES) == LOOP[n - 1] for n in range(first, first + len(part[1])))
check(ok, "the half-way tables add up to the closed counts for %d..%d rows" % (first, first + len(part[1]) - 1))
if "--deep" in sys.argv:
    chosen = CLASSES
    STATES.append(grow(STATES[-1]))
    d = [dict() for _ in range(120)]
    for (m, v), w in STATES[9].items():
        d[v][m] = w
    BYEND.append(d)
    got = [disjoint(arrive(9, x), arrive(10, x)) for x, c in chosen]
    check(got == [part[x][19 - first] for x, c in chosen] and sum(g * c for g, (x, c) in zip(got, chosen)) == LOOP[18],
          "NEW closed count for 19 rows recomputed in full: %d" % LOOP[18])
else:
    def arrive_long(x):            # 10 changes from rounds to x, built from the 8-change states
        out, bx = {}, 1 << x
        for u in NB[x]:
            for v in NB[u]:
                if v != x:
                    for m, w in BYEND[8][v].items():
                        if not m & bx and not m >> u & 1 and u:
                            k = (m | 1 << u) & ~1
                            out[k] = out.get(k, 0) + w
        return out
    for x in (119, 65):
        g = disjoint(arrive(9, x), arrive_long(x))
        check(g == part[x][19 - first], "NEW closed count for 19 rows, the part with row %s after 9 changes: %d" % (ROWS[x], g))

# ---------------------------------------------------------------- 4. random sampling
rnd = random.Random(1677)          # the year of Stedman's Campanalogia


def random_walk(k):
    """a uniformly random k-change walk from rounds without repeats (throw away and retry)"""
    while True:
        v, m = 0, 1
        for _ in range(k):
            v = NB[v][int(rnd.random() * 7)]
            if m >> v & 1:
                break
            m |= 1 << v
        else:
            return m & ~1, v


worst, N = 0.0, 24000
for k in range(18, len(OPEN)):     # k changes = k+1 rows; cut into a + b
    a = k // 2
    b = k - a
    hits = sum(1 for _ in range(N) if not random_walk(a)[0] & random_walk(b)[0])
    p = OPEN[k] / (OPEN[a] * OPEN[b])
    worst = max(worst, abs(hits / N - p) / (p * (1 - p) / N) ** 0.5)
check(worst < 4, "NEW open counts for 19..%d rows agree with %d random samples each (worst %.1f sigma)" % (len(OPEN), N, worst))

# ---------------------------------------------------------------- 5. divisibility
ok = all(120 * LOOP[n - 1] % (2 * n) == 0 for n in range(3, len(LOOP) + 1))
check(ok, "closed counts split evenly into loops: 120*a(n)/(2n) is whole for n = 3..%d (19 and 23 really must divide)" % len(LOOP))

# ---------------------------------------------------------------- 6. the touches
NAMES = {c["name"]: tuple(tuple(q) for q in c["swaps"]) for c in DATA["changes"]}
ok, longest = sorted(NAMES.values()) == sorted(CHANGES), 0
for t in DATA["touches"]:
    row, rung = "12345", []
    for c in t["changes"]:
        rung.append(row)
        row = ring(row, NAMES[c])
    ok &= row == "12345" and len(set(rung)) == len(rung) == t["rows"]
    longest = max(longest, len(rung))
check(ok, "%d touches rung through: no row repeats and every one comes back to rounds (longest %d rows)" % (len(DATA["touches"]), longest))
print("all checks passed" if not bad else "%d CHECKS FAILED" % bad)
sys.exit(1 if bad else 0)
