#!/usr/bin/env python3
"""verify.py -- independent check of "Eight maids a-milking" (Python standard library only, about 40 s of computing).

1. every puzzle in data.json: the listed pours are legal, reach the goal, and no shorter way exists;
2. eight pints with 2 to 6 jugs: every choice of jug sizes, one plain search each;
3. eight pints with ANY number of jugs of ANY sizes: one search over all jug collections at once -> 17, and 8 jugs are needed;
   the same for 1 to 7 pints, and for "measure out exactly t pints";
4. the table by number of jugs: each listed champion really needs the listed number of pours;
5. the lower bound (n-b)(b-1)/2 - 1 from the README, compared with exact values.
Exit code 0 only if everything passes."""
import json, os, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
DATA = json.load(open(os.path.join(HERE, "data.json")))
failures = 0

def check(ok, text):
    global failures
    failures += not ok
    print(("PASS " if ok else "FAIL ") + text, flush=True)

# ---------------------------------------------------------------- one fixed set of jugs
def tidy(state, caps):
    """jug 0 is the start jug; other jugs of equal size are interchangeable, so sort their contents"""
    groups = {}
    for c, x in zip(caps[1:], state[1:]): groups.setdefault(c, []).append(x)
    for g in groups.values(): g.sort()
    return (state[0],) + tuple(groups[c].pop() for c in caps[1:])

def distances(caps, plain=False):
    """fewest pours from "jug 0 is full, the rest are empty" to every arrangement that can be reached.
    plain=True: every jug has its own place. Otherwise equal jugs (listed side by side) are treated as interchangeable."""
    K = range(len(caps)); block = [None] * len(caps)
    if not plain:
        assert list(caps[1:]) == sorted(caps[1:], reverse=True)
        for i in K[1:]:
            same = [j for j in K[1:] if caps[j] == caps[i]]; block[i] = (same[0], same[-1] + 1) if len(same) > 1 else None
    start = (caps[0],) + (0,) * (len(caps) - 1); dist = {start: 0}; layer = [start]
    while layer:
        nxt = []
        for s in layer:
            for i in K:
                if not s[i] or (block[i] and i > block[i][0] and s[i] == s[i-1]): continue               # empty, or same as jug i-1
                for j in K:
                    m = min(s[i], caps[j] - s[j])
                    if i == j or not m or (block[j] and j > block[j][0] and s[j] == s[j-1] and j - 1 != i): continue
                    t = list(s); t[i] -= m; t[j] += m
                    for z in (block[i], block[j]):
                        if z: t[z[0]:z[1]] = sorted(t[z[0]:z[1]], reverse=True)
                    t = tuple(t)
                    if t not in dist: dist[t] = dist[s] + 1; nxt.append(t)
        layer = nxt
    return dist

# ---------------------------------------------------------------- all collections of jugs at once
def all_collections(n):
    """Search over pairs (arrangement, jugs used so far) for n pints; see README, "How it was found".
    An arrangement is the sorted list of (capacity, content) of the non-empty jugs; the start jug holds the rest.
    "Jugs used" u: for each capacity 1..n the peak number of such jugs that held milk at the same time (5 bits each).
    A pair is kept only if no pair with the same arrangement and fewer-or-equal jugs came earlier.
    Returns (hardest arrangement, {number of jugs: hardest}, [hardest per amount], [puzzles per number of pours in which every jug helps])."""
    G = sum(16 << (5 * i) for i in range(n))                       # guard bits: w <= v in every field  <=>  ((v|G)-w)&G == G
    index = {(): 0}; states = [()]; kept = [[0]]; seen = [{0}]; moves = [None]
    amount = [[] for _ in range(n + 1)]; tested = [set() for _ in range(n + 1)]; hardest_amount = [0] * (n + 1)
    def number(jugs):
        t = tuple(sorted(jugs)); j = index.get(t)
        if j is None:
            j = index[t] = len(states); states.append(t); kept.append([]); seen.append(set()); moves.append(None)
        return j
    def pours(s):
        S = n - sum(x for c, x in s); s = list(s); same = set(); fresh = {}
        if S:
            for c in range(1, n + 1): fresh.setdefault(c, set()).add(number(s + [(c, min(S, c))]))      # start jug -> empty jug
        for i, (c, x) in enumerate(s):
            r = s[:i] + s[i+1:]
            same.add(number(r))                                                                          # jug -> start jug
            if S and x < c: same.add(number(r + [(c, x + min(S, c - x))]))                               # start jug -> jug
            for e in range(1, n + 1):
                if e != c:                                                                               # jug -> empty jug
                    m = min(x, e); fresh.setdefault(e, set()).add(number(r + ([(c, x - m)] if x > m else []) + [(e, m)]))
            for k, (e, y) in enumerate(r):
                m = min(x, e - y)                                                                        # jug -> jug
                if m: same.add(number(r[:k] + r[k+1:] + ([(c, x - m)] if x > m else []) + [(e, y + m)]))
        groups = [(0, 0, list(same))]
        for c, js in fresh.items():
            groups.append((31 << 5 * (c - 1), (1 + sum(q == c for q, x in s)) << 5 * (c - 1), list(js)))
        return groups
    layer = {0: {0}}; d = 0; by_jugs = {}; puzzles = []
    while layer:
        puzzles.append(sum(not any(w != u and ((u | G) - w) & G == G for w in us) for us in layer.values() for u in us))
        for u in set().union(*layer.values()):
            k = 1
            while u: k += u & 15; u >>= 5
            by_jugs[k] = d                                                                               # d only grows
        for s, us in layer.items():
            for t in {x for c, x in states[s]} | {n - sum(x for c, x in states[s])}:                     # amounts now in some jug
                for u in us - tested[t]:
                    tested[t].add(u)
                    if not any(((u | G) - w) & G == G for w in amount[t]): amount[t].append(u); hardest_amount[t] = d
        d += 1; nxt = {}
        for s, us in layer.items():
            if moves[s] is None: moves[s] = pours(states[s])
            for mask, need, targets in moves[s]:
                vs = {u if u & mask >= need else u & ~mask | need for u in us} if mask else us
                for j in targets:
                    new = vs - seen[j]
                    if new:
                        seen[j] |= new; kj = kept[j]
                        for v in new:
                            vg = v | G
                            for w in kj:
                                if (vg - w) & G == G: break
                            else:
                                kj.append(v); nxt.setdefault(j, set()).add(v)
        layer = nxt
    return d - 1, by_jugs, hardest_amount[1:], puzzles[1:]

def main():
    t0 = time.process_time()
    # 1. puzzles with their solutions
    cache = {}
    def dist(caps):
        caps = tuple(caps)
        if caps not in cache: cache[caps] = distances(caps)
        return cache[caps]
    for p in DATA["ladder"] + DATA["any_number_of_jugs"] + DATA["eight_maids_all_goals"] + DATA["more_milk_lower_bounds"]:
        caps, s, ok = p["capacities"], list(p["start"]), True
        for i, j in p["solution"]:
            m = min(s[i], caps[j] - s[j]); ok &= i != j and m > 0; s[i] -= m; s[j] += m
        ok &= s == p["goal"] and len(p["solution"]) == p["best"] == dist(caps)[tidy(p["goal"], caps)]
        check(ok, "%s: jugs %s, goal %s: %d pours, none shorter" % (p.get("name", "%d pints" % p["pints"]), caps, p["goal"], p["best"]))
    easy = [min(d for s, d in dist(a["capacities"]).items() if a["amount"] in s) == a["pours"] for a in DATA["hardest_single_amount"]]
    check(all(easy), "hardest single amount for 1..10 pints: each listed example needs the listed pours")
    forced = []
    for n in range(4, 31):
        caps, t = ((n,) + (2,) * ((n + 1) // 2), n - 1) if n % 2 else ((n, n, 1), n // 2)
        forced.append(min(d for s, d in distances(caps).items() if t in s) == n - 1 + n % 2)
    check(all(forced), "4..30 pints: one amount that needs n pours (n odd, 2-pint jugs) or n-1 pours (n even, a big jug and a 1-pint jug)")
    big = [max(distances((8,) + (8,) * j + (3, 2)).values()) for j in range(5, 9)]
    check(big == [17] * 4, "jugs 8 + (five to eight 8s) + 3 + 2: hardest arrangement 17 each time (more than eight 8s can never all hold milk)")

    # 2. eight pints, every choice of 2 to 6 jugs, no symmetry tricks
    row = {r["jugs"]: r["hardest"] for r in DATA["eight_pints_by_number_of_jugs"]}
    def choices(k, top=8): return [()] if k == 0 else [(c,) + r for c in range(1, top + 1) for r in choices(k - 1, c)]
    for k in (2, 3, 4, 5, 6):
        sets = choices(k - 1); hard = [max(distances((8,) + c, plain=True).values()) for c in sets]; best = max(hard)
        ok = best == row[k] and [hard.count(d) for d in range(18)] == DATA["eight_pints_histogram"][str(k)]
        check(ok, "8 pints, %d jugs: all %d choices of sizes tried, hardest puzzle %d pours (and the histogram agrees)" % (k, len(sets), best))

    # 3. any number of jugs
    want = {p["n"]: p for p in DATA["any_number_of_jugs"]}; wanta = {a["n"]: a["pours"] for a in DATA["hardest_single_amount"]}
    for n in range(1, 9):
        M, by, amounts, puzzles = all_collections(n); needed = min(k for k in by if by[k] == M)
        check(M == want[n]["best"] and needed == want[n]["jugs_needed"], "%d pint%s, ANY jugs: hardest puzzle %d pour%s, needs %d jugs" % (n, "s" * (n > 1), M, "s" * (M > 1), needed))
        check(max(amounts) == wanta[n], "%d pint%s, ANY jugs: every single amount that can be measured takes at most %d pours" % (n, "s" * (n > 1), max(amounts)))
        if n == 8:
            best = 0; table = {}
            for k in sorted(by): best = max(best, by[k]); table[k] = best
            check(all(table[k] == row[k] for k in row), "8 pints: hardest puzzle with 2..8 jugs is %s" % [table[k] for k in range(2, 9)])
            check(puzzles == DATA["eight_pints_puzzles"]["by_pours_1_to_17"], "8 pints: %d puzzles in which every jug helps; for 1 to 17 pours: %s" % (sum(puzzles), puzzles))

    # 4. champions of the table by number of jugs (this confirms "at least"; "at most" is every_set.cpp)
    for k, champs in DATA["table_champions"].items():
        T = DATA["table_by_number_of_jugs"][k]; todo = [i for i in range(len(champs)) if int(k) < 5 or i < 16]
        ok = all(dist(champs[i][0])[tidy(champs[i][1], champs[i][0])] == T[i] for i in todo)
        check(ok, "table, %s jugs: champions for 1..%d pints need the listed pours" % (k, len(todo)))

    # 5. the growth bound: n pints, jugs b (odd), 2 and enough big ones, goal: n-b+1 single pints in big jugs, b-1 left over
    rows = []
    for n, b in ((6, 3), (7, 3), (8, 5), (9, 5), (10, 5), (11, 5), (12, 7)):
        caps = (n,) + (n,) * (n - b + 1) + (b, 2); goal = (b - 1,) + (1,) * (n - b + 1) + (0, 0)
        rows.append((dist(caps)[tidy(goal, caps)], (n - b) * (b - 1) // 2 - 1))
    check(all(e >= l for e, l in rows), "growth bound (n-b)(b-1)/2-1 holds for %d test cases (exact, bound): %s" % (len(rows), rows))
    print("%s  (%.0f s of CPU time)" % ("ALL PASSED" if not failures else "%d FAILED" % failures, time.process_time() - t0))
    sys.exit(1 if failures else 0)

if __name__ == "__main__": main()
