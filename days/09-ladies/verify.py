#!/usr/bin/env python3
"""Checks for 'Nine ladies dancing' (queens that each attack exactly two others). Standard library only.

  1. an exhaustive search written from scratch for small boards (3..9, and 10 if the machine is not too slow):
     reproduces the known numbers and shows that the explicit recipe lists EVERY arrangement;
  2. the explicit recipe on bigger boards: every arrangement is legal, all are different (also after turning and
     flipping the board), they always form ONE single ring, and their number is the formula.
"""
import sys, time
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


def recipe(n):
    m = n - 1
    if n % 2 == 0:                                       # even boards, n >= 8
        for bits in product((0, 1), repeat=(n - 8) // 2):
            A = [2, m - 3] + picks(4, (m - 1) // 2, m, bits)
            Q = [(m, 0), (m, m), (0, 1), (1, 0), (m - 1, 0), (2, m - 1)]
            for a in A:
                Q += [(0, a), (m, m - a), (m - a, 0), (a, m)]
            yield Q
        yield ([(0, 0), (0, 1), (0, 3)] + [(1, j) for j in range(4, m - 2, 2)] + [(1, m)]
               + [(i, 0) for i in range(2, m, 2)] + [(i, m) for i in range(3, m - 1, 2)] + [(m - 2, 2)]
               + [(m - 1, j) for j in range(5, m - 1, 2)] + [(m, 2), (m, m - 1)])
        return
    k = (n - 3) // 2                                     # odd boards, n >= 5
    for q in range(1, k + 1):
        for bits in product((0, 1), repeat=k - q):
            A = list(range(1, q + 1)) + picks(q + 1, k, m - 1, bits)
            for p in range(1, q + 1):                    # side-steps on two walls: top after p, right after q
                yield ([(0, 0), (1, m), (m, 0), (m, m - 1)] + [(0 if a < p else 1, a) for a in A]
                       + [(a + 1, m if a < q else m - 1) for a in A] + [(m - a, 0) for a in A] + [(m, m - 1 - a) for a in A])
            for p in range(1, q):                        # side-steps top after p, left after q
                yield ([(0, j) for j in range(1, p + 1)] + [(1, a + 1) for a in A if a >= p] + [(1, m), (m, 0), (m, m)]
                       + [(a + 1, m) for a in A] + [(m - a, 1 if a >= q else 0) for a in A] + [(m, m - a) for a in A])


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


def main():
    for n in range(3, 11):
        if n == 10 and time.time() - T0 > 20:
            print("(skipping the exhaustive search for n=10: slow machine)")
            break
        S = exhaustive(n)
        ok = all(is_dance(s, n) for s in S) and len(S) == len({tuple(s) for s in S})
        classes = {canonical(s, n)[0] for s in S}
        text = "n=%d exhaustive: %d placements, %d different ones (known value %d)" % (n, len(S), len(classes), KNOWN[n])
        ok = ok and len(classes) == KNOWN[n]
        if n in (5, 7, 8, 9, 10):
            ok = ok and classes == {canonical(s, n)[0] for s in recipe(n)}
            text += ", exactly the list given by the recipe"
        if n >= 5:
            ok = ok and all(ring_sizes(s, n) == [2 * n - 2] for s in S)
            text += ", always one single ring"
        report(ok, text)
    for n in list(range(11, 22)) + [22, 24, 26]:
        if time.time() - T0 > 48:
            print("(stopping here: time budget used up)")
            break
        L = list(recipe(n))
        ok = all(is_dance(s, n) and ring_sizes(s, n) == [2 * n - 2] for s in L)
        forms = [canonical(s, n) for s in L]
        ok = ok and len({f[0] for f in forms}) == len(L) == formula(n) and all(f[1] == 8 for f in forms)
        ok = ok and (n not in KNOWN or KNOWN[n] == len(L))
        report(ok, "n=%d recipe: %d legal one-ring dances, all different, none symmetric = formula %s" % (
            n, len(L), "3*2^%d-%d" % ((n - 3) // 2, n) if n % 2 else "2^%d+1" % ((n - 8) // 2)))
    print("done in %.1f s, %d failures" % (time.time() - T0, BAD))
    sys.exit(1 if BAD else 0)


if __name__ == '__main__':
    main()
