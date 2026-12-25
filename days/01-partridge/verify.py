#!/usr/bin/env python3
"""Checks for Day 1 (partridge squares on a tube, a twisted ribbon and a wreath). Standard library only.

    python3 verify.py          about 20 to 40 seconds on a free processor core

What it does NOT do: repeat the big n = 7 searches. Those need the C++ programs in src/ (minutes of computer time).
"""
import collections, json, math, os, sys, time

sys.setrecursionlimit(10000)
HERE = os.path.dirname(os.path.abspath(__file__))
D = json.load(open(os.path.join(HERE, 'data.json')))
bad = 0


def report(ok, text):
    global bad
    bad += not ok
    print(('PASS ' if ok else 'FAIL ') + text, flush=True)


# ---------- the four sheets: which cell of the T x T sheet do we land on? ----------
def cell(surface, T, x, y):
    if surface == 'flat':
        return (x, y) if 0 <= x < T and 0 <= y < T else None
    if surface == 'tube':                       # left edge glued to right edge
        return (x % T, y) if 0 <= y < T else None
    if surface == 'ribbon':                     # the same, with a half twist (Moebius band)
        if not 0 <= y < T: return None
        return (x % T, y) if (x // T) % 2 == 0 else (x % T, T-1-y)
    return (x % T, y % T)                       # wreath: both pairs of edges glued (torus)


def is_partridge(squares, n, surface):
    T = n*(n+1)//2
    seen = set()
    for x, y, k in squares:
        for i in range(k):
            for j in range(k):
                c = cell(surface, T, x+i, y+j)
                if c is None or c in seen: return False
                seen.add(c)
    sizes = collections.Counter(k for _, _, k in squares)
    return len(seen) == T*T and all(sizes[k] == k for k in range(1, n+1)) and len(squares) == T


def pinwheel(squares, n, surface):
    """+1 or -1 if the four neighbours of the 1x1 form a pinwheel (and which way it turns), else 0."""
    T = n*(n+1)//2
    owner = {}
    for idx, (x, y, k) in enumerate(squares):
        for i in range(k):
            for j in range(k): owner[cell(surface, T, x+i, y+j)] = idx
    (x, y, _), = [s for s in squares if s[2] == 1]
    at = lambda dx, dy: owner.get(cell(surface, T, x+dx, y+dy))
    r, u, l, d = at(1, 0), at(0, 1), at(-1, 0), at(0, -1)
    if None in (r, u, l, d) or len({r, u, l, d}) < 4: return 0
    if at(1, 1) == r and at(-1, 1) == u and at(-1, -1) == l and at(1, -1) == d: return 1
    if at(1, -1) == r and at(1, 1) == u and at(-1, 1) == l and at(-1, -1) == d: return -1
    return 0


# ---------- 1. the pictures ----------
hero = D['hero12']
report(is_partridge(hero, 12, 'flat'), 'the front-page picture: 78 squares (one 1x1 ... twelve 12x12) fill a 78 x 78 box exactly')
report(pinwheel(hero, 12, 'flat') != 0, 'in it, the four neighbours of the 1x1 form a pinwheel')
tube = D['tube8']
report(is_partridge(tube, 8, 'tube'), 'the tube picture: 36 squares fill a 36 x 36 sheet whose left and right edges are glued')
sliced = [sum(any((x+i) % 36 == c for i in range(1, k)) for x, y, k in tube) for c in range(36)]
report(min(sliced) >= 1 and min(sliced) == D['tube8_min_sliced'], f'every straight cut along the tube slices at least {min(sliced)} squares, so it cannot be unrolled into a flat solution')

above = [s for s in tube if s[1] >= 8]         # no square crosses height 8, so the ring below it can be turned by itself
rest = [sum(any((x+i) % 36 == c for i in range(1, k)) for x, y, k in above) for c in range(36)]
report(all(y+k <= 8 for x, y, k in tube if y < 8) and min(rest) >= 1,
       f'turning its bottom ring does not help: in the part above, every straight cut still slices at least {min(rest)} squares')


for i, wreath in enumerate(D['wreath8']):
    cuts = [min(sum(any((s[a]+j) % 36 == c for j in range(1, s[2])) for s in wreath) for c in range(36)) for a in (0, 1)]
    report(is_partridge(wreath, 8, 'wreath') and cuts == D['wreath8_min_sliced'][i] and min(cuts) >= 1 and pinwheel(wreath, 8, 'wreath') != 0,
           f'wreath picture {i+1}: 36 squares fill a 36 x 36 sheet with both pairs of edges glued. Every upright cut slices at least {cuts[0]} and every level cut at least {cuts[1]}, so it never unrolls')

flat = D['flat8']
report(is_partridge(flat, 8, 'flat') and is_partridge(flat, 8, 'tube') and is_partridge(flat, 8, 'ribbon') and is_partridge(flat, 8, 'wreath'),
       'a flat solution with 8 sizes stays a solution on the tube, the ribbon and the wreath, so 8 sizes are enough everywhere')


# ---------- 2. small cases again, by a deliberately simple method ----------
def cover(at, stock):
    """at[c]: the places (bit mask, size-1) whose first cell is c. Always fill the first empty cell; count all complete fillings."""
    left = list(stock)

    def go(free):
        if not free: return 1
        total = 0
        for m, k in at[(free & -free).bit_length()-1]:
            if left[k] and m & free == m:
                left[k] -= 1
                total += go(free ^ m)
                left[k] += 1
        return total
    return go((1 << len(at))-1)


def naive_count(surface, T, stock):
    """Exact cover: always fill the first empty cell, try every square in every position that covers it and fits.
    On the glued sheets the single 1x1 is held in the first column (tube, ribbon) or in the first cell (wreath)."""
    at = [[] for _ in range(T*T)]
    for k in range(1, len(stock)+1):
        if not stock[k-1] or k > T: continue
        for y in range(T):
            for x in range(T):
                if k == 1 and ((surface in ('tube', 'ribbon') and x) or (surface == 'wreath' and (x or y))): continue
                cs = [cell(surface, T, x+i, y+j) for i in range(k) for j in range(k)]
                if None in cs or len(set(cs)) < k*k: continue
                m = 0
                for a, b in cs: m |= 1 << (b*T+a)
                at[(m & -m).bit_length()-1].append((m, k-1))      # filed under its first cell: all earlier cells are full by then
    return cover(at, stock)


control = {'flat': 16, 'tube': 32, 'ribbon': 28, 'wreath': 48}
got = {s: naive_count(s, 16, (1, 0, 3, 2, 3, 2, 1)) for s in control}
report(got == control, f'control: a 16 x 16 sheet that does have solutions gives {got}, the same as the fast programs')
for s in ('flat', 'tube', 'ribbon', 'wreath'):
    report(all(naive_count(s, n*(n+1)//2, tuple(range(1, n+1))) == 0 for n in (2, 3, 4, 5)), f'{s}: no solution for n = 2, 3, 4, 5')


def leaning_count(a, b, stock):
    """The wreath with all squares leaning: whole-number plane where (x, y), (x+a, y+b) and (x-b, y+a) are the same cell. The 1x1 is held."""
    n, g = len(stock), math.gcd(a, b)
    loop = (a*a+b*b)//g                                        # every row closes up after `loop` cells, and there are g different rows
    i = next(i for i in range(loop) if (g-i*b) % a == 0)
    slide = (i*a-(g-i*b)//a*b) % loop                          # going up g rows is the same as going `slide` cells to the right
    where = lambda x, y: (y % g)*loop+(x-y//g*slide) % loop
    turn = lambda r, s: (r << s | r >> (loop-s)) & row         # one row, moved s cells to the right
    row, top = (1 << loop)-1, loop*(g-1)
    col = sum(1 << loop*y for y in range(g))
    left = lambda f: (f & ~col) >> 1 | (f & col) << (loop-1)   # move all marked cells one step to the left, right, down, up
    right = lambda f: (f & ~(col << (loop-1))) << 1 | (f >> (loop-1)) & col
    down = lambda f: f >> loop | turn(f & row, slide) << top
    up = lambda f: (f & ((1 << top)-1)) << loop | turn(f >> top, loop-slide)
    put = [[sum(1 << c for c in {where(c % loop+i, c//loop+j) for i in range(k) for j in range(k)}) for c in range(g*loop)] for k in range(1, n+1)]

    def go(free, left_over):                                   # always fill the cell that the fewest places can cover
        if not free: return 1
        fits, p, seen = [], free, [free]+[0]*6                 # seen[i]: cells that at least i places cover
        for k in range(n):
            if k: p &= left(p); p &= down(p)
            if not left_over[k]: continue
            fits.append((k, p))                                # p: lower-left cells where this size fits
            r = p
            for _ in range(k+1):
                q = r
                for _ in range(k+1):
                    for i in range(6, 0, -1): seen[i] |= seen[i-1] & q
                    q = right(q)
                r = up(r)
        if free & ~seen[1]: return 0
        pick = next((z for z in (seen[i] & ~seen[i+1] for i in range(1, 6)) if z), free)
        c = (pick & -pick).bit_length()-1
        spots = [(k, q) for k, p in fits for i in range(k+1) for j in range(k+1) for q in [where(c % loop-i, c//loop-j)] if p >> q & 1]
        return sum(go(free & ~put[k][q], left_over[:k]+(left_over[k]-1,)+left_over[k+1:]) for k, q in spots)
    return go((1 << g*loop)-2, (stock[0]-1,)+tuple(stock[1:]))


report(leaning_count(1, 2, (1, 1)) == 1 and leaning_count(16, 0, (1, 0, 3, 2, 3, 2, 1)) == control['wreath'],
       'control: the search for leaning squares finds the known pattern of one 1x1 and one 2x2, and the upright count above')
report([n for n in range(2, 9) if any(math.isqrt(t*t-a*a)**2 == t*t-a*a for t in [n*(n+1)//2] for a in range(1, t))] == [4, 5]
       and leaning_count(6, 8, (1, 2, 3, 4)) == 0 and leaning_count(9, 12, (1, 2, 3, 4, 5)) == 0,
       'wreath with leaning squares: possible at all only for n = 4 and 5 (up to n = 8), and there is no solution')
least = lambda length, n: -(-length//n)                        # a column of this length needs at least so many squares of size n or less
report(all((n*(n+1)//2-1)*least(n*(n+1)//2, n) + 1+least(n*(n+1)//2-1, n) > sum(k*k for k in range(1, n+1)) for n in (2, 4)),
       'n = 2 and n = 4 fail on every sheet by counting alone: the columns would have to cross more squares than there are')
band = {(3, 2, 1), (4, 2, 3), (0, 0, 3), (2, 3, 2), (3, 0, 2), (0, 3, 2), (5, 0, 2), (7, 0, 5)}             # a ribbon 12 long and 5 wide
lap = lambda x, y, k: (x, y, k) if x < 12 else (x-12, 5-y-k, k)                                            # one lap further on, all is upside down
report({(x+i, y+j) for x, y, k in band for i in range(k) for j in range(k)} == {(x, y) for x in range(12) for y in range(5)} and sum(k*k for x, y, k in band) == 60
       and {lap((19-x-k) % 24, y, k) for x, y, k in band} == band and lap(19-3-1, 2, 1) == (3, 2, 1),
       'ribbon: a mirror can keep a 1x1 and its pinwheel in place (example on a 12 x 5 ribbon), so the ribbon needs the next check, too')


def kept(T, c, k, lonely):
    """All k-squares at whole-number positions that the mirror x -> c-x of a T x T ribbon keeps: on the mirror line, or on the lonely point."""
    return [(x, y) for x in range(T) for y in range(T-k+1) if (c-x-k) % (2*T) == x+T*lonely and (y == T-y-k or not lonely)]


sheets = [n*(n+1)//2 for n in range(3, 11)]
report(any(kept(15, c, 1, True) for c in range(30)) and any(kept(15, c, 3, False) for c in range(30))
       and not any(kept(T, c, 1, True) and kept(T, c, 3, False) for T in sheets for c in range(2*T)),
       'ribbon: no mirror keeps a 1x1 on the lonely point and also a 3x3 on the mirror line (all mirrors, n = 3 to 10, whole-number positions)')


def skyline_count(n, T, stock, tube):
    """A second method: build upwards, always fill the lowest gap, remember positions already solved."""
    memo, wall = {}, 10**6

    def go(h, c):
        lo = min(y for _, y in h)
        if lo == T: return 1
        if len(h) == 1:                                   # level all the way round: the next square may start anywhere
            return sum(k*go(((k, lo+k), (T-k, lo)) if k < T else ((k, lo+k),), c[:k-1]+(c[k-1]-1,)+c[k:])
                       for k in range(1, n+1) if c[k-1] and lo+k <= T and k <= T)
        h = min((h[i:]+h[:i] for i, (w, y) in enumerate(h) if y == lo), key=lambda r: (r[0][0], r))
        if (h, c) in memo: return memo[h, c]
        w, y = h[0]
        depth = min(h[-1][1], h[1][1], T)-y
        total = 0
        if sum(k*k*c[k-1] for k in range(1, min(w, n)+1)) >= w*depth:
            for k in range(1, min(w, n)+1):
                if not c[k-1] or y+k > T: continue
                out = []
                for a, b in [(k, y+k)] + ([(w-k, y)] if w > k else []) + list(h[1:]):
                    if out and out[-1][1] == b: out[-1] = (out[-1][0]+a, b)
                    else: out.append((a, b))
                if len(out) > 1 and out[0][1] == out[-1][1]:
                    out[0] = (out[0][0]+out[-1][0], out[0][1]); out.pop()
                total += go(tuple(out), c[:k-1]+(c[k-1]-1,)+c[k:])
        memo[h, c] = total
        return total
    return go(((T, 0),) if tube else ((T, 0), (1, wall)), tuple(stock))


report(skyline_count(7, 16, (1, 0, 3, 2, 3, 2, 1), True) == 32*16 and skyline_count(7, 16, (1, 0, 3, 2, 3, 2, 1), False) == 16,
       'control: the second method gives the same 16 x 16 counts')
report(skyline_count(6, 21, range(1, 7), True) == 0 and skyline_count(6, 21, range(1, 7), False) == 0, 'flat and tube: no solution for n = 6')


# ---------- 3. wreath solutions with half-turn symmetry ----------
def half_turn_wreath(n):
    """Squares 1, 3, 5, 7 must sit on the four fixed points of the half turn; all others come in opposite pairs."""
    T = n*(n+1)//2
    bit = lambda x, y: 1 << ((y % T)*T + x % T)
    def sq(x, y, k):
        m = 0
        for i in range(k):
            for j in range(k): m |= bit(x+i, y+j)
        return m
    pair = {k: [[sq(x, y, k) | sq(1-x-k, 1-y-k, k) for x in range(T)] for y in range(T)] for k in range(1, n+1)}
    full = (1 << (T*T))-1
    col = [sum(((1 << s)-1) << (T*y+T-s) for y in range(T)) for s in range(T+1)]              # the last s columns
    def shift(f, sx, sy):                                                                       # move everything by (sx, sy), wrapping round
        if sx: f = ((f & ~col[sx]) << sx) | ((f & col[sx]) >> (T-sx))
        if sy: f = ((f << (T*sy)) & full) | (f >> (T*(T-sy)))
        return f
    nodes = 0

    def go(free, c):
        nonlocal nodes
        nodes += 1
        if not free: return 1
        fits, p = {}, free
        for k in range(1, n+1):
            if k > 1:
                p &= shift(p, T-1, 0); p &= shift(p, 0, T-1)
            if c[k]: fits[k] = p                       # lower-left cells of all places where a k-square fits
        nl, nr = free & ~shift(free, 1, 0), free & ~shift(free, T-1, 0)       # blocked on the left / on the right
        nd, nu = ~shift(free, 0, 1), ~shift(free, 0, T-1)                     # blocked below / above
        best = None
        for i, cor in enumerate((nl & nd, nr & nd, nl & nu, nr & nu)):        # inner corners, four orientations
            if not cor: continue
            s1 = s2 = s3 = 0
            for k in fits:
                q = cor & shift(fits[k], (k-1) if i & 1 else 0, (k-1) if i & 2 else 0)
                s3 |= s2 & q; s2 |= s1 & q; s1 |= q
            if cor & ~s1: return 0                                            # a corner that nothing fits
            for rank, z in enumerate((s1 & ~s2, s2 & ~s3, s3)):
                if z and (best is None or rank < best[0]): best = (rank, i, z & -z)
        room, small = bin(free).count('1'), 0
        for k in range(1, n+1):                                               # cells out of reach for k-squares must be filled by smaller ones
            if not c[k]: continue
            o, have = fits[k], 1
            while have < k:
                t = min(have, k-have); o |= shift(o, t, 0); have += t
            have = 1
            while have < k:
                t = min(have, k-have); o |= shift(o, 0, t); have += t
            if room-bin(o).count('1') > small: return 0
            small += 2*c[k]*k*k
        total = 0
        if best:
            _, i, b = best
            j = b.bit_length()-1
            x, y = j % T, j//T
            spots = [(k, (x-(k-1)*(i & 1)) % T, (y-(k-1)*(i >> 1)) % T) for k in fits]
        else:                                                                 # no corner yet: any cell next to a covered one
            j = (nl & -nl).bit_length()-1
            spots = [(k, j % T, (j//T-t) % T) for k in fits for t in range(k)]
        for k, x, y in spots:
            if fits[k] >> (y*T+x) & 1:
                c[k] -= 1
                total += go(free & ~pair[k][y][x], c)
                c[k] += 1
        return total
    total = 0
    h = T//2
    for spots in ([(h, 0), (0, h), (h, h)], [(h, 0), (h, h), (0, h)], [(h, h), (h, 0), (0, h)]):    # the other three are diagonal mirror images
        free, ok = full ^ bit(0, 0), True
        for k, (x, y) in zip((3, 5, 7), spots):
            m = sq(x-(k-1)//2, y-(k-1)//2, k)
            ok = ok and m & free == m
            free &= ~m
        if ok:
            total += go(free, [0]+[(k-(k % 2))//2 for k in range(1, n+1)])
    return total, nodes


for n in (7, 8):
    t0 = time.process_time()
    r, nodes = half_turn_wreath(n)
    report(r == 0, f'wreath: no solution for n = {n} looks the same after a half turn ({nodes} positions, {time.process_time()-t0:.0f} s)')

print('all checks passed' if not bad else f'{bad} check(s) FAILED')
sys.exit(1 if bad else 0)
