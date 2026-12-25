#!/usr/bin/env python3
"""Writes ../data.json and the two 200-term tables (OEIS b-file format)."""
import json
import os
from fractions import Fraction
from itertools import permutations
from math import exp, factorial

from formula import legal, table_three_rules, table_two_rules

HERE = os.path.dirname(os.path.abspath(__file__))
a, b = table_two_rules(200), table_three_rules(200)
for name, seq in (("b367537.txt", a), ("b367538.txt", b)):
    with open(os.path.join(HERE, name), "w") as f:
        f.write("# %s: n, a(n) for n = 1..200 (draft table, not submitted to the OEIS)\n" % name[1:-4].join(["A", ""]))
        f.writelines("%d %d\n" % (n, seq[n]) for n in range(1, 201))


def chance(v, people):
    return float(Fraction(v, factorial(people)))


def one_in(v, people):
    return round(float(Fraction(factorial(people), v)), 6) if v else None


couples = [dict(n=n, legal=str(a[n]), legal_mirror_rule=str(b[n]), chance=round(chance(a[n], 2 * n), 10),
                chance_mirror_rule=round(chance(b[n], 2 * n), 10), one_in=one_in(a[n], 2 * n),
                one_in_mirror_rule=one_in(b[n], 2 * n)) for n in range(1, 61)]
mixed = []
for n in range(0, 13):
    for s in range(0, 13):
        if n + s:
            v, w, N = legal(n, s), legal(n, s, True), 2 * n + s
            mixed.append([n, s, str(v), str(w), one_in(v, N), one_in(w, N)])


def all_legal(n, mirror):
    """Every legal draw for n couples; people 0..2n-1, partner of i is i^1, draw[i] = who i gives to."""
    out = []
    for p in permutations(range(2 * n)):
        if any(p[i] in (i, i ^ 1) or p[p[i]] == i for i in range(2 * n)):
            continue
        if mirror and any(p[i ^ 1] == p[i] ^ 1 for i in range(2 * n)):
            continue
        out.append(list(p))
    return out


def series(n, c1, c2, c3, limit):                       # proven expansion; the error is far below the digits shown for n >= 1000
    return round(1 / (limit * (1 + c1 / n + c2 / n ** 2 + c3 / n ** 3)), 6)


big = [{"n": n, "one_in": series(n, -3 / 4, -7 / 32, 19 / 128, exp(-2.5)),
        "one_in_mirror_rule": series(n, -3 / 2, -1 / 4, 19 / 24, exp(-3))} for n in (1000, 10 ** 6, 10 ** 9)]
assert abs(one_in(a[200], 400) - series(200, -3 / 4, -7 / 32, 19 / 128, exp(-2.5))) < 2e-6
two, three, three_m = all_legal(2, False), all_legal(3, False), all_legal(3, True)
assert (len(two), len(three), len(three_m)) == (a[2], a[3], b[3]) == (2, 48, 32)
data = {
    "rules": {
        "1": "Nobody draws their own name or their partner's.",
        "2": "No swaps: if A draws B, then B does not draw A.",
        "3 (optional, 'mirror rule')": "No mirror couples: if A draws B, then A's partner does not draw B's partner."},
    "how_to_read": "legal = number of legal draws out of (2n)! possible ones; one_in = average number of tries when names "
                   "are pulled blindly and everything is redone until the draw is legal; big numbers are strings (use BigInt).",
    "headline_numbers": {
        "limit": {"formula": "e^(-5/2)", "chance": exp(-2.5), "one_in": exp(2.5)},
        "limit_mirror_rule": {"formula": "e^(-3)", "chance": exp(-3), "one_in": exp(3)},
        "limit_general": "if a share c of the guests come as couples: e^-(3/2 + c), with the mirror rule e^-(3/2 + c + c^2/2)",
        "unluckiest_party": {"couples": 4, "singles": 0, "chance": "221/3360", "one_in": 3360 / 221,
                             "chance_mirror_rule": "5/168", "one_in_mirror_rule": 33.6},
        "luckiest_couples_only_party": {"couples": 2, "chance": "1/12", "one_in": 12}},
    "approach_to_limit": {"rules 1+2": "e^(-5/2) (1 - 3/(4n) - 7/(32n^2) + 19/(128n^3) + ...)",
                          "rules 1+2+3": "e^(-3) (1 - 3/(2n) - 1/(4n^2) + 19/(24n^3) + ...)"},
    "open_question_answered": {
        "where": "https://oeis.org/A322750", "asked_by": "Russell Y. Webb", "entry_dated": "2018-12-25",
        "quote": "Is there a way to compute the percentage of graphs satisfying the condition in the limit as n approaches infinity?",
        "answer": "Yes: e^(-5/2) = 8.2085 percent.",
        "coincidence": "The entry thanks the seven other members of the gift group that inspired it: eight people, so presumably four "
                       "couples, the unluckiest party there is (in that version, where all couples must be linked, 11/168 = 1 in 15.27)."},
    "big_parties": big,
    "couples": couples,
    "mixed": {"columns": ["couples", "singles", "legal", "legal_mirror_rule", "one_in", "one_in_mirror_rule"], "rows": mixed},
    "examples": {
        "convention": "people 0..2n-1, partners are 0&1, 2&3, 4&5, ...; draw[i] is the person i gives to",
        "two_couples_all_2_legal_draws": two,
        "three_couples_all_48_legal_draws": three,
        "three_couples_all_32_legal_draws_with_mirror_rule": three_m},
}
path = os.path.join(HERE, "..", "data.json")
json.dump(data, open(path, "w"), separators=(",", ":"))
print(os.path.getsize(path), "bytes in data.json;", len(mixed), "mixed parties;",
      "unluckiest:", max(mixed, key=lambda r: r[4] or 0)[:2], max(mixed, key=lambda r: r[5] or 0)[:2])
