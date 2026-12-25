#!/usr/bin/env python3
"""Checks for 'Nine ladies dancing' (queens that each attack exactly two others). Standard library only.

  1. a complete search written from scratch for small boards (n = 3..9, and 10 if the machine is not too slow):
     reproduces the known numbers and shows that the explicit recipe lists EVERY arrangement;
  2. a second, faster complete search (the "budgets" of proof.md, section 6; no recipe and no coin flips in it) for n = 3..19:
     n = 18 and 19 are NEW numbers, found here from scratch: 33 and 749;
  3. the explicit recipe on bigger boards (n = 11..26): every arrangement is legal, all are different (also after
     turning and flipping the board), they always form ONE single ring, and their number is the formula;
  4. random coin flips on big boards (up to 101 x 101): still legal, still one ring, and the empty and doubled
     diagonals are the ones announced in proof.md;
  5. data.json: every stored dance is legal and in ring order, the lists called complete are complete, the table follows the formulas;
  6. the "flip lemma" and the "cover count" of proof.md, which src/flips.cpp relies on: tested on every dance of the small
     boards and of the recipe.
The complete searches for bigger boards are in src/ (C++), they take too long for this file.
"""
import json, os, random, sys, time
from itertools import product

T0 = time.time()
BAD = 0
DIRS = [(a, b) for a in (-1, 0, 1) for b in (-1, 0, 1) if a or b]
KNOWN = {3: 4, 4: 2, 5: 1, 6: 1, 7: 5, 8: 2, 9: 15, 10: 3, 11: 37, 12: 5, 13: 83, 14: 9, 15: 177, 16: 17, 17: 367}


def report(ok, text):
    global BAD
    BAD += not ok
    print(("PASS " if ok else "FAIL ") + text, flush=True)


def formula(n):
    return 3 * 2 ** ((n - 3) // 2) - n if n % 2 else 2 ** ((n - 8) // 2) + 1


# ------------------------------------------------------------------ geometry
def neighbours(cells, n):
    """for every queen: the first queen met in each of the 8 directions"""
    s, out = set(cells), {}
    for (i, j) in cells:
        seen = []
        for a, b in DIRS:
            x, y = i + a, j + b
            while 0 <= x < n and 0 <= y < n:
                if (x, y) in s:
                    seen.append((x, y))
                    break
                x += a
                y += b
        out[i, j] = seen
    return out


def is_dance(cells, n):
    """2n-2 different squares, every queen attacks exactly two others, exactly 4 of the 6n-2 lines are empty"""
    if len(set(cells)) != 2 * n - 2 or len(cells) != 2 * n - 2:
        return False
    if any(not (0 <= i < n and 0 <= j < n) for i, j in cells):
        return False
    lines = {('r', i) for i, j in cells} | {('c', j) for i, j in cells} | {('s', i + j) for i, j in cells} | {('d', i - j) for i, j in cells}
    return len(lines) == 6 * n - 6 and all(len(v) == 2 for v in neighbours(cells, n).values())


def ring_sizes(cells, n):
    nb, left, sizes = neighbours(cells, n), set(cells), []
    while left:
        cur, size = left.pop(), 1
        while True:
            nxt = [q for q in nb[cur] if q in left]
            if not nxt:
                break
            cur = nxt[0]
            left.discard(cur)
            size += 1
        sizes.append(size)
    return sorted(sizes)


def canonical(cells, n):
    m, forms = n - 1, []
    for g in range(8):
        t = []
        for i, j in cells:
            if g & 1: i = m - i
            if g & 2: j = m - j
            if g & 4: i, j = j, i
            t.append(i * n + j)
        t.sort()
        forms.append(tuple(t))
    return min(forms), len(set(forms))


# ------------------------------------------------------------------ the explicit recipe
def picks(lo, hi, total, bits):
    """one number out of every pair {j, total-j}, lo <= j <= hi : the coin flips"""
    return [j if b == 0 else total - j for j, b in zip(range(lo, hi + 1), bits)]


def even_main(n, bits):
    """even n >= 8; one coin flip for every pair {j, m-j}, 4 <= j <= (m-1)/2"""
    m = n - 1
    A = [2, m - 3] + picks(4, (m - 1) // 2, m, bits)
    Q = [(m, 0), (m, m), (0, 1), (1, 0), (m - 1, 0), (2, m - 1)]
    for a in A:
        Q += [(0, a), (m, m - a), (m - a, 0), (a, m)]
    return Q


def even_extra(n):
    m = n - 1
    return ([(0, 0), (0, 1), (0, 3)] + [(1, j) for j in range(4, m - 2, 2)] + [(1, m)]
            + [(i, 0) for i in range(2, m, 2)] + [(i, m) for i in range(3, m - 1, 2)] + [(m - 2, 2)]
            + [(m - 1, j) for j in range(5, m - 1, 2)] + [(m, 2), (m, m - 1)])


def odd_set(n, q, bits):
    return list(range(1, q + 1)) + picks(q + 1, (n - 3) // 2, n - 2, bits)


def odd_type1(n, p, q, bits):
    """odd n >= 5, side-steps on two walls: top after p, right after q (1 <= p <= q <= k)"""
    m, A = n - 1, odd_set(n, q, bits)
    return ([(0, 0), (1, m), (m, 0), (m, m - 1)] + [(0 if a < p else 1, a) for a in A]
            + [(a + 1, m if a < q else m - 1) for a in A] + [(m - a, 0) for a in A] + [(m, m - 1 - a) for a in A])


def odd_type2(n, p, q, bits):
    """side-steps top after p, left after q (1 <= p < q <= k)"""
    m, A = n - 1, odd_set(n, q, bits)
    return ([(0, j) for j in range(1, p + 1)] + [(1, a + 1) for a in A if a >= p] + [(1, m), (m, 0), (m, m)]
            + [(a + 1, m) for a in A] + [(m - a, 1 if a >= q else 0) for a in A] + [(m, m - a) for a in A])


def recipe(n):
    """all arrangements of the recipe"""
    if n % 2 == 0:
        for bits in product((0, 1), repeat=(n - 8) // 2):
            yield even_main(n, bits)
        yield even_extra(n)
        return
    k = (n - 3) // 2
    for q in range(1, k + 1):
        for bits in product((0, 1), repeat=k - q):
            for p in range(1, q + 1):
                yield odd_type1(n, p, q, bits)
            for p in range(1, q):
                yield odd_type2(n, p, q, bits)


def diagonal_table(cells, n):
    """(empty sums, sums used twice, empty differences, differences used twice)"""
    s, d = {}, {}
    for i, j in cells:
        s[i + j] = s.get(i + j, 0) + 1
        d[i - j] = d.get(i - j, 0) + 1
    twice = lambda t: sorted(x for x, c in t.items() for _ in range(c - 1))
    return ([x for x in range(2 * n - 1) if x not in s], twice(s), [x for x in range(1 - n, n) if x not in d], twice(d))


def big_board_check(n, tries, rnd):
    """random coin flips on a big board: legal, one ring, and exactly the diagonals announced in proof.md"""
    m, k = n - 1, (n - 3) // 2
    for t in range(tries):
        if n % 2 == 0:
            if t == 0:
                Q, table = even_extra(n), ([2 * m], [], [-m, 2 - m, m], [-3, 1])
            else:
                Q, table = even_main(n, [rnd.randrange(2) for _ in range((n - 8) // 2)]), ([0, 2 * m - 1], [1], [-m, 1 - m], [3 - m])
        else:
            q = rnd.randrange(1, k + 1)
            p = rnd.randrange(1, q + 1)
            bits = [rnd.randrange(2) for _ in range(k - q)]
            if t % 2 == 0 or p == q:
                Q, table = odd_type1(n, p, q, bits), ([p, 2 * m], [m + q], [-m, q + 1 - m], [1 - p])
            else:
                Q, table = odd_type2(n, p, q, bits), ([0, p + 1], [m - q + 1], [-m, m - q], [-p])
        if not is_dance(Q, n) or ring_sizes(Q, n) != [2 * n - 2] or diagonal_table(Q, n) != table or not (theorem2(Q, n) and cover_count(Q, n)):
            return False
    return True


# ------------------------------------------------------------------ exhaustive search (small boards)
def exhaustive(n):
    """all placements of 2n-2 queens with every queen seeing exactly two others.
    Only fact used: N queens with two attacks each occupy exactly 3N lines, so 4 lines stay empty."""
    N, cells = 2 * n - 2, [(i, j) for i in range(n) for j in range(n)]
    bit = {c: 1 << k for k, c in enumerate(cells)}
    rays, lines = [], {}
    for (i, j) in cells:
        r = []
        for a, b in DIRS:
            x, y, w = i + a, j + b, 0
            while 0 <= x < n and 0 <= y < n:
                w |= bit[x, y]
                x += a
                y += b
            if w: r.append(w)
        rays.append(r)
        for key in (('r', i), ('c', j), ('s', i + j), ('d', i - j)):
            lines[key] = lines.get(key, 0) | bit[i, j]
    lines, found = list(lines.values()), []

    def rec(Q, F):                                       # Q = queens, F = still undecided squares
        while True:
            q = bin(Q).count('1')
            if q > N or q + bin(F).count('1') < N: return
            if q == N: F = 0
            changed, w = False, Q
            while w:                                     # rules around every queen
                low = w & -w
                w ^= low
                sees, maybe, open_ = 0, 0, 0
                for r in rays[low.bit_length() - 1]:
                    if r & Q: sees += 1
                    elif r & F:
                        maybe += 1
                        open_ |= r & F
                if sees > 2 or sees + maybe < 2: return
                if sees == 2 and open_:
                    F &= ~open_
                    changed = True
            w = F
            while w:                                     # a queen here would already see three others
                low = w & -w
                w ^= low
                if sum(1 for r in rays[low.bit_length() - 1] if r & Q) > 2:
                    F ^= low
                    changed = True
            if not changed: break
        empty, best, options = 0, None, 99
        for l in lines:
            if not l & Q:
                f = l & F
                if not f: empty += 1
                else:
                    c = bin(f).count('1')
                    if c < options: best, options = f, c
        if empty > 4: return
        if best is None:
            if F:
                low = F & -F
                rec(Q | low, F ^ low)
                rec(Q, F ^ low)
            elif empty == 4 and bin(Q).count('1') == N:
                found.append(Q)
            return
        w = best
        while w:
            low = w & -w
            w ^= low
            F ^= low
            rec(Q | low, F)
        if empty < 4: rec(Q, F)

    rec(0, (1 << n * n) - 1)
    return [[c for c in cells if q & bit[c]] for q in found]


# ------------------------------------------------------------------ the same by another road, fast enough for n = 18 and 19
bits = getattr(int, "bit_count", lambda x: bin(x).count("1"))
RING = [(0, 1), (1, 1), (1, 0), (1, -1), (0, -1), (-1, -1), (-1, 0), (-1, 1)]          # direction k ^ 4 is opposite to direction k
CORNERS = [((0, 0, 0, 0), 1), ((1, 0, 0, 0), 4), ((1, 1, 0, 0), 4), ((1, 0, 0, 1), 2), ((1, 1, 1, 0), 4), ((1, 1, 1, 1), 1)]


def budget_search(n):
    """a second complete search, fast enough for n = 18 in plain Python. It uses the four empty lines and the "budget" of proof.md, section 6,
    but no recipe and no coin flips. The occupied corners show one of 6 patterns up to turning and mirroring; the result is a list of
    (queens, number of images of the corner pattern)."""
    m, N, L = n - 1, 2 * n - 2, 6 * n - 2
    ray, of, lo, hi = [[0] * 8 for _ in range(n * n)], [], [], []
    lines = [0] * L                                       # masks of the rows, columns, differences, sums
    inner, outer_d, outer_s = [0] * n, [0] * n, [0] * n   # squares on no outer line for t / on an outer difference / on an outer sum
    for s in range(n * n):
        i, j = divmod(s, n)
        for k, (a, b) in enumerate(RING):
            x, y = i + a, j + b
            while 0 <= x < n and 0 <= y < n:
                ray[s][k] |= 1 << x * n + y
                x += a
                y += b
        of.append((i, n + j, 2 * n + i - j + m, 4 * n - 1 + i + j))
        for l in of[s]: lines[l] |= 1 << s
        lo.append(abs(i - j) + 1)
        hi.append(n - abs(i + j - m))
        for t in range(1, n):
            (outer_d if t < lo[s] else inner if t < hi[s] else outer_s)[t] |= 1 << s
    size = [abs(d) for d in range(-m, m + 1)]             # |d| of a diagonal
    # an empty line uses up one of the four; the budget of t is spared if the line is outer for t
    price = [[1] * n] * (2 * n) + [[int(t > d) for t in range(n)] for d in size] + [[int(t < n - d) for t in range(n)] for d in size]
    rim = [min(i, m - i) for i in range(n)] * 2 + [min(d, m - d) for d in size] * 2
    order = [(l, lines[l]) for l in sorted(range(L), key=lambda l: rim[l])]
    found = []

    def put(state, s):
        Q, F, see, B, empty, wait, D, S = state           # queens, free squares, squares that see a queen in direction k, budgets, ...
        q, d, a = 1 << s, D >> s & 1, S >> s & 1          # is there already a queen on her difference / on her sum?
        B = [b - (d if t < lo[s] else 1 if t < hi[s] else a) for t, b in enumerate(B)]
        return Q | q, F & ~q, [x | ray[s][k ^ 4] for k, x in enumerate(see)], B, empty, wait + [s], D | lines[of[s][2]], S | lines[of[s][3]]

    def settle(state):
        """apply all rules until nothing changes; None if there is a contradiction"""
        Q, F, see, B, empty, wait, D, S = state
        one = two = three = 0
        for s in see:
            three |= two & s
            two |= one & s
            one |= s
        if Q & three: return None                         # somebody has three hands
        F &= ~three
        for q in wait:
            if two >> q & 1:                              # two hands: nobody else may stand on her other rays
                for r in ray[q]:
                    if not r & Q: F &= ~r
        wait = [q for q in wait if not two >> q & 1]
        while True:
            use = Q | F
            for l, line in order:
                if not line & use and l not in empty:
                    if len(empty) == 4: return None       # a fifth empty line
                    empty = empty | {l}
                    B = [b - p for b, p in zip(B, price[l])]
            if min(B) < 0: return None
            G = F
            for t in range(1, n):
                if not B[t]: G &= ~(inner[t] | outer_d[t] & D | outer_s[t] & S)
            if G == F: break
            F = G
        for q in wait:
            if sum(1 for r in ray[q] if r & use) < 2: return None
        return Q, F, see, B, empty, wait, D, S

    def rec(state, w):
        if state is None: return
        Q, F, empty, wait = state[0], state[1], state[4], state[5]
        k, best, fewest = bits(Q), 0, 10 ** 9
        if k == N:                                        # all queens are on the board
            if not wait: found.append(([divmod(s, n) for s in range(n * n) if Q >> s & 1], w))
            return
        for l, line in order:                             # the line without a queen that has the fewest free squares, near the corners first
            if not line & Q and l not in empty:
                c = bits(line & F)
                if c < fewest:
                    best, fewest = line, c
                    if c == 1: break
        if best:
            todo = best & F
            while todo:
                s = todo & -todo
                todo ^= s
                rec(settle(put(state, s.bit_length() - 1)), w)
                F ^= s                                    # from now on: nobody on this square
                state = (Q, F) + state[2:]
            if len(empty) < 4: rec(settle(state), w)
        elif k == N - 1:                                  # every line is settled and one queen is missing (more is impossible)
            for s in range(n * n):
                if F >> s & 1: rec(settle(put(state, s)), w)

    for pattern, w in CORNERS:
        state = (0, (1 << n * n) - 1, [0] * 8, [9] + [2] * m, frozenset(), [], 0, 0)
        for on, s in zip(pattern, (0, m, m * n, m * n + m)):
            state = put(state, s) if on else (state[0], state[1] & ~(1 << s)) + state[2:]
        rec(settle(state), w)
    return found


def theorem2(cells, n):
    """at most two diagonal handholds, and the distances to the edge add up to at most n-1"""
    nb = neighbours(cells, n)
    diagonal = sum(1 for q in cells for r in nb[q] if q[0] != r[0] and q[1] != r[1]) // 2
    return diagonal <= 2 and sum(min(i, j, n - 1 - i, n - 1 - j) for i, j in cells) <= n - 1


def flips(cells, n):
    """all dances reached from this one by a single flip (proof.md, section 5): lists (towards A, towards B)"""
    s, m, to_a, to_b = set(cells), n - 1, [], []
    for r0, c0, t in ((0, 0, m), (0, 0, m - 1), (0, 1, m - 1), (1, 0, m - 1), (1, 1, m - 1)):
        sides = ([c - c0 for r, c in s if r == r0], [c - c0 for r, c in s if r == r0 + t],
                 [r - r0 for r, c in s if c == c0], [r - r0 for r, c in s if c == c0 + t])
        first, last = max(min(v, default=n) for v in sides), min(max(v, default=-1) for v in sides)
        for x in range(1, (t + 1) // 2):
            if first < x and last > t - x:
                a = {(r0, c0 + x), (r0 + x, c0 + t), (r0 + t, c0 + t - x), (r0 + t - x, c0)}
                b = {(r0, c0 + t - x), (r0 + t - x, c0 + t), (r0 + t, c0 + x), (r0 + x, c0)}
                if b <= s: to_a.append(frozenset(s - b | a))
                if a <= s: to_b.append(frozenset(s - a | b))
    return to_a, to_b


def cover_count(cells, n):
    """number of marks = E_s + X_l - E_l - X_s - 2 for every K (proof.md, section 5)"""
    m, sums, diffs = n - 1, {}, {}
    for i, j in cells:
        sums[i + j] = sums.get(i + j, 0) + 1
        diffs[i - j] = diffs.get(i - j, 0) + 1
    for K in range((m + 1) // 2):
        short = [sums.get(x, 0) for x in range(2 * m + 1) if min(x, 2 * m - x) <= K] + [diffs.get(x, 0) for x in range(-m, m + 1) if m - abs(x) <= K]
        long_ = [sums.get(x, 0) for x in range(2 * m + 1) if abs(x - m) <= K] + [diffs.get(x, 0) for x in range(-m, m + 1) if abs(x) <= K]
        marks = 0
        for i, j in cells:
            a, b = sorted((min(i, m - i), min(j, m - j)))
            marks += (b - a <= K < a + b) + (m - a - b <= K)
        empty = lambda v: v.count(0)
        extra = lambda v: sum(c - 1 for c in v if c)
        if marks != empty(short) + extra(long_) - empty(long_) - extra(short) - 2 or marks > 4:
            return False
    return True


def cube_check(m, x):
    """the 8 edge squares at distance x from the corners, joined by common lines, form a cube with exactly two perfect covers"""
    S = [(0, x), (0, m - x), (m, x), (m, m - x), (x, 0), (m - x, 0), (x, m), (m - x, m)]
    lines = [('r', x), ('r', m - x), ('c', x), ('c', m - x), ('s', x), ('s', m - x), ('s', m + x), ('s', 2 * m - x), ('d', x), ('d', -x), ('d', m - x), ('d', x - m)]
    on = {l: [t for t, (i, j) in enumerate(S) if l in (('r', i), ('c', j), ('s', i + j), ('d', i - j))] for l in lines}
    covers = [w for w in range(256) if all(sum(w >> t & 1 for t in v) == 1 for v in on.values())]
    return all(len(v) == 2 for v in on.values()) and len({tuple(v) for v in on.values()}) == 12 and len(covers) == 2 and covers[0] ^ covers[1] == 255


def stored_dances(data):
    """every dance in data.json is legal, its squares are listed in ring order, complete lists have the right length; the table is right"""
    lists = [(9, data["nine"], True)] + [(int(n), e, True) for n, e in data["boards"].items()] + [(int(n), e, False) for n, e in data["big_examples"].items()]
    for n, entries, complete in lists:
        forms = set()
        for e in entries:
            rings = [[tuple(c) for c in r] for r in e["rings"]]
            cells = [c for r in rings for c in r]
            if not is_dance(cells, n): return False
            nb = neighbours(cells, n)
            if any(b not in nb[a] for r in rings for a, b in zip(r, r[1:] + r[:1])): return False
            forms.add(canonical(cells, n)[0])
        if len(forms) != len(entries) or complete and len(forms) != KNOWN[n]: return False
    return all(c["different"] == KNOWN.get(c["n"], formula(c["n"])) and (c["n"] < 5 or c["placements"] == 8 * c["different"]) for c in data["counts"])


def main():
    for n in range(3, 11):
        if n == 10 and time.time() - T0 > 20:
            print("(skipping the exhaustive search for n=10: slow machine)")
            break
        S = exhaustive(n)
        ok = all(is_dance(s, n) and theorem2(s, n) for s in S) and len(S) == len({tuple(s) for s in S})
        classes = {canonical(s, n)[0] for s in S}
        text = "n=%d exhaustive: %d placements, %d different ones (known value %d)" % (n, len(S), len(classes), KNOWN[n])
        ok = ok and len(classes) == KNOWN[n]
        if n in (5, 7, 8, 9, 10):
            ok = ok and classes == {canonical(s, n)[0] for s in recipe(n)}
            text += ", exactly the list given by the recipe"
        ok = ok and all(ring_sizes(s, n) == [2 * n - 2] for s in S)
        text += ", always one single ring"
        report(ok, text)
        everything = {frozenset(s) for s in S}
        moves = [f for s in S for side in flips(s, n) for f in side]
        report(all(f in everything for f in moves) and all(cover_count(s, n) for s in S),
               "n=%d: %d flips, each leads to another dance of the list; cover count right" % (n, len(moves)))
        found = budget_search(n)
        report(sum(w for s, w in found) == len(S) and {canonical(s, n)[0] for s, w in found} == classes, "n=%d: the search with budgets finds the same list" % n)
        if n == 9:
            nine = classes
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "data.json")) as f:
        data = json.load(f)
    report(len(data["nine"]) == 15 and {canonical([tuple(c) for r in e["rings"] for c in r], 9)[0] for e in data["nine"]} == nine,
           "data.json: its 15 dances for the 9 x 9 board are the complete list")
    report(stored_dances(data), "data.json: all other stored dances are legal and in ring order, and the table of counts is right")
    report(all(cube_check(m, x) for m in range(4, 40) for x in range(1, (m + 1) // 2)), "the cube: 8 edge squares, 12 lines, exactly 2 ways to put one lady on every line (boards up to n=40)")
    for n in list(range(11, 22)) + [22, 24, 26]:
        if time.time() - T0 > 35:
            print("(skipping the rest of these: slow machine)")
            break
        L = list(recipe(n))
        ok = all(is_dance(s, n) and ring_sizes(s, n) == [2 * n - 2] for s in L)
        forms = [canonical(s, n) for s in L]
        ok = ok and len({f[0] for f in forms}) == len(L) == formula(n) and all(f[1] == 8 for f in forms)
        ok = ok and (n not in KNOWN or KNOWN[n] == len(L))
        report(ok, "n=%d recipe: %d legal one-ring dances, all different, none symmetric = formula %s" % (
            n, len(L), "3*2^%d-%d" % ((n - 3) // 2, n) if n % 2 else "2^%d+1" % ((n - 8) // 2)))
        if n < 20:
            everything, normal, ok = {frozenset(s) for s in L}, 0, True
            for s in L:
                to_a, to_b = flips(s, n)
                normal += not to_a
                ok = ok and all(f in everything for f in to_a + to_b)
            report(ok and normal == (((n - 3) // 2) ** 2 if n % 2 else 2), "n=%d recipe: flips never leave it; %d normal dances" % (n, normal))
    rnd = random.Random(9)
    for n in (30, 41, 64, 75, 100, 101):
        if time.time() - T0 > 45:
            print("(skipping the rest of these: slow machine)")
            break
        report(big_board_check(n, 12, rnd), "n=%d: 12 random recipe dances of %d ladies are legal, one ring, diagonals as in proof.md" % (n, 2 * n - 2))

    def complete_search(n):
        found = budget_search(n)
        classes = {canonical(s, n)[0] for s, w in found}
        ok = all(is_dance(s, n) and ring_sizes(s, n) == [2 * n - 2] for s, w in found) and classes == {canonical(s, n)[0] for s in recipe(n)}
        report(ok and sum(w for s, w in found) == 8 * len(classes) and len(classes) == KNOWN.get(n, formula(n)),
               "n=%d complete search with budgets: %d placements, %d different ones (%s), exactly the list given by the recipe, always one single ring" % (
                   n, sum(w for s, w in found), len(classes), "known value %d" % KNOWN[n] if n in KNOWN else "NEW"))

    for n in (18, 19, 11, 12, 13, 14, 15, 16, 17):        # 18 is the first new number; the others only if there is time
        if n != 18 and time.time() - T0 > 30:
            print("(skipping the rest of the complete searches: slow machine)")
            break
        complete_search(n)
    print("done in %.1f s, %d failures" % (time.time() - T0, BAD))
    sys.exit(1 if BAD else 0)


if __name__ == '__main__':
    main()
