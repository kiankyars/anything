#!/usr/bin/env python3
"""Collects the output of engine.cpp (logs/*.txt) into ../data.json and adds touches the web page can ring.
usage: make_data.py LOGFILE...      (lines "PART j a+b=..." for open paths, "X x size TOTAL ... a+b=..." for closed loops)"""
import collections, json, os, random, re, sys
from itertools import permutations

KNOWN_OPEN = [1, 7, 42, 234, 1264, 6776, 36094, 190560, 997774, 5199588, 27025854, 140092710, 723510594, 3720320512, 19044051770,
              97051434120, 492383872912, 2486705768206]
KNOWN_LOOP = [1, 7, 18, 50, 120, 418, 2114, 10140, 41544, 164022, 730136, 3770982, 20541820, 110476618, 580834748, 3013771544,
              15539996378, 79715421726]
# ---- read the logs
opened, closed, halfway = {}, {}, collections.defaultdict(dict)
parts, loops = collections.defaultdict(dict), collections.defaultdict(dict)
for fn in sys.argv[1:]:
    for line in open(fn):
        m = re.match(r"PART (-?\d+) (.*)", line)
        if m:
            for a, b, v in re.findall(r"(\d+)\+(\d+)=(\d+)", m[2]):
                old = parts[int(a), int(b)].setdefault(int(m[1]), int(v))
                assert old == int(v)
        m = re.match(r"X (\d+) (\d+) TOTAL \S+ \S+ (.*)", line)
        if m:
            for a, b, v in re.findall(r"(\d+)\+(\d+)=(\d+)", m[3]):
                old = loops[int(a), int(b)].setdefault(int(m[1]), (int(m[2]), int(v)))
                assert old == (int(m[2]), int(v))
for (a, b), d in sorted(parts.items()):
    if set(d) == set(range(-1, 63)):                      # all 63 labels plus the leading term: complete
        v = sum(d.values()) % 2**64
        assert opened.setdefault(a + b + 1, v) == v, "two cuts disagree"
        print("open  %2d rows, cut %d+%d: %d" % (a + b + 1, a, b, v))
for (a, b), d in sorted(loops.items()):
    if sum(c for c, _ in d.values()) == 119:              # all 44 classes of half-way rows: complete
        v = sum(c * w for c, w in d.values())
        assert closed.setdefault(a + b, v) == v, "two cuts disagree"
        print("closed %2d rows, cut %d+%d: %d" % (a + b, a, b, v))
        if b - a <= 1:
            for x, (c, w) in d.items():
                halfway[x][a + b] = w
OPEN, LOOP = list(KNOWN_OPEN), list(KNOWN_LOOP)
for n, v in opened.items():
    assert n > 18 or OPEN[n - 1] == v
for n, v in closed.items():
    assert n > 18 or LOOP[n - 1] == v
while len(OPEN) + 1 in opened:
    OPEN.append(opened[len(OPEN) + 1])
while len(LOOP) + 1 in closed:
    LOOP.append(closed[len(LOOP) + 1])
# ---- the five-bell graph and its changes, named in ringers' place notation (the places that stay put)
SW = {"345": [[0, 1]], "145": [[1, 2]], "125": [[2, 3]], "123": [[3, 4]], "5": [[0, 1], [2, 3]], "3": [[0, 1], [3, 4]], "1": [[1, 2], [3, 4]]}
def ring(row, c):
    r = list(row)
    for i, j in SW[c]:
        r[i], r[j] = r[j], r[i]
    return "".join(r)
def rows_of(changes):
    rows = ["12345"]
    for c in changes:
        rows.append(ring(rows[-1], c))
    assert rows[-1] == "12345" and len(set(rows[:-1])) == len(changes), "not a true touch"
    return rows[:-1]
def touch(name, changes, note):
    return {"name": name, "rows": len(changes), "changes": changes, "note": note, "list": " ".join(rows_of(changes))}
five_one = ["5", "1"] * 4 + ["5"]
plain, bob = five_one + ["125"], five_one + ["145"]
grandsire = ["3"] + ["1", "5"] * 4 + ["1"]
gbob = ["3"] + ["1", "5"] * 3 + ["1", "3", "1"]
stedman = "3 1 5 3 1 3 1 3 5 1 3 1".split()
T = [touch("Plain hunt", ["5", "1"] * 5, "every bell walks to the back and home again"),
     touch("Two bobs of Plain Bob Doubles", bob * 2, "two leads, both ending in a bob"),
     touch("Two bobs of Grandsire Doubles", gbob * 2, "two leads, both with a bob"),
     touch("Grandsire Doubles, plain course", grandsire * 3, "a method from the 1600s"),
     touch("Plain Bob Doubles, plain course", plain * 4, "the usual first method for learners"),
     touch("Stedman Doubles, plain course", stedman * 5, "named after Fabian Stedman"),
     touch("Plain Bob Doubles, the full extent", (plain * 3 + bob) * 3, "all 120 rows, each exactly once: three bobs")]
# ---- a few touches picked fairly at random among ALL closed touches of a given length (meet in the middle)
rnd = random.Random(1225)
def walk(k):
    while True:
        rows, ch = ["12345"], []
        for _ in range(k):
            c = rnd.choice(list(SW)); r = ring(rows[-1], c)
            if r in rows: break
            rows.append(r); ch.append(c)
        else:
            return rows, ch
for n in list(range(3, len(LOOP) + 1)):
    a, b = n // 2, n - n // 2
    pool = collections.defaultdict(list)
    found = None
    while not found:
        r1, c1 = walk(a); r2, c2 = walk(b)
        pool[r1[-1]].append((r1, c1))
        for r3, c3 in pool[r2[-1]]:
            if not set(r3[1:-1]) & set(r2[1:-1]) and (a > 1 or b > 1) and not (n == 3 and c2 == c3):
                found = c3 + c2[::-1]; break
    T.append(touch("Random touch of %d" % n, found, "picked blindly from the %s possible" % format(LOOP[n - 1], ",")))
first = 19
out = {"title": "Five gold rings: ringing five bells",
       "counts": {"note": "index 0 is n=1; n = number of different rows rung; big numbers are strings; the first 18 were known, the rest are new",
                  "known_terms": 18, "open": [str(v) for v in OPEN], "closed": [str(v) for v in LOOP],
                  "different_loops": [None, None] + [str(120 * LOOP[n - 1] // (2 * n)) for n in range(3, len(LOOP) + 1)]},
       "changes": [{"name": c, "swaps": SW[c], "stays": [int(z) for z in c]} for c in ["5", "1", "3", "345", "145", "125", "123"]],
       "touches": T,
       "closed_by_halfway_row": {"note": "for each kind of row x (x, its inverse and their mirror images count the same): how many closed touches of n rows are in row x after floor(n/2) changes",
                                 "first_n": first, "row": {str(x): "".join(p) for x, p in enumerate(permutations("12345")) if x in halfway},
                                 "table": {str(x): [str(halfway[x][n]) for n in range(first, len(LOOP) + 1)] for x in sorted(halfway)}}}
json.dump(out, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data.json"), "w"), indent=0)
print("open up to", len(OPEN), "closed up to", len(LOOP), "touches", len(T))
