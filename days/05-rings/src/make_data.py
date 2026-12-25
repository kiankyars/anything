#!/usr/bin/env python3
"""Collects the output of the C++ programs into ../data.json and adds a few touches the web page can ring.
usage: make_data.py DIR      DIR holds fp0..fp3.json (fiveparts 0 1 .. 3 4), s4all/s5all/s6all.json (strict p), six.txt (parts A for the ten
groups of order 6), named.json (named.py) and any number of *.log, *.txt files with lines "PART j a+b=..." (engine path) or "X x size TOTAL ... a+b=..." (engine loops)"""
import collections, glob, json, os, random, re, sys
from itertools import permutations

DIR = sys.argv[1]
KNOWN_OPEN = [1, 7, 42, 234, 1264, 6776, 36094, 190560, 997774, 5199588, 27025854, 140092710, 723510594, 3720320512, 19044051770,
              97051434120, 492383872912, 2486705768206]
KNOWN_LOOP = [1, 7, 18, 50, 120, 418, 2114, 10140, 41544, 164022, 730136, 3770982, 20541820, 110476618, 580834748, 3013771544,
              15539996378, 79715421726]
NAME = ["5", "1", "3", "345", "145", "125", "123"]
SWAPS = [(0, 2), (1, 3), (0, 3), (0,), (1,), (2,), (3,)]
MIRROR = str.maketrans("0123456", "1026543")            # the same ringing seen from the other end of the row

# ---------------------------------------------------------------- five equal parts
fp = [json.load(open(f"{DIR}/fp{i}.json")) for i in range(4)]
groups = [d["groups"][0]["g"] for d in fp]
assert len({d["total"] for d in fp}) == 1
def ren(g, r): return "".join(g[int(c) - 1] for c in r)
def mirror_group(g):                                     # conjugate by 54321, then the smallest generator of the same group
    h = q = ren("54321", ren(g, "54321")); out = []
    while q != "12345": out.append(q); q = ren(h, q)
    return min(out)
begin, examples, byg = collections.Counter(), [], {}
for g, d in zip(groups, fp):
    for flip in (False, True):
        gg = mirror_group(g) if flip else g
        if gg in byg: continue                           # two of the six groups are their own mirror image
        t = {(k.translate(MIRROR) if flip else k): v for k, v in d["begin4"].items()}
        byg[gg] = t; begin.update(t)
        examples += [w.translate(MIRROR) if flip else w for w in d["examples"]]
assert len(byg) == 6
total = sum(begin.values()); assert total == 6 * fp[0]["total"]
def smallest(w): return min(x[i:] + x[:i] for x in (w, w[::-1]) for i in range(len(w)))
rule = {p: json.load(open(f"{DIR}/s{p}all.json")) for p in (4, 5, 6)}
pats = {p: sorted({smallest(w) for w in rule[p]["examples"]}) for p in rule}
six = [int(m) for m in re.findall(r"good (\d+)", open(f"{DIR}/six.txt").read())]; assert len(six) == 10 and len(set(six)) == 1
random.Random(5).shuffle(examples)
named = json.load(open(f"{DIR}/named.json"))
names = collections.defaultdict(list)
for r in named["rings"]:
    if smallest(r["block"]) in pats[5]: names[smallest(r["block"])].append(r["name"])

# ---------------------------------------------------------------- the two OEIS tables
opened, closed, halfway = {}, {}, collections.defaultdict(dict)
parts, loops = collections.defaultdict(dict), collections.defaultdict(dict)
for fn in sorted(glob.glob(f"{DIR}/*.log") + glob.glob(f"{DIR}/*.txt")):
    for line in open(fn):
        m = re.match(r"PART (-?\d+) (.*)", line)
        if m:
            for a, b, v in re.findall(r"(\d+)\+(\d+)=(\d+)", m[2]):
                assert parts[int(a), int(b)].setdefault(int(m[1]), int(v)) == int(v), fn
        m = re.match(r"X (\d+) (\d+) TOTAL \S+ \S+ (.*)", line)
        if m:
            for a, b, v in re.findall(r"(\d+)\+(\d+)=(\d+)", m[3]):
                assert loops[int(a), int(b)].setdefault(int(m[1]), (int(m[2]), int(v))) == (int(m[2]), int(v)), fn
for (a, b), d in sorted(parts.items()):
    if set(d) == set(range(-1, 63)):                      # leading term and all 63 peeling steps: complete
        v = sum(d.values()) % 2**64
        assert opened.setdefault(a + b + 1, v) == v, "two cuts disagree"
        print("open   %2d rows, cut %d+%d: %d" % (a + b + 1, a, b, v))
for (a, b), d in sorted(loops.items()):
    if sum(c for c, _ in d.values()) == 119:              # all 44 classes of half-way rows: complete
        v = sum(c * w for c, w in d.values())
        assert closed.setdefault(a + b, v) == v, "two cuts disagree"
        print("closed %2d rows, cut %d+%d: %d" % (a + b, a, b, v))
        if b - a <= 1:
            for x, (c, w) in d.items(): halfway[x][a + b] = w
OPEN, LOOP = list(KNOWN_OPEN), list(KNOWN_LOOP)
for n, v in opened.items(): assert n > 18 or OPEN[n - 1] == v
for n, v in closed.items(): assert n > 18 or LOOP[n - 1] == v
while len(OPEN) + 1 in opened: OPEN.append(opened[len(OPEN) + 1])
while len(LOOP) + 1 in closed: LOOP.append(closed[len(LOOP) + 1])

# ---------------------------------------------------------------- things to ring
def ring(row, c):
    r = list(row)
    for i in SWAPS[NAME.index(c)]: r[i], r[i + 1] = r[i + 1], r[i]
    return "".join(r)
def rows_of(changes):
    rows = ["12345"]
    for c in changes: rows.append(ring(rows[-1], c))
    assert rows[-1] == "12345" and len(set(rows[:-1])) == len(changes), "not a true touch"
    return rows[:-1]
def touch(name, changes, note):
    return {"name": name, "rows": len(changes), "changes": changes, "note": note, "list": " ".join(rows_of(changes))}
lead = ["5", "1"] * 4 + ["5"]
plain, bob = lead + ["125"], lead + ["145"]
grandsire, gbob = ["3"] + ["1", "5"] * 4 + ["1"], ["3"] + ["1", "5"] * 3 + ["1", "3", "1"]
stedman = "3 1 5 3 1 3 1 3 5 1 3 1".split()
T = [touch("Plain hunt", ["5", "1"] * 5, "every bell walks to the back and home again"),
     touch("Two bobs of Plain Bob Doubles", bob * 2, "two leads, both ending in a bob"),
     touch("Two bobs of Grandsire Doubles", gbob * 2, "two leads, both with a bob"),
     touch("Grandsire Doubles, plain course", grandsire * 3, "three equal parts of 10"),
     touch("Plain Bob Doubles, plain course", plain * 4, "four equal parts of 10"),
     touch("Stedman Doubles, plain course", stedman * 5, "five equal parts of 12: half of the rows"),
     touch("Plain Bob Doubles, a full extent", (plain * 3 + bob) * 3, "all 120 rows in three equal parts of 40"),
     touch("A full extent in five equal parts", [NAME[int(c)] for c in pats[5][0]] * 5, "all 120 rows: one ring of 24, five times")]
rnd = random.Random(1225)
def walk(k):
    while True:
        rows, ch = ["12345"], []
        for _ in range(k):
            c = rnd.choice(NAME); r = ring(rows[-1], c)
            if r in rows: break
            rows.append(r); ch.append(c)
        else: return rows, ch
for n in range(3, len(LOOP) + 1):                         # one touch picked fairly among ALL touches of n rows (two halves that fit)
    a, b, pool, found = n // 2, n - n // 2, collections.defaultdict(list), None
    while not found:
        r1, c1 = walk(a); r2, c2 = walk(b); pool[r1[-1]].append((r1, c1))
        for r3, c3 in pool[r2[-1]]:
            if not set(r3[1:-1]) & set(r2[1:-1]): found = c3 + c2[::-1]; break
    T.append(touch("Random touch of %d" % n, found, "picked blindly from the %s possible" % format(LOOP[n - 1], ",")))

probe = "0101"
out = {"title": "Five gold rings: ringing five bells",
       "changes": [{"digit": str(i), "name": NAME[i], "swaps": [[j, j + 1] for j in SWAPS[i]], "stays": [int(z) for z in NAME[i]]} for i in range(7)],
       "five_parts": {"note": "a block is 24 digits (see changes); ring it five times and all 120 rows appear once",
                      "total": str(total), "per_group": str(total // 6), "groups": sorted(byg),
                      "rings_ignoring_start": str(total // 24),
                      "rule": "no bell in the same place for more than two rows running", "rule_abiding": rule[5]["total"], "rule_abiding_patterns": pats[5],
                      "rule_note": "patterns = starting point and direction ignored; up to mirror images they are the 101 rings Richard Smith found in 2006",
                      "rule_abiding_names": names, "named_rings": named,
                      "begin4": {k: str(v) for k, v in sorted(begin.items())}, "probe": {"begin": probe, "by_group": {g: str(t.get(probe, 0)) for g, t in sorted(byg.items())}},
                      "random_examples": examples},
       "six_parts": {"total": str(sum(six)), "per_group": str(six[0]), "rule_abiding": rule[6]["total"], "rule_abiding_patterns": pats[6]},
       "four_parts": {"rule_abiding": rule[4]["total"], "rule_abiding_patterns": pats[4]},
       "counts": {"note": "index 0 is n=1; n = number of different rows rung; the first 18 terms are in the OEIS, terms 19 to 21 were published by the Artificial Wasteland in August 2026, the later ones are new",
                  "known_terms": 18, "open": [str(v) for v in OPEN], "closed": [str(v) for v in LOOP]},
       "touches": T,
       "closed_by_halfway_row": {"note": "how many touches of n rows are in row x after floor(n/2) changes; x, its inverse and their mirror images count the same",
                                 "first_n": 19, "row": {str(x): "".join(p) for x, p in enumerate(permutations("12345")) if x in halfway},
                                 "table": {str(x): [str(halfway[x][n]) for n in range(19, len(LOOP) + 1)] for x in sorted(halfway)}}}
json.dump(out, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data.json"), "w"), indent=0)
print("five parts", total, "rule-abiding", rule[5]["total"], "patterns", len(pats[5]), "| six parts", sum(six), "| open up to", len(OPEN), "closed up to", len(LOOP), "touches", len(T))
