#!/usr/bin/env python3
"""Builds ../data.json from the recipe and the small exhaustive searches in ../verify.py."""
import json, os, sys
sys.dont_write_bytecode = True
from itertools import product
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import verify as V


def ring_order(cells, n):
    """list of rings, each a list of squares in dancing order (neighbours in the list hold hands, last with first)"""
    nb, left, rings = V.neighbours(cells, n), set(cells), []
    while left:
        start = min(left)
        ring, cur = [start], start
        left.discard(start)
        while True:
            nxt = [q for q in nb[cur] if q in left]
            if not nxt:
                break
            # prefer walking along a row or column first, so that the order is reproducible
            nxt.sort(key=lambda q: (q[0] != cur[0] and q[1] != cur[1], q))
            cur = nxt[0]
            left.discard(cur)
            ring.append(cur)
        rings.append(ring)
    return rings


def entry(cells, n, **extra):
    rings = ring_order(cells, n)
    diag = []
    for r in rings:
        for a, b in zip(r, r[1:] + r[:1]):
            if a[0] != b[0] and a[1] != b[1]:
                diag.append([list(a), list(b)])
    e = dict(extra)
    e["rings"] = [[list(c) for c in r] for r in rings]
    e["diagonal_handholds"] = diag
    return e


def labelled_recipe(n):
    """the recipe again, with the choices written next to every arrangement (same order as verify.recipe)"""
    L, out = list(V.recipe(n)), []
    if n % 2 == 0:
        for bits in product((0, 1), repeat=(n - 8) // 2):
            out.append(dict(kind="even", flips=list(bits)))
        out.append(dict(kind="even-extra", flips=[]))
    else:
        k = (n - 3) // 2
        for q in range(1, k + 1):
            for bits in product((0, 1), repeat=k - q):
                out += [dict(kind="top+right", p=p, q=q, flips=list(bits)) for p in range(1, q + 1)]
                out += [dict(kind="top+left", p=p, q=q, flips=list(bits)) for p in range(1, q)]
    assert len(out) == len(L)
    return list(zip(L, out))


def small(n):
    seen, out = set(), []
    for s in V.exhaustive(n):
        c = V.canonical(s, n)[0]
        if c not in seen:
            seen.add(c)
            out.append(entry(sorted(s), n))
    return out


def main(checked_to):
    labelled = {3: 20, 4: 12, 6: 8}
    counts = []
    for n in range(3, checked_to + 1):
        a = V.KNOWN[n] if n in (3, 4, 6) else V.formula(n)
        counts.append(dict(n=n, queens=2 * n - 2, different=a, placements=labelled.get(n, 8 * a), new=n > 17))
    data = dict(
        slug="09-ladies",
        question="Put as many queens as possible on an n x n board so that every queen attacks exactly two others. In how many ways?",
        max_queens="2n-2 (n>=3)",
        formula=dict(odd="3*2^((n-3)/2) - n  for odd n>=5", even="2^((n-8)/2) + 1  for even n>=8"),
        exhaustively_checked_to=checked_to,
        found_by_two_programs_to=min(50, checked_to),
        scanned_without_the_recipe_to=110,      # src/complete/second/numbers.cpp
        proved_for_every_n="with the help of a computer, see complete.md",
        coordinates="[row, column], both counted from 0, row 0 is the top row",
        counts=counts,
        recipe=dict(
            m="n-1", k="(n-3)/2",
            odd="choose 1<=p<=q<=k; A = {1,...,q} plus one number of every pair {j, m-1-j}, q<j<=k (flip 0: j, flip 1: m-1-j)",
            top_right=["[0,0]", "[1,m]", "[m,0]", "[m,m-1]", "for a in A:", "[0,a] if a<p else [1,a]", "[a+1,m] if a<q else [a+1,m-1]", "[m-a,0]", "[m,m-1-a]"],
            top_left_needs_p_less_than_q=["[0,1]...[0,p]", "[1,m]", "[m,0]", "[m,m]", "[1,a+1] for a in A, a>=p", "for a in A:", "[a+1,m]", "[m-a,0] if a<q else [m-a,1]", "[m,m-a]"],
            even="n>=8; A = {2, m-3} plus one number of every pair {j, m-j}, 4<=j<=(m-1)/2 (flip 0: j, flip 1: m-j)",
            even_queens=["[m,0]", "[m,m]", "[0,1]", "[1,0]", "[m-1,0]", "[2,m-1]", "for a in A:", "[0,a]", "[a,m]", "[m,m-a]", "[m-a,0]"],
            even_one_extra_dance=["[0,0]", "[0,1]", "[0,3]", "[1,j] for j=4,6,...,m-3", "[1,m]", "[i,0] for i=2,4,...,m-1", "[i,m] for i=3,5,...,m-2", "[m-2,2]",
                                  "[m-1,j] for j=5,7,...,m-2", "[m,2]", "[m,m-1]"]),
        nine=[entry(sorted(c), 9, **info) for c, info in labelled_recipe(9)],
        boards={str(n): (small(n) if n in (3, 4, 6) else [entry(sorted(c), n, **info) for c, info in labelled_recipe(n)])
                for n in (3, 4, 5, 6, 7, 8, 10, 11, 12)},
        big_examples={str(n): [entry(sorted(c), n, **info) for c, info in (labelled_recipe(n)[0], labelled_recipe(n)[len(labelled_recipe(n)) // 2], labelled_recipe(n)[-1])]
                      for n in (13, 16, 17, 20)},
        cube=dict(note="Distance x from the corners picks 8 border squares. Each line through two of them is an edge of a cube with these 8 squares as corners. "
                       "All 12 lines need exactly one lady, so the 4 ladies stand on alternate corners of the cube: 2 ways, one coin flip.",
                  squares=["top x", "top m-x", "bottom x", "bottom m-x", "left x", "left m-x", "right x", "right m-x"],
                  way_A=["top x", "right x", "bottom m-x", "left m-x"], way_B=["top m-x", "right m-x", "bottom x", "left x"]),
    )
    path = os.path.join(os.path.dirname(HERE), "data.json")
    with open(path, "w") as f:
        json.dump(data, f, separators=(",", ":"))
    print(path, os.path.getsize(path), "bytes")


if __name__ == "__main__":
    main(int(sys.argv[1]) if len(sys.argv) > 1 else 25)
