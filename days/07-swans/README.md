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
- The smallest size for every number of lakes, 7, 11, 14, 17, 19, 23, 25, 28, ... squares: Greg Malen and Érika Roldán,
  [Extremal topological and geometric problems for polyominoes](https://doi.org/10.37236/9086) (2020), building on
  [Matthew Kahle and Érika Roldán](https://arxiv.org/abs/1807.10231); [OEIS A118797](https://oeis.org/A118797).
- How many there are, for 1 to 8 lakes only: 1, 4, 3, 8, 1, 64, 4, 37 (from the
  [tables of Tomás Oliveira e Silva](https://sweet.ua.pt/tos/animals/a44.html), 2015). So the four for seven swans are not new.
- For 1, 5, 21, 85, 341, ... lakes there is exactly one (Malen and Roldán, Theorem 9). About the other cases they write: "it remains
  an open problem to enumerate crystallized polyominoes", their name for smallest islands with a given number of lakes.

## What is new
1. **The count for every number of lakes from 9 to 64** (only 21 was known):

   | lakes | number of different smallest islands |
   |---|---|
   | 9-18 | 3; 37; 1; 38; 3; 79; 7; 227; 17; 1,092 |
   | 19-28 | 99; 11; 1; 60; 6; 774; 31; 3; 1,291; 115 |
   | 29-38 | 15; 3,640; 246; 13; 14,286; 1,134; 71; 86,536; 7,954; 524 |
   | 39-48 | 28; 84,875; 6,647; 372; 39; 127,197; 8,776; 464; 1; 291,868 |
   | 49-58 | 21,059; 972; 111; 1,058,352; 78,915; 2,832; 113; 5,968,544; 554,266; 28,285 |
   | 59-64 | 891; 46,890,392; 5,319,574; 373,967; 10,817; 482 |

2. **A second endless family with exactly one winner: 11, 47, 191, 767, ... lakes** (3 x 4^k - 1). Each comes from the one before by
   doubling: count rows and columns from 0, move square (a,b) to (2a,2b), put a lake on every square with two odd coordinates, fill the
   rest with land. This is proved for all k, not just computed: `src/proof_second_family.txt` (one page, by hand).
3. Up to 64 lakes, the smallest island is one of a kind for 1, 5, 11, 21 and 47 lakes and for no other number. Further out comes at least one
   more family: **107, 431, 1,727, ... lakes** (27 x 4^k - 1). The same proof leads each of these back to a smallest island with 26 lakes that
   misses exactly three separate corners of its box. A computer count finds just one of those. (For 107 lakes a direct search of all
   possible boxes also finds exactly one island, with 251 squares.) Whether there are more families, I do not know.
4. **Bonus, seven swans on hexagon tiles:** there the smallest island with seven lakes has 24 tiles and is one of a kind, a honeycomb flower that
   looks the same from every side. A full computer search says so, and so does a proof by hand: `src/proof_seven_hexagons.txt`.

The sequence 1, 4, 3, 8, 1, 64, 4, 37, 3, 37, 1, 38, ... is not in the OEIS as of 25 December 2026, and I found no earlier publication
of the terms after the eighth, except the 1 for 21 lakes (I searched the OEIS, arXiv and the web).

## How it was found
Count edges. An island of s squares with n lakes in a W x L box always has s >= W + L - 1 + 2n. The gap between the two sides counts
waste: closed loops of land, lakes bigger than one square, notches in the coast. So only a few nearly square boxes can hold a smallest
island. A program sweeps each box square by square and remembers only the edge of the sweep (which land pieces are already joined, what
is lake, what is sea). That counts all smallest islands without listing them. Turned and mirrored copies are removed by counting the
symmetric islands separately (Burnside's lemma).

## How it was checked
All published values come out: the sizes, the eight counts, and the proven 1 for 21 lakes. Then:

| check | how it works | agrees for |
|---|---|---|
| `swan_dual.cpp` | follows the water, never the land: lakes that touch at corners, plus the sea, must form a tree | all 1-64 lakes |
| `euler_dp.cpp` | counts all shapes, wasteful ones too, with Euler's formula only | 1-21 lakes |
| `sat_sym.py` | a logic solver finds islands one at a time until none is left | 1-26 and 47 lakes; every mirror and turn count used for 1-64 lakes |
| `swan_gen.cpp`, `shape_check.cpp` | writes out every island, then flood-fills it: one piece, right numbers, no repeats | 1-51, 53-55 lakes (3,661,900 pictures: turned and mirrored copies in the same box are all drawn) |
| `verify.py` | separate Python code, builds the islands from nothing | 1-21, 26, 32, 39, 47 lakes (all of 1-26 with `verify.py 26`) |
| `second_opinion.py` | written by a second checker before reading any of the code above; follows land and water at once, straight from the rules | all 1-64 lakes: sizes, every box, every mirror and turn count |
| `second_opinion.py hex` | the same idea for hexagon tiles, added later; lists the islands | hexagon tiles, 1-9 lakes: sizes and islands |

## Reproduce
`python3 verify.py` (plain Python, about 10 seconds of computing). It also checks for 1-59 lakes that nothing smaller exists.
Everything else: `bash src/reproduce.sh /some/empty/folder 24` (needs g++ and the python-sat package; 24 means boxes up to
width + length = 24, which gives 39 lakes; 30 gives all 64). The second opinion: `python3 src/second_opinion.py` (needs g++; 1-43 lakes in
about 10 seconds of computing; with the number 15 behind it, all 64 in a few minutes; with `hex`, the hexagon table in seconds).

## Honest caveats
- The counts are exact computer counts, not hand proofs. The main programs and both proofs were written by one author in one day. A second
  checker wrote `second_opinion.py` and went through both proofs line by line. No human expert has checked any of it yet.
- The rule "two lakes may touch at a corner" matters. If lakes must not touch, it is a different puzzle (OEIS A319879).
- The doubling step is Malen and Roldán's own "expansion", and that smallest islands with 11, 47, 191, ... lakes exist, with 35, 119, 431, ...
  squares, follows from their Theorems 3 and 4. New here is that there is only one of each, with a full proof.
- Hexagon tiles: that seven lakes need 24 tiles was already noted, without proof, by Luca Petrone in OEIS A121149 (2017). I have not
  seen "exactly one" written down, but it is close to known facts about honeycombs. For 1 to 9 lakes two separate programs give
  1, 1, 1, 1, 1, 3, 1, 1, 4 different smallest islands, and brute force over all sets of up to 13 tiles agrees for 1 to 3 lakes.
  These counts match the start of OEIS A284373 (honeycomb patches with the fewest corners), so I do not call them new.
