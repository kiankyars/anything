#!/usr/bin/env python3
"""build_data.py -- turns the search results (src/tables.txt and the champions below) into data.json.

Every puzzle gets its optimal number of pours and one shortest solution from the small breadth-first search here,
and the build stops if that disagrees with the number found by the C++ searches."""
import json, os
HERE = os.path.dirname(os.path.abspath(__file__))

def canon(state, caps):
    """jug 0 is the start jug; the other jugs of equal capacity are interchangeable"""
    d = {}
    for c, x in zip(caps[1:], state[1:]): d.setdefault(c, []).append(x)
    for c in d: d[c].sort()
    return (state[0],) + tuple(d[c].pop() for c in caps[1:])

def bfs(caps):
    s0 = (caps[0],) + (0,) * (len(caps) - 1)
    dist, par, layer = {s0: 0}, {s0: None}, [s0]
    while layer:
        nxt = []
        for s in layer:
            for i in range(len(caps)):
                for j in range(len(caps)):
                    m = min(s[i], caps[j] - s[j])
                    if i == j or m == 0: continue
                    t = list(s); t[i] -= m; t[j] += m; t = canon(t, caps)
                    if t not in dist: dist[t] = dist[s] + 1; par[t] = (s, i, j); nxt.append(t)
        layer = nxt
    return dist, par

def solve(caps, goal):
    """-> (pours as [from,to] pairs of real jugs, hardest arrangement for these jugs, number of arrangements)"""
    dist, par = bfs(caps); g = canon(goal, caps); path = []; s = g; k = len(caps)
    while par[s]: path.append(par[s]); s = par[s][0]
    real = [caps[0]] + [0] * (k - 1); moves = []
    for s, i, j in reversed(path):               # replay with real jugs instead of "the fullest jug of size c"
        slot = [0] * k
        for c in set(caps[1:]):
            idx = [t for t in range(1, k) if caps[t] == c]
            for place, jug in zip(idx, sorted(idx, key=lambda t: -real[t])): slot[place] = jug
        a, b = slot[i], slot[j]; q = min(real[a], caps[b] - real[b]); real[a] -= q; real[b] += q; moves.append([a, b])
    perm = {0: 0}                                 # equal jugs all start empty, so rename them to hit the wanted goal
    for jug in range(1, k):
        perm[jug] = next(t for t in range(1, k) if t not in perm.values() and caps[t] == caps[jug] and goal[t] == real[jug])
    moves = [[perm[a], perm[b]] for a, b in moves]
    st = [caps[0]] + [0] * (k - 1)
    for a, b in moves: q = min(st[a], caps[b] - st[b]); assert q > 0; st[a] -= q; st[b] += q
    assert st == list(goal) and len(moves) == dist[g]
    return moves, max(dist.values()), len(dist)

def puzzle(caps, goal, expect, **extra):
    moves, hardest, arrangements = solve(caps, goal)
    assert len(moves) == expect, (caps, goal, len(moves), expect)
    p = dict(extra); p.update(pints=caps[0], capacities=list(caps), start=[caps[0]] + [0] * (len(caps) - 1), goal=list(goal),
        best=expect, solution=moves, arrangements=arrangements, hardest_for_these_jugs=hardest)
    return p

# hardest puzzle with n pints and any number of jugs (all_jugs.cpp, needed_jugs.cpp), smallest number of jugs that reaches it
ANY = {1: (1, [1, 1], [0, 1]), 2: (3, [2, 2, 2, 1], [0, 1, 1, 0]), 3: (5, [3, 3, 3, 3, 1], [0, 1, 1, 1, 0]),
       4: (7, [4, 4, 4, 4, 4, 1], [0, 1, 1, 1, 1, 0]), 5: (9, [5, 5, 5, 3, 2], [0, 1, 1, 2, 1]), 6: (11, [6, 6, 6, 6, 3, 2], [0, 1, 1, 1, 2, 1]),
       7: (14, [7, 7, 7, 7, 5, 2], [2, 1, 1, 0, 2, 1]), 8: (17, [8] * 6 + [3, 2], [0, 1, 1, 1, 1, 1, 2, 1]),
       9: (20, [9] * 6 + [5, 2], [2, 1, 1, 1, 1, 0, 2, 1]), 10: (24, [10] * 7 + [5, 2], [2, 1, 1, 1, 1, 1, 0, 2, 1])}
# hardest single amount with any number of jugs (all_jugs.cpp): pours, amount, jugs
AMOUNT = {1: (0, 1, [1]), 2: (1, 1, [2, 1]), 3: (1, 1, [3, 1]), 4: (3, 2, [4, 4, 1]), 5: (5, 4, [5, 2, 2, 2]), 6: (5, 3, [6, 6, 1]),
          7: (7, 6, [7, 2, 2, 2, 2]), 8: (7, 6, [8, 5, 4]), 9: (9, 8, [9, 2, 2, 2, 2, 2]), 10: (9, 5, [10, 10, 1])}

LADDER = [
 ("Warm-up", [8, 5, 3], [6, 2, 0], 3, "Leave 6 pints in the big jug and 2 in the middle one."),
 ("Tartaglia's thirds, 1556", [24, 13, 11, 5], [8, 8, 8, 0], 6, "Share 24 pints equally between three people. Printed by Tartaglia in 1556 (jugs of 5, 11 and 13)."),
 ("The milkmaid's eight, about 1240", [8, 5, 3], [4, 4, 0], 7, "The classic: split 8 into 4 and 4. Known since Abbot Albert, about 1240; an 1857 parlour book tells it about a milkmaid with eight quarts."),
 ("Pint by pint", [8, 8, 1], [4, 4, 0], 8, "The hardest 8-pint puzzle with three jugs."),
 ("Pacioli's dozen, about 1500", [12, 7, 5], [6, 6, 0], 11, "Split 12 into 6 and 6. Luca Pacioli's own solution wandered through 18 pours; 11 are enough."),
 ("Four jugs", [8, 8, 5, 3], [6, 1, 0, 1], 11, "The hardest 8-pint puzzle with four jugs."),
 ("Five jugs", [8, 8, 8, 5, 3], [2, 1, 0, 4, 1], 16, "The hardest 8-pint puzzle with five jugs (and no puzzle with six or seven jugs is harder)."),
 ("Eight maids a-milking", [8] * 6 + [3, 2], [0, 1, 1, 1, 1, 1, 2, 1], 17, "The hardest 8-pint puzzle there is, with any number of jugs of any sizes. It needs eight jugs."),
 ("Twelve pints, four jugs", [12, 12, 7, 5], [3, 0, 6, 3], 20, "The hardest 12-pint puzzle with four jugs."),
 ("Ten pints, nine jugs", [10] * 7 + [5, 2], [2, 1, 1, 1, 1, 1, 0, 2, 1], 24, "The hardest 10-pint puzzle there is, with any number of jugs. Apart from adding spare jugs that do not help, it is the only one that needs 24 pours."),
 ("Two dozen pints, four jugs", [24, 13, 13, 11], [3, 5, 5, 11], 40, "Same milk as Tartaglia's 6-pour puzzle, also four jugs: the hardest one takes 40."),
 ("Eight gallons, four jugs", [64, 59, 2, 2], [62, 0, 1, 1], 119, "64 pints. One pint in each of the two small jugs, the rest in the big one. The hardest 64-pint puzzle with four jugs."),
]

# more milk: hard puzzles found with only two small jug sizes plus big jugs. The number of pours is exact for these jugs,
# but other jugs might need even more, so for n pints these are lower bounds.
MORE = {11: (26, [11] * 8 + [5, 2], [2, 1, 1, 1, 1, 1, 1, 0, 2, 1]), 12: (32, [12] * 9 + [5, 2], [2, 1, 1, 1, 1, 1, 1, 1, 0, 2, 1]),
        13: (34, [13] * 8 + [7, 2], [4, 1, 1, 1, 1, 1, 1, 0, 2, 1]), 14: (40, [14] * 9 + [7, 2], [4, 1, 1, 1, 1, 1, 1, 1, 0, 2, 1]),
        15: (42, [15] * 10 + [7, 2], [4, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 1]), 16: (50, [16] * 11 + [7, 2], [4] + [1] * 9 + [0, 2, 1])}
# with the eight jugs 8,8,8,8,8,8,3,2 there are four different goals that take 17 pours (first jug first)
GOALS17 = [[0, 1, 1, 1, 1, 1, 2, 1], [1, 1, 1, 1, 1, 0, 2, 1], [2, 1, 1, 1, 1, 1, 0, 1], [2, 1, 1, 1, 1, 0, 1, 1]]

def main():
    table, champions = {}, {}
    for line in open(os.path.join(HERE, "tables.txt")):
        a = [p.strip() for p in line.split("|")]; k, n, T = map(int, a[0].split())
        table.setdefault(k, []).append(T); assert len(table[k]) == n
        champions.setdefault(k, []).append({"n": n, "hardest": T, "capacities": list(map(int, a[1].split())), "goal": list(map(int, a[2].split())), "ties": int(a[3].split()[0])})
    row8 = [{"jugs": k, "hardest": table[k][7], "capacities": champions[k][7]["capacities"], "goal": champions[k][7]["goal"]} for k in range(2, 9)]
    data = {
        "slug": "08-maids", "title": "Eight maids a-milking: how hard can a milk puzzle get?",
        "rules": ["One jug starts with all the milk (n pints). Every other jug starts empty.", "Jugs have no marks. The only move is to pour from one jug into another until the first is empty or the second is full.",
                  "A puzzle names the jugs and a final arrangement that can be reached. Its difficulty is the smallest number of pours."],
        "headline": {"pints": 8, "hardest": 17, "jugs_needed": 8, "hardest_single_amount": 7},
        "eight_pints_by_number_of_jugs": row8, "eight_pints_any_more_jugs": 17,
        "any_number_of_jugs": [puzzle(c, g, M, n=n, jugs_needed=len(c)) for n, (M, c, g) in sorted(ANY.items())],
        "hardest_single_amount": [{"n": n, "pours": p, "amount": t, "capacities": c} for n, (p, t, c) in sorted(AMOUNT.items())],
        "more_milk_lower_bounds": [puzzle(c, g, m, n=n) for n, (m, c, g) in sorted(MORE.items())],
        "eight_maids_all_goals": [puzzle([8] * 6 + [3, 2], g, 17) for g in GOALS17],
        "table_by_number_of_jugs": {str(k): v for k, v in sorted(table.items())},
        "table_note": "entry i (counting from 1) of row k: hardest puzzle with k jugs and i pints; all capacities 1..i tried ('i' means 'i or more')",
        "table_champions": {str(k): [[c["capacities"], c["goal"]] for c in v[:40]] for k, v in sorted(champions.items()) if k > 2},
        "ladder": [puzzle(c, g, b, id=i + 1, name=name, note=note) for i, (name, c, g, b, note) in enumerate(LADDER)],
    }
    out = os.path.join(HERE, "..", "data.json")
    with open(out, "w") as f: json.dump(data, f, separators=(",", ":"))
    print("data.json:", os.path.getsize(out), "bytes")

if __name__ == "__main__": main()
