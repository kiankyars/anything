#!/usr/bin/env python3
"""Checks for "Seven swans a-swimming: smallest islands with n lakes".  Python 3 standard library only.

    python3 verify.py            about 10 seconds of computing; rebuilds from nothing every smallest island
                                 with up to 21 lakes, and with 26, 32, 39 and 47
    python3 verify.py 26         the same up to 26 lakes; about 15 seconds of computing

An island is a set of unit squares joined edge to edge. A lake is a pocket of water that cannot reach the open sea by
moving through edges. Two lakes may touch at a corner. "Different" means: not a turned or mirrored copy.
"""
import json, os, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = json.load(open(os.path.join(HERE, "data.json")))
TABLE = {row["lakes"]: row for row in DATA["table"]}
UPTO = int(sys.argv[1]) if len(sys.argv) > 1 else 21
T0, BAD = time.time(), 0


def report(ok, text):
    global BAD
    BAD += not ok
    print(("PASS " if ok else "FAIL ") + text + f"   [{time.time() - T0:.1f} s]", flush=True)


# ---------------------------------------------------------------- looking at one island (plain flood fill)
def survey(rows):
    """rows of text, '#' = land, anything else = water  ->  (squares, lakes) or None if the land is not in one piece"""
    H, W = len(rows), len(rows[0])
    land = {(r, c) for r in range(H) for c in range(W) if rows[r][c] == "#"}

    def fill(start, inside):
        seen, todo = {start}, [start]
        while todo:
            r, c = todo.pop()
            for p in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                if p not in seen and inside(p):
                    seen.add(p)
                    todo.append(p)
        return seen

    if len(fill(next(iter(land)), land.__contains__)) != len(land):
        return None
    water = {(r, c) for r in range(-1, H + 1) for c in range(-1, W + 1)} - land
    water -= fill((-1, -1), water.__contains__)
    lakes = 0
    while water:
        water -= fill(next(iter(water)), water.__contains__)
        lakes += 1
    return len(land), lakes


def copies(text):
    """all 8 turned / mirrored copies of an island written as rows joined by '/'"""
    g = text.split("/")
    for _ in range(4):
        g = ["".join(t) for t in zip(*g[::-1])]
        yield "/".join(g)
        yield "/".join(row[::-1] for row in g)


def standard(text):
    return min(copies(text))


# ---------------------------------------------------------------- building all smallest islands, box by box
# Why boxes: an island of s squares with n lakes satisfies 4s = 2(touching pairs) + (edges on water). It has at least s-1
# touching pairs, each lake uses at least 4 edges, and every row and column of its bounding box W x L uses at least 2 edges
# on the open sea. So  T = s + 1 - 2n >= W + L, and the difference ("waste") counts: closed loops of land, lakes bigger than
# one square, and notches (a row or column that meets the sea more than at its two ends). Squares of sea inside the box:
# (W-1)(L-1) - 3n - waste - (extra lake area), so 3n + waste <= (W-1)(L-1): only a few nearly square boxes are possible.
SEA0, SEA1, LAKE = 0, 1, 2  # sea in a column that has met no land yet / has met land; codes >= 3 are pieces of land


def islands_in_box(W, L, waste, max_sea, wanted_lakes):
    """every island with bounding box exactly W x L, exactly this waste (0 or 1) and a wanted number of lakes"""
    memo = [dict() for _ in range(W * L + 1)]

    def tidy(cells):
        names, out = {}, []
        for v in cells:
            if v > 2:
                v = names.setdefault(v, len(names) + 3)
            out.append(v)
        return tuple(out)

    def moves(pos, state):
        cells, started, used, sea, extra = state
        r, c = divmod(pos, W)
        up, left, last = cells[c], (cells[c - 1] if c else SEA0), c == W - 1
        res = []

        def put(v):
            return cells[:c] + (v,) + cells[c + 1:]

        # land: waste is a notch (land again below or right of the sea) or a closed loop (up and left are already joined)
        add = (up == SEA1) + (left < 2 and started) + (up > 2 and up == left)
        if used + add <= waste:
            if up > 2 and left > 2 and up != left:
                new = tidy([up if v == left else v for v in cells])  # two pieces of land become one
            elif up > 2:
                new = cells
            elif left > 2:
                new = put(left)
            else:
                new = tidy(put(99))  # a new piece of land
            res.append(("#", (new, not last, used + add, sea, extra)))
        if up > 2 and cells.count(up) == 1:
            return res  # water here would cut a piece of land off for good
        # sea
        if up != LAKE and left != LAKE and sea < max_sea and (started or not last):
            new = put(SEA1 if up else SEA0)
            res.append((".", (tidy(new) if up > 2 else new, started and not last, used, sea + 1, extra)))
        # lake
        if 0 < r < L - 1 and 0 < c < W - 1 and up > 1 and left > 1:
            add = (up == LAKE) + (left == LAKE)
            if used + add <= waste:
                new = put(LAKE)
                res.append(("o", (tidy(new) if up > 2 else new, True, used + add, sea, extra + add)))
        return res

    def options(pos, state):
        """the moves from here that can still be completed to an island (remembered, so shared work is done once)"""
        got = memo[pos].get(state)
        if got is None:
            if pos == W * L:
                cells, _, used, sea, extra = state
                rest = (W - 1) * (L - 1) - sea - used - extra
                got = used == waste and rest % 3 == 0 and rest // 3 in wanted_lakes and min(cells) > 0 \
                    and LAKE not in cells and len(set(v for v in cells if v > 2)) == 1
            else:
                got = [m for m in moves(pos, state) if options(pos + 1, m[1])]
            memo[pos][state] = got
        return got

    found, picture = [], [""] * (W * L)

    def walk(pos, state):
        if pos == W * L:
            found.append("/".join("".join(picture[r * W:r * W + W]) for r in range(L)))
            return
        for picture[pos], nxt in memo[pos][state]:
            walk(pos + 1, nxt)

    start = ((SEA0,) * W, False, 0, 0, 0)
    if options(0, start):
        walk(0, start)
    return found


def rebuild(upto):
    """smallest islands for 1, 2, 3, ... lakes: {lakes: (squares, fixed count, set of standard forms)}"""
    done, T, res = 0, 5, {}
    while done < upto:
        T += 1
        want = set(range(done + 1, done + 30))
        here = {}
        for waste in (0, 1):
            S = T - waste
            for W in range(3, S // 2 + 1):
                L = S - W
                room = (W - 1) * (L - 1) - 3 * (done + 1) - waste
                if room < 0:
                    continue
                for pic in islands_in_box(W, L, waste, room, want):
                    s, n = survey(pic.split("/"))
                    if s != T - 1 + 2 * n or n <= done:
                        raise SystemExit("FAIL a generated picture has the wrong size: " + pic)
                    here.setdefault(n, []).append((pic, 1 if W == L else 2))
        S = T - 2  # waste 2 or more would need a box this small; the area rule forbids it
        if any((W - 1) * (S - W - 1) >= 3 * (done + 1) + 2 for W in range(3, S // 2 + 1)):
            raise SystemExit("FAIL the area rule does not exclude waste 2")
        for n in sorted(here):
            res[n] = (T - 1 + 2 * n, sum(m for _, m in here[n]), {standard(p) for p, _ in here[n]})
            done = n
    return res


def rebuild_one(n):
    """the same for a single number of lakes n for which only boxes with W + L = T and waste 0 are possible"""
    T = TABLE[n]["squares"] + 1 - 2 * n
    if any((W - 1) * (S - W - 1) >= 3 * n for S in range(6, T) for W in range(3, S // 2 + 1)):
        return None  # a smaller box, or some waste, is not excluded by the area rule
    fixed, forms = 0, set()
    for W in range(3, T // 2 + 1):
        L = T - W
        room = (W - 1) * (L - 1) - 3 * n
        if room >= 0:
            pics = islands_in_box(W, L, 0, room, {n})
            if any(survey(p.split("/")) != (TABLE[n]["squares"], n) for p in pics):
                return None
            fixed += len(set(pics)) * (1 if W == L else 2)
            forms |= {standard(p) for p in pics}
    return fixed, forms


def nothing_smaller(n):
    """no island with n lakes has fewer squares than the table says, and none of that size sits in a smaller box (which would mean waste):
    the area rule excludes almost everything, the few boxes it leaves are searched. Returns the number of searches, or None if one was found."""
    T, searches = TABLE[n]["squares"] + 1 - 2 * n, 0
    for S in range(6, T):
        for W in range(3, S // 2 + 1):
            L = S - W
            for waste in range(T - S + 1):  # W + L + waste = T is the same size, less is smaller
                room = (W - 1) * (L - 1) - 3 * n - waste
                if room >= 0:
                    if waste > 1:
                        return None  # islands_in_box handles waste 0 and 1 only; this never happens here
                    searches += 1
                    if islands_in_box(W, L, waste, room, {n}):
                        return None
    return searches


# ---------------------------------------------------------------- a second opinion that knows nothing about lakes
def euler_count(W, L):
    """number of ALL one-piece sets of squares with bounding box exactly W x L, by (squares, lakes).
    Uses only Euler's formula: lakes = 1 + 3*squares - touching pairs - grid points touched by the land."""
    layer = {((0,) * W, 0, 0, 0, 0): {(0, 0): 1}}
    for pos in range(W * L):
        r, c = divmod(pos, W)
        nxt = {}
        for (cells, diag, top, lef, rig), counts in layer.items():
            if c == 0:
                diag = 0
            up, left = cells[c], (cells[c - 1] if c else 0)
            for fill in (0, 1):
                k = -(1 if fill or up or left or diag else 0)
                if c == W - 1:
                    k -= 1 if fill or up else 0
                new = list(cells)
                if fill:
                    k += 3 - (up > 0) - (left > 0)
                    if up and left:
                        new = [up if v == left else v for v in new]
                    new[c] = up or left or 99
                else:
                    if up and cells.count(up) == 1:
                        continue
                    new[c] = 0
                names, out = {}, []
                for v in new:
                    out.append(names.setdefault(v, len(names) + 1) if v else 0)
                key = (tuple(out), int(up > 0), top or int(fill and r == 0), lef or int(fill and c == 0),
                       rig or int(fill and c == W - 1))
                tgt = nxt.setdefault(key, {})
                for (s, e), m in counts.items():
                    q = (s + fill, e + k)
                    tgt[q] = tgt.get(q, 0) + m
        layer = nxt
    res = {}
    for (cells, _, top, lef, rig), counts in layer.items():
        if top and lef and rig and len(set(v for v in cells if v)) == 1:
            pts = sum(1 for i in range(W + 1) if (i and cells[i - 1]) or (i < W and cells[i]))
            for (s, e), m in counts.items():
                res[(s, 1 + e - pts)] = res.get((s, 1 + e - pts), 0) + m
    return res


def double(rows):
    """the doubling map: square (a,b) moves to (2a,2b), odd-odd squares become lakes, all others land"""
    m = 2 * len(rows) - 1
    return ["".join(rows[r // 2][c // 2] if r % 2 == c % 2 == 0 else "o" if r % 2 and c % 2 else "#" for c in range(m))
            for r in range(m)]


def three_corners(rows):
    """is the box a square, and is the sea inside it exactly three of its four corner squares?"""
    m = len(rows) - 1
    sea = [(r, c) for r, row in enumerate(rows) for c, ch in enumerate(row) if ch == "."]
    return len(rows[0]) == m + 1 and len(sea) == 3 and all(r in (0, m) and c in (0, m) for r, c in sea)


def hexagon_islands():
    """the bonus: islands of hexagon tiles, drawn on a slanted grid; checks pieces, tiles, lakes and that no two are alike"""
    six = ((1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1))

    def fill(start, inside):
        seen, todo = {start}, [start]
        while todo:
            q, r = todo.pop()
            for a, b in six:
                p = (q + a, r + b)
                if p not in seen and inside(p):
                    seen.add(p)
                    todo.append(p)
        return seen

    def positions(land):
        for flip in (0, 1):
            tiles = [(r, q) if flip else (q, r) for q, r in land]
            for _ in range(6):
                tiles = [(-r, q + r) for q, r in tiles]
                q0, r0 = min(q for q, _ in tiles), min(r for _, r in tiles)
                yield frozenset((q - q0, r - r0) for q, r in tiles)

    good, alone = True, None
    for row in DATA["hexagons"]["table"]:
        met = set()
        for pic in DATA["hexagons"]["islands"][str(row["lakes"])]:
            rows = pic.split("/")
            land = {(q, r) for r, line in enumerate(rows) for q, ch in enumerate(line) if ch == "#"}
            water = {(q, r) for r in range(-1, len(rows) + 1) for q in range(-1, len(rows[0]) + 1)} - land
            water -= fill((-1, -1), water.__contains__)
            lakes = 0
            while water:
                water -= fill(next(iter(water)), water.__contains__)
                lakes += 1
            same = set(positions(land))
            good = good and len(fill(next(iter(land)), land.__contains__)) == len(land) == row["hexagons"]
            good = good and lakes == row["lakes"] and not same & met
            met |= same
        good = good and len(DATA["hexagons"]["islands"][str(row["lakes"])]) == row["islands"] and len(met) == row["fixed"]
        if row["lakes"] == 7:
            alone = (row["islands"], row["hexagons"], len(met))
    return good and alone == (1, 24, 1)  # one island, 24 tiles, and all 12 turns and mirrors leave it unchanged


def hexagon_clumps():
    """all clumps of 1..7 hexagons: the smallest perimeters, and how many clumps of 7 reach theirs (used in proof_seven_hexagons.txt)"""
    six = ((1, 0), (-1, 0), (0, 1), (0, -1), (1, -1), (-1, 1))

    def corner(clump):
        q0, r0 = min(q for q, _ in clump), min(r for _, r in clump)
        return frozenset((q - q0, r - r0) for q, r in clump)

    def perimeter(clump):
        return sum((q + a, r + b) not in clump for q, r in clump for a, b in six)

    clumps, best, number = {frozenset([(0, 0)])}, [6], [1]
    for _ in range(6):
        clumps = {corner(c | {(q + a, r + b)}) for c in clumps for q, r in c for a, b in six if (q + a, r + b) not in c}
        best.append(min(map(perimeter, clumps)))
        number.append(len(clumps))
    return best, number, sum(perimeter(c) == best[-1] for c in clumps)


def main():
    sys.setrecursionlimit(5000)
    published = [1, 4, 3, 8, 1, 64, 4, 37]  # Oliveira e Silva 2015; Table 1 of Malen & Roldan 2020
    report([TABLE[n]["islands"] for n in range(1, 9)] == published and TABLE[21]["islands"] == 1,
           "table agrees with the published counts for 1..8 lakes and with the proven '1' for 21 lakes")

    ok = total = 0
    for n, pics in DATA["islands"].items():
        n = int(n)
        good = all(survey(p.split("/")) == (TABLE[n]["squares"], n) and standard(p) == p for p in pics)
        ok += good and len(set(pics)) == len(pics) == TABLE[n]["islands"]
        total += len(pics)
    report(ok == len(DATA["islands"]), f"{total} pictured islands ({ok} complete lists): right number of squares and lakes, "
           "one piece, no two alike after turning or mirroring")
    good, count = True, 0
    for n, pics in DATA["samples"].items():
        good = good and len({standard(p) for p in pics}) == len(pics) \
            and all(survey(p.split("/")) == (TABLE[int(n)]["squares"], int(n)) for p in pics)
        count += len(pics)
    report(good, f"{count} sample islands for {len(DATA['samples'])} more numbers of lakes: right squares, right lakes, all different")

    two = {}
    for W in range(3, 7):  # all boxes with W + L <= 12, enough for up to 7 lakes
        for L in range(W, 13 - W):
            for key, m in euler_count(W, L).items():
                two[key] = two.get(key, 0) + m * (1 if W == L else 2)
    good = all(two.get((TABLE[n]["squares"], n)) == TABLE[n]["fixed"] for n in range(1, 8)) and \
        not any(m and 1 <= n <= 7 and s < TABLE[n]["squares"] for (s, n), m in two.items())
    report(good, "second method (Euler's formula, no idea what a lake is): same smallest sizes and same counts for 1..7 lakes")

    built = rebuild(UPTO)
    for n in sorted(built):
        s, fixed, forms = built[n]
        good = (s, fixed, len(forms)) == (TABLE[n]["squares"], TABLE[n]["fixed"], TABLE[n]["islands"])
        if str(n) in DATA["islands"]:
            good = good and forms == set(DATA["islands"][str(n)])
        report(good, f"{n:2d} lakes: smallest islands have {s} squares; built all {fixed} placements = {len(forms)} different island"
               + ("s" if len(forms) > 1 else ""))

    for n in (26, 32, 39, 47):  # only a few squares of sea to spare, so these are quick; 47 is the second member of the new family
        if n not in built:
            got = rebuild_one(n)
            good = got is not None and (got[0], len(got[1])) == (TABLE[n]["fixed"], TABLE[n]["islands"]) \
                and got[1] == set(DATA["islands"][str(n)])
            report(good, f"{n:2d} lakes: nothing below {TABLE[n]['squares']} squares fits; built all {TABLE[n]['fixed']} placements = "
                   f"{TABLE[n]['islands']} different island" + ("s" if TABLE[n]["islands"] > 1 else ""))

    searches = [nothing_smaller(n) for n in range(1, 60)]
    report(None not in searches, f"1..59 lakes: nothing smaller than the table exists, and nothing of that size is wasteful "
           f"(area rule, plus {sum(x or 0 for x in searches)} searches of small boxes, all empty)")

    good = True
    for n, row in TABLE.items():
        fixed = free = 0
        for w, l, sea, count, mv, mh, half, diag, quarter in row["boxes"]:
            good = good and w + l == row["squares"] + 1 - 2 * n and sea == (w - 1) * (l - 1) - 3 * n
            fixed += count * (1 if w == l else 2)
            q, rem = divmod(count + mv + mh + half + 2 * diag + 2 * quarter, 8 if w == l else 4)
            good, free = good and rem == 0, free + q
        good = good and (fixed, free) == (row["fixed"], row["islands"])
    report(good, f"whole table, 1..{max(TABLE)} lakes: box counts and symmetry counts add up to the stated numbers (Burnside)")
    report([n for n in TABLE if TABLE[n]["islands"] == 1] == DATA["unique"],
           f"exactly one smallest island for these numbers of lakes and no others in the table: {DATA['unique']}")

    good = True
    for pics in (DATA["family"]["pictures"], DATA["family"]["older_family"]["pictures"]):
        good = good and all("/".join(double(a.split("/"))) == b for a, b in zip(pics, pics[1:]))
    report(good, "the pictures of both one-of-a-kind families are each the double of the one before")
    report(hexagon_islands(), f"hexagon tiles, 1..{len(DATA['hexagons']['table'])} lakes: pictured islands are right and all different; "
           "the one with 7 lakes has 24 tiles and full symmetry (that no others exist is not checked here)")

    report(hexagon_clumps() == ([6, 10, 12, 14, 16, 18, 18], [1, 3, 11, 44, 186, 814, 3652], 1),
           "hexagon clumps: smallest perimeters for 1..7 are 6 10 12 14 16 18 18, and only the flower of 7 has 18 (step 4 of the hexagon proof)")

    rows, sizes, good = DATA["family"]["seed"].split("/"), [], True
    for k in range(1, 5):  # 11, 47, 191, 767 lakes
        rows = double(rows)
        N, (s, n) = len(rows), survey(rows)
        good = good and N == 3 * 2 ** k + 1 and n == 3 * 4 ** k - 1 and s == 2 * N - 1 + 2 * n
        good = good and all((W - 1) * (S - W - 1) < 3 * n for S in range(6, 2 * N) for W in range(3, S // 2 + 1))
        sizes.append((n, s))
    report(good, f"doubling family (lakes, squares) {sizes}: real islands, and the area rule allows nothing smaller")

    seeds = [pic for pic in DATA["islands"]["26"] if three_corners(pic.split("/"))]
    rows, sizes, good = seeds[0].split("/"), [], seeds == [DATA["family"]["third_family"]["seed"]]
    good = good and DATA["family"]["third_family"]["pictures"] == ["/".join(double(rows))]
    for k in range(1, 4):  # 107, 431, 1727 lakes
        rows = double(rows)
        N, (s, n) = len(rows), survey(rows)
        good = good and N == 9 * 2 ** k + 1 and n == 27 * 4 ** k - 1 and s == 2 * N - 1 + 2 * n and three_corners(rows)
        good = good and all((W - 1) * (S - W - 1) < 3 * n for S in range(6, 2 * N) for W in range(3, S // 2 + 1))
        sizes.append((n, s))
    report(good, f"third family (lakes, squares) {sizes}: only one island with 26 lakes has its sea in three separate corners; "
           "its doubles are real islands, and the area rule allows nothing smaller")
    print("ALL CHECKS PASSED" if not BAD else f"{BAD} CHECK(S) FAILED")
    sys.exit(1 if BAD else 0)


if __name__ == "__main__":
    main()
