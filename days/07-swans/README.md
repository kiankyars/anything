# Seven swans a-swimming: islands with lakes

Every swan wants a lake of its own. Build an island from square tiles, joined edge to edge. A lake is a pocket of water that
cannot reach the open sea through edges (two lakes may touch at a corner). **How many different smallest islands have n lakes?**
Turned and mirrored copies count as one. For seven swans you need 25 squares, and there are exactly four ways (`o` = lake):

```
#####.   #####.   .####.   ######.          the only smallest island      ######.
#o#o##   #o#o##   ##o#o#   #o#o#o#          with 11 lakes, 35 squares:    #o#o#o#
##o#o#   ##o#o#   #o####   ##o####                                        ##o####
#o####   #o####   ##o#o#   #o#o#o#                                        #o#o#o#
##o#o#   .#o#o#   #o#o##   .#####.                                        ####o##
..###.   .####.   .####.                                                  #o#o#o#
                                                                          .#####.
```

## What was known
- The smallest size for every number of lakes, 7, 11, 14, 17, 19, 23, 25, 28, ... squares: Malen and Roldan,
  [Extremal topological and geometric problems for polyominoes](https://doi.org/10.37236/9086) (2020), building on
  [Kahle and Roldan](https://arxiv.org/abs/1807.10231); [OEIS A118797](https://oeis.org/A118797).
- How many there are, for 1 to 8 lakes only: 1, 4, 3, 8, 1, 64, 4, 37 (from the
  [tables of T. Oliveira e Silva](https://sweet.ua.pt/tos/animals/a44.html), 2015).
- For 1, 5, 21, 85, 341, ... lakes there is exactly one (Malen and Roldan, Theorem 9). About all other cases they write: "it remains an
  open problem to enumerate crystallized polyominoes" - their name for smallest islands with a given number of lakes.

## What is new
1. **The count for every number of lakes from 9 to @@MAX@@** (21 was known). Starting at 1 lake, new values from the ninth on:

@@TABLE@@

2. **A second endless family with exactly one winner: 11, 47, 191, 767, ... lakes** (3 x 4^k - 1). Each comes from the one before by
   doubling: move square (a,b) to (2a,2b), put a lake on every square with two odd coordinates, fill the rest with land. This is
   proved for all k, not just computed: `src/proof_second_family.txt` (one page, no prior knowledge needed).
3. Up to @@MAX@@ lakes, the smallest island is one of a kind for @@UNIQUE@@ lakes and for no other number. Whether the two families are
   the only cases for ever, I do not know.

The sequence 1, 4, 3, 8, 1, 64, 4, 37, 3, 37, 1, 38, ... is not in the OEIS as of 25 December 2026, and I found no earlier publication
of the terms after the eighth (searched the OEIS, arXiv and the web; checked the 2026 follow-up paper on hyperbolic tilings).

## How it was found
Count edges. An island of s squares with n lakes in a W x L box always has s >= W + L - 1 + 2n. The gap between the two sides counts waste:
closed loops of land, lakes bigger than one square, and notches in the coast. So only a few nearly square boxes can hold a smallest
island, and the island has almost nothing to spare. A program sweeps each box square by square and remembers only the edge of the sweep
(which land pieces are already joined, what is lake, what is sea). That counts all smallest islands exactly without listing them.
Turned and mirrored copies are removed by counting the symmetric islands separately (Burnside's lemma).

## How it was checked
- All published values come out: the sizes, the eight counts, and the proven 1 for 21 lakes.
- **Second method** (`src/euler_dp.cpp`): counts *all* one-piece sets of squares by size and lakes using only Euler's formula. It knows
  nothing about lakes, boxes with waste, or smallest islands. @@EULER@@
- **Third method** (`src/sat_sym.py`): a SAT solver finds islands one at a time until none is left. Same numbers in every box tried,
  including the symmetric ones.
- **Explicit lists**: @@LISTS@@
  Every one was flood-filled by separate code (one piece, right number of squares and lakes, no repeats).
- `verify.py` rebuilds all smallest islands with up to 26 lakes from nothing and compares them with the pictures in `data.json`.

## Reproduce
`python3 verify.py` (Python only, well under a minute). Full table: `bash src/reproduce.sh /some/empty/folder 24` (needs g++; 24 gives up
to 39 lakes in about a minute, 30 gives 64 lakes; memory and time roughly double for each step of 2).

## Honest caveats
- Counts above @@LISTMAX@@ lakes rest on one counting program (plus its agreement with the other methods wherever they reach). They are exact
  computer counts, not hand proofs.
- The rule "a lake may touch another lake at a corner" matters. If lakes must not touch, it is a different puzzle (OEIS A319879).
- The doubling step is Malen and Roldan's own "expansion". New here is the second family it unlocks and the full proof for it.
