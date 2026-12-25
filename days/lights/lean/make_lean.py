#!/usr/bin/env python3
"""Writes the data part of Lights19.lean (between BEGIN DATA and END DATA) from ../data.json.

Lean trusts nothing here: it checks every property of these numbers that the proof uses.
Python 3 standard library only. Run: python3 make_lean.py
"""
import json, os

HERE = os.path.dirname(os.path.abspath(__file__))
LEAN = os.path.join(HERE, "Lights19.lean")
DATA = os.path.join(HERE, "..", "data.json")
n, N, ROW = 19, 361, (1 << 19) - 1

board = json.load(open(DATA))["boards"]["19"]
kernel = [int(h, 16) for h in board["kernel"]]
flag = board["peel"]["flag"]
hard = int(board["hard"]["press"], 16)
k = len(kernel)


def echelon(rows, width):
    """reduced row echelon form over F2; returns (rows, pivot columns)"""
    rows, piv = rows[:], []
    for c in range(width):
        r = len(piv)
        p = next((i for i in range(r, len(rows)) if rows[i] >> c & 1), None)
        if p is None:
            continue
        rows[r], rows[p] = rows[p], rows[r]
        for i in range(len(rows)):
            if i != r and rows[i] >> c & 1:
                rows[i] ^= rows[r]
        piv.append(c)
    return rows, piv


# 1. the chain: pattern i is the sum of kernel patterns that is "on" at flag[i] and "off" at the
#    other flag vectors; group i is the set of cells pressed by pattern i and by no later pattern
inv, piv = echelon([flag[i] | 1 << (k + i) for i in range(k)], k)
assert piv == list(range(k))
patterns = []
for i in range(k):
    v = 0
    for j in range(k):
        if inv[j] >> (k + i) & 1:
            v ^= kernel[j]
    patterns.append(v)
groups, later = [], 0
for v in reversed(patterns):
    groups.append(v & ~later)
    later |= v
groups.reverse()
assert [bin(g).count("1") for g in groups] == board["peel"]["layer_sizes"]

# 2. the basis of quiet patterns, reduced in the first row, and light chasing for the free columns
basis, piv = echelon(kernel, n)
assert len(piv) == k


def chase(row):
    rows, prev = [row], 0
    for _ in range(n - 1):
        x = rows[-1]
        rows.append((x ^ x << 1 ^ x >> 1 ^ prev) & ROW)
        prev = x
    return sum(x << n * r for r, x in enumerate(rows))


chased = [(chase(1 << c), c) for c in range(n) if c not in piv]


def pairs(items):
    return "[\n" + ",\n".join("  (%s, %s)" % (hex(a), b) for a, b in items) + "]\n"


text = """/-! ## The data, written by make_lean.py from data.json

A set of cells is written as a number: cell (r, c) is bit 19 r + c. -/

/-- The chain for Theorem 1: (quiet pattern, group), in the order in which they are treated. -/
def chain : List (Nat × Nat) := """ + pairs((a, hex(g)) for a, g in zip(patterns, groups)) + """
/-- The centre, the only cell in no group. -/
def centre : Nat := 2 ^ 180

/-- The hard puzzle for Theorem 2 is the effect of these 164 presses. -/
def hardPresses : Nat :=
  """ + hex(hard) + """

/-- A basis of the quiet patterns. Each comes with a column of the first row that is pressed
in this pattern and in no other of the list. -/
def basis : List (Nat × Fin 19) := """ + pairs(zip(basis, piv)) + """
/-- Light chasing from a single press in the first row, for the columns that are left.
These patterns change lamps in the last row only. -/
def chased : List (Nat × Fin 19) := """ + pairs(chased) + "\n"

src = open(LEAN, encoding="utf-8").read()
a, b = "-- BEGIN DATA\n", "-- END DATA\n"
i, j = src.index(a) + len(a), src.index(b)
new = src[:i] + text + src[j:]
if new == src:
    print("Lights19.lean: data already up to date")
else:
    open(LEAN, "w", encoding="utf-8").write(new)
    print("Lights19.lean: data written")
