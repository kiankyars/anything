#!/usr/bin/env python3
"""How unfair is "put only the bad slip back and pull again"?  Exact numbers for every pulling order, rules 1+2.

People pull one after another.  A forbidden name goes back and is pulled again at once, so everybody gets a random name
among the allowed ones that are still in the hat; if there is none, the draw is stuck.  Only the places of the couples in
the queue matter: mate[i] is the turn at which the partner of the i-th person pulls.

python3 patching.py 4      4 couples, all 105 queues (a few seconds); 3 couples: 15 queues, at once
"""
import sys
from fractions import Fraction
from math import lcm


def queues(n, mate=()):
    """All ways to place n couples in a queue of 2n people."""
    mate = mate or (None,) * (2 * n)
    if None not in mate:
        yield mate
        return
    a = mate.index(None)
    for b in range(a + 1, 2 * n):
        if mate[b] is None:
            yield from queues(n, tuple(b if x == a else a if x == b else m for x, m in enumerate(mate)))


def patched(mate):
    """(chance to get stuck, chance of the likeliest legal draw / chance of the rarest one, number of legal draws)"""
    N, whole = len(mate), 1
    for left in range(1, N + 1):
        whole *= lcm(*range(1, min(left, N - 1) + 1))           # so that all chances are whole numbers out of `whole`
    give, stuck, legal = [None] * N, 0, []

    def pull(i, hat, chance):
        nonlocal stuck
        if i == N:
            legal.append(chance)
            return
        allowed = [j for j in hat if j != i and j != mate[i] and not (j < i and give[j] == i)]
        if not allowed:
            stuck += chance
        for j in allowed:
            give[i] = j
            pull(i + 1, [k for k in hat if k != j], chance // len(allowed))
    pull(0, list(range(N)), whole)
    assert stuck + sum(legal) == whole
    return Fraction(stuck, whole), Fraction(max(legal), min(legal)), len(legal)


if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 4
    by_couple = tuple(i ^ 1 for i in range(2 * n))              # Ann, her partner, Bob, his partner, ...
    print(n, "couples, couple by couple: stuck %s, likeliest : rarest = %s, legal draws %d" % patched(by_couple))
    all_queues = [patched(q) for q in queues(n)]
    print(len(all_queues), "queues: stuck between %.4f and %.4f, likeliest : rarest between %s and %s" % (
        min(r[0] for r in all_queues), max(r[0] for r in all_queues), min(r[1] for r in all_queues), max(r[1] for r in all_queues)))
