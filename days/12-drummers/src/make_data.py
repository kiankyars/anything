#!/usr/bin/env python3
"""make_data.py -- writes ../data.json from the search logs summarised below (numbers copied from the runs of xc.cpp and lr.cpp).
Also computes the counting estimates: 'crude' is the heuristic of Grochowski-Grytczuk-Przybylo (arXiv 2612.27446, Sec. 8);
'refined' treats the five residue classes mod 5 separately (a tile with 5 not dividing d has one beat in every class, a tile
with 5 | d has all five beats in one class), summed over u = number of 5|d tiles per class."""
import json, os
from math import lgamma, log, exp
LN10 = log(10)
def lC(a, b): return lgamma(a + 1) - lgamma(b + 1) - lgamma(a - b + 1)
def esym(s, m):
    E = [1] + [0] * m
    for x in s:
        for i in range(m, 0, -1): E[i] += E[i - 1] * x
    return E
def crude(k, n):
    N = k * n; L = (N - 1) // (k - 1)
    e = esym([N - (k - 1) * d for d in range(1, L + 1)], n)[n]
    return (log(e) + lgamma(N + 1) - n * lgamma(k + 1) - n * lC(N, k)) / LN10 if e else None
def refined(k, n):
    N = k * n; L = (N - 1) // (k - 1)
    a = [N - (k - 1) * d for d in range(1, L + 1) if d % k]
    b = [n - (k - 1) * d for d in range(1, (n - 1) // (k - 1) + 1)]
    EA = esym(a, n); EB = esym(b, len(b)); tot = 0.0
    for u in range(0, len(b) // k + 1):
        m = n - k * u
        if m < 0 or EA[m] == 0 or EB[k * u] == 0: continue
        lp = k * (lgamma(n + 1) - u * lgamma(k + 1) - m * log(n) - u * lC(n, k))
        tot += exp(log(EA[m]) + log(EB[k * u]) + lgamma(k * u + 1) - k * lgamma(u + 1) + lp)
    return log(tot) / LN10 if tot > 0 else None

# exhaustive results (tilings found = 0 in every run).  nodes = search-tree nodes, mirror symmetry broken at the root.
xc_u0 = {2: 4, 3: 7, 4: 10, 5: 15, 6: 18, 7: 20, 8: 34, 9: 42, 10: 35, 11: 68, 12: 163, 13: 164, 14: 76, 15: 339, 16: 1342,
         17: 1915, 18: 1690, 19: 4068, 20: 20759, 21: 29853, 22: 32388, 23: 148892, 24: 710145, 25: 1058792, 26: 1086185}
lr_u0 = {2: 0, 3: 1, 4: 4, 5: 12, 6: 12, 7: 23, 8: 51, 9: 59, 10: 56, 11: 185, 12: 836, 13: 684, 14: 304, 15: 1882,
         16: 9461, 17: 15239, 18: 5944, 19: 26205, 20: 199215, 21: 334313, 22: 371862, 23: 1125866}
xc_u1 = {21: 5789456}
b_u1 = {21: 21707361}   # second researcher's lcount3c (leftmost-beat bitset backtracking), reported in the team notes
runs = []
for n, v in xc_u0.items(): runs.append({"n": n, "u": 0, "program": "xc.cpp (dancing links, tempos as must-use columns)", "nodes": v, "tilings": 0})
for n, v in lr_u0.items(): runs.append({"n": n, "u": 0, "program": "lr.cpp (left/right backtracking)", "nodes": v, "tilings": 0})
for n, v in xc_u1.items(): runs.append({"n": n, "u": 1, "program": "xc.cpp (dancing links, one 5|d voice per class)", "nodes": v, "tilings": 0})
for n, v in b_u1.items(): runs.append({"n": n, "u": 1, "program": "lcount3c (second researcher, not in src/)", "nodes": v, "tilings": 0})

lemma = []
for n in range(2, 61):
    L = (5 * n - 1) // 4
    lemma.append({"n": n, "beats": 5 * n, "L": L, "tempos_not_div_5": L - L // 5, "multiples_of_5": L // 5, "max_u": (L // 5) // 5})
est = [{"n": n, "log10_crude": round(crude(5, n), 2), "log10_refined": round(refined(5, n), 2)} for n in range(10, 61)]

# ---- loops on a circle of 5n beats (definition in the README); T(n) = number of loops, counted with their turnings
loop_counts = {1: 1, 2: 0, 3: 0, 4: 0, 5: 0, 6: 240, 7: 560, 8: 1280, 9: 22680, 10: 32000}   # loop.cpp, xcyc.cpp and referee.cpp
loop_nodes = {1: 2, 2: 12, 3: 42, 4: 292, 5: 2503, 6: 6840, 7: 53048, 8: 206700, 9: 3240178}   # xcyc.cpp; n=10 counted by two team programs (loopb, bloopn)
# xcyc.cpp mode 2: within one round with the forced step set (u=0, exhaustive for n<=20), step-1 drummer turned to start at 0; nodes
round_forced = {2: 2, 3: 3, 4: 2, 5: 9, 6: 4, 7: 7, 8: 11, 9: 62, 10: 869, 11: 685, 12: 2310, 13: 10810, 14: 23941, 15: 1316371, 16: 676968,
                17: 6083938, 18: 17070080, 19: 186164833}   # xcyc.cpp; n=20 was done by referee.cpp and beats.cpp
round_none = {2: 7, 3: 18, 4: 34, 5: 160, 6: 283, 7: 794, 8: 2933, 9: 16256, 10: 69086, 11: 291847, 12: 885463}  # xcyc.cpp mode 1, nodes
loop6 = [[1, 0], [2, 14], [4, 11], [8, 5], [11, 25], [14, 12]]
# 21 drummers on 105 beats, every drummer inside one round (4d < 105); found by the team program beats.cpp (coordinator, 16:22 UTC),
# checked by three separate checkers (coordinator, researcher B, verify.py here). Steps 1..26 without 2, 7, 14, 18, 21; u = 1.
loop21 = [[1, 1], [3, 46], [4, 81], [5, 21], [6, 11], [8, 6], [9, 50], [10, 74], [11, 43], [12, 27], [13, 44], [15, 73], [16, 0],
          [17, 61], [19, 82], [20, 20], [22, 25], [23, 10], [24, 99], [25, 67], [26, 72]]
loops12 = [
    [[1, 0], [2, 45], [3, 25], [4, 40], [6, 11], [7, 58], [8, 6], [11, 10], [13, 7], [14, 13], [21, 15], [26, 24]],
    [[1, 0], [2, 11], [3, 27], [4, 8], [6, 29], [7, 38], [8, 26], [11, 21], [13, 18], [14, 55], [21, 25], [26, 56]],
    [[1, 0], [2, 10], [3, 28], [4, 38], [6, 5], [7, 45], [8, 19], [9, 21], [11, 25], [12, 8], [26, 49], [29, 26]],
    [[1, 0], [2, 50], [4, 16], [6, 25], [7, 5], [8, 14], [9, 39], [11, 7], [12, 11], [13, 42], [17, 36], [28, 17]],
    [[1, 0], [2, 46], [3, 24], [4, 10], [6, 35], [7, 51], [8, 13], [9, 7], [11, 55], [12, 8], [26, 31], [29, 42]],
    [[1, 0], [2, 6], [4, 32], [6, 15], [7, 31], [8, 18], [9, 49], [11, 13], [12, 5], [13, 30], [17, 20], [28, 55]],
    # largest step only 21
    [[1, 0], [2, 40], [3, 19], [6, 29], [7, 9], [8, 49], [11, 34], [14, 10], [16, 55], [18, 14], [19, 20], [21, 51]],
    [[1, 0], [3, 44], [4, 9], [6, 33], [8, 11], [9, 5], [11, 15], [12, 6], [16, 20], [17, 38], [18, 22], [21, 7]],
    [[1, 0], [3, 41], [4, 9], [6, 33], [8, 11], [9, 56], [11, 15], [12, 6], [16, 20], [17, 38], [18, 22], [21, 7]],
    # smallest total of steps found (112)
    [[1, 0], [2, 5], [3, 43], [4, 16], [6, 17], [7, 19], [8, 42], [9, 21], [13, 59], [17, 36], [19, 18], [23, 22]],
    [[1, 0], [2, 50], [3, 8], [4, 31], [6, 22], [7, 16], [8, 49], [9, 6], [13, 59], [17, 19], [19, 29], [23, 9]],
    # nine drummers inside one round together with the evenly spaced drummer d=12, smallest step total among those
    [[1, 0], [2, 22], [4, 42], [6, 17], [7, 11], [8, 43], [9, 38], [12, 9], [14, 52], [17, 19], [18, 37], [28, 16]],
]
data = {
    "title": "Twelve drummers drumming: perfect quintuplet rhythms",
    "loops": {"rule": "beats 0..5n-1 on a circle; drummer (d,a) hits a, a+d, a+2d, a+3d, a+4d (mod 5n); every beat hit once; all steps different; "
                       "1<=d<=5n/2 (d and -d sound the same), the five hits distinct, and of the two steps n and 2n (same rhythm) only n is allowed",
              "counts_T": loop_counts,
              "counts_checked": "n<=12: loop.cpp and referee.cpp (written separately); n<=10 also xcyc.cpp, n<=11 also a second researcher's program",
              "counts_T_more": {"11": 282040, "12": 579840, "programs": "loop.cpp and referee.cpp (n=11 also a second researcher's program)"},
              "prior_work": "J.-P. Davalan's music site had a section 'Circular Perfect Rhythmic Tilings' with explanations and tables; it is offline (25 Dec 2026, known only from a search index), so we do not know whether it covers five strokes",
              "rule_note": "in one sentence: no two drummers play the same pattern, not even turned (same as the step rules, verify.py checks n<=60); the rule about n and 2n matters twice for n<=12: without it n=2 has one loop (steps 2 and 4: 0 2 4 6 8 and 1 5 9 3 7) and n=12 has 592 more up to turning",
              "nodes": loop_nodes, "counts_up_to_turning": {n: (c // (5 * n) if n > 1 else 1) for n, c in loop_counts.items()},
              "smallest": {"n": 6, "beats": 30, "loop": loop6, "loop_other_class": [[1, 0], [2, 12], [4, 11], [8, 5], [11, 25], [14, 26]],
                           "step_sets": {"1,2,4,8,11,14": 120, "2,4,7,8,13,14": 120},
                           "note": "the 240 loops for n=6 fall into exactly two classes of 120 under turning, mirroring and multiplying by a unit mod 30; "
                                   "every one of them has a hidden symmetry x -> u*x+s of order 2 (for the two loops here: x -> 19x+9 and x -> 11x+25)"},
              "loops12": loops12,
              "within_one_round_found": {"n": 21, "beats": 105, "loop": loop21, "steps_left_out": [2, 7, 14, 18, 21],
                                         "note": "found by the team program beats.cpp; every drummer plays five strokes evenly spaced in time within one round"},
              "within_one_round_none": {"none_for_n": "2..20, so 21 is the smallest (n<=19: referee.cpp, xcyc.cpp and a second researcher's dancing links; n=20: referee.cpp, 1.02e9 nodes, and beats.cpp, 8.21e9 nodes; also beats.cpp n=19, verify.py n<=14)","rule": "same loops, but every drummer must finish inside one round: 4d < 5n",
                                        "n_max_checked": 20, "n_max_xcyc": max(round_forced), "nodes_all_steps": round_none, "nodes_forced_steps": round_forced,
                                        "checked_by_second_team_program_up_to": 19}},
    "rule": "split the beats 1..5n among n drummers; each plays 5 evenly spaced beats a, a+d, ..., a+4d; all tempos d different; every beat played exactly once",
    "status": "no explicit quintuplet tiling of the line is known; J.-P. Davalan's web pages report none for n=2..27; the searches here confirm it for n<=21",
    "smallest_possible_n_at_least": 22,
    "lemma": {"statement": "the largest usable tempo L=floor((5n-1)/4) is exactly the n-th number that is not a multiple of 5",
              "consequence": "a tiling uses all n non-multiples of 5 up to L except 5u of them, plus 5u multiples of 5, u in each class mod 5",
              "table": lemma},
    "exhaustive_runs": runs,
    "estimates": est,
    "examples": {
        "triplets_n5": {"k": 3, "n": 5, "source": "OEIS A261516", "voices": [[1, 3], [2, 9], [4, 6], [5, 2], [7, 1]]},
        "quadruplets_n15": {"k": 4, "n": 15, "source": "Ekhad, Pudwell and Zeilberger 2004 / OEIS A261517",
                            "voices": [[16, 1], [2, 2], [11, 3], [18, 5], [15, 7], [6, 9], [1, 10], [14, 16], [8, 18], [12, 19],
                                       [4, 20], [9, 29], [5, 35], [7, 39], [3, 48]]}},
    "near_miss": {"n": 21, "note": "19 of 21 drummers placed, 10 beats empty (two in every class mod 5); n=21 has no tiling, so no rearrangement can finish it",
                  "voices": [[1, 99], [2, 8], [3, 83], [4, 28], [5, 64], [6, 1], [7, 35], [10, 58], [12, 17], [13, 20], [14, 34], [15, 37],
                             [16, 6], [17, 9], [18, 21], [20, 11], [21, 3], [23, 4], [25, 5]],
                  "holes": [2, 15, 18, 23, 47, 61, 81, 85, 94, 104]},
}
# flat keys for the toy
data["counts"] = {str(n): c for n, c in loop_counts.items()}
data["loop6"] = loop6
data["loop21"] = loop21
data["counts_up_to_turning"] = {"6": 8, "7": 16, "8": 32, "9": 504, "10": 640, "11": 5128, "12": 9664,
                                "note": "T(n)/(5n); every number by at least two programs"}
data["counts_more"] = {"11": 282040, "12": 579840, "note": "loop.cpp and referee.cpp agree"}
data["loops12"] = loops12
data["line_none_up_to"] = max(set(xc_u1) | {20})
data["line_none_up_to_note"] = "our own searches (at least three programs for every n); not new: J.-P. Davalan's web pages report none for n=2..27"
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data.json")
json.dump(data, open(out, "w"), indent=1)
print("wrote", out, os.path.getsize(out), "bytes")
