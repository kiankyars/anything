# OEIS draft - NOT submitted

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

This is a draft only. Nothing has been sent to the OEIS. No match for these terms on oeis.org on 25 Dec 2026.

## New sequence 1: different islands

NAME: Number of free polyominoes with n holes and the minimum possible number of cells, A118797(n).

DATA (first 55 terms): 1, 4, 3, 8, 1, 64, 4, 37, 3, 37, 1, 38, 3, 79, 7, 227, 17, 1092, 99, 11, 1, 60, 6, 774, 31, 3, 1291, 115, 15, 3640, 246, 13, 14286, 1134, 71, 86536, 7954, 524, 28, 84875, 6647, 372, 39, 127197, 8776, 464, 1, 291868, 21059, 972, 111, 1058352, 78915, 2832, 113

OFFSET: 1,2

COMMENTS:
- Holes are edge-connected finite pockets of empty cells; two holes may touch at a corner. Malen and Roldan call these polyominoes crystallized.
- a(n) = 1 for n = (4^k-1)/3 (Malen and Roldan, Theorem 9), for n = 3*4^k-1 (A198693, k >= 1) and for n = 27*4^k-1 (107, 431, 1727, ..., k >= 1). For n <= 64 there are no other n with a(n) = 1.
- If a polyomino with n holes has m cells and a W X L bounding box then m >= W + L - 1 + 2*n.

LINKS:
- Greg Malen and Erika Roldan, Extremal topological and geometric problems for polyominoes, Electronic J. Combin. 27(2) (2020), P2.56. https://doi.org/10.37236/9086 (terms 1 to 8)
- Tomas Oliveira e Silva, Animal enumerations on the {4,4} Euclidean tiling. https://sweet.ua.pt/tos/animals/a44.html (terms 1 to 8)

EXAMPLE: The a(7) = 4 polyominoes with 7 holes (o) and A118797(7) = 25 cells:
  #####.   #####.   .####.   ######.
  #o#o##   #o#o##   ##o#o#   #o#o#o#
  ##o#o#   ##o#o#   #o####   ##o####
  #o####   #o####   ##o#o#   #o#o#o#
  ##o#o#   .#o#o#   #o#o##   .#####.
  ..###.   .####.   .####.
The a(11) = 1 polyomino with 11 holes and A118797(11) = 35 cells:
  ######.
  #o#o#o#
  ##o####
  #o#o#o#
  ####o##
  #o#o#o#
  .#####.

CROSSREFS: Cf. A118797, A057418, A089454, A198693.

KEYWORD: nonn,hard

AUTHOR: _Your Name_, Dec 25 2026

## New sequence 2: positions counted (turned and mirrored copies are different)

NAME: Number of fixed polyominoes with n holes and the minimum possible number of cells, A118797(n).

DATA (first 48 terms): 4, 20, 24, 49, 4, 480, 28, 284, 24, 264, 4, 292, 24, 600, 48, 1788, 136, 8634, 776, 73, 4, 480, 48, 6192, 248, 24, 10328, 908, 120, 29016, 1960, 100, 114288, 8996, 568, 691948, 63592, 4112, 208, 678348, 53176, 2964, 312, 1017372, 70188, 3672, 4, 2333472

OFFSET: 1,1

AUTHOR: _Your Name_, Dec 25 2026

## All 64 terms of both, for a b-file (n, free, fixed)

    1 1 4
    2 4 20
    3 3 24
    4 8 49
    5 1 4
    6 64 480
    7 4 28
    8 37 284
    9 3 24
    10 37 264
    11 1 4
    12 38 292
    13 3 24
    14 79 600
    15 7 48
    16 227 1788
    17 17 136
    18 1092 8634
    19 99 776
    20 11 73
    21 1 4
    22 60 480
    23 6 48
    24 774 6192
    25 31 248
    26 3 24
    27 1291 10328
    28 115 908
    29 15 120
    30 3640 29016
    31 246 1960
    32 13 100
    33 14286 114288
    34 1134 8996
    35 71 568
    36 86536 691948
    37 7954 63592
    38 524 4112
    39 28 208
    40 84875 678348
    41 6647 53176
    42 372 2964
    43 39 312
    44 127197 1017372
    45 8776 70188
    46 464 3672
    47 1 4
    48 291868 2333472
    49 21059 168472
    50 972 7740
    51 111 888
    52 1058352 8466164
    53 78915 631280
    54 2832 22528
    55 113 888
    56 5968544 47741324
    57 554266 4434128
    58 28285 225740
    59 891 7128
    60 46890392 375119896
    61 5319574 42556344
    62 373967 2991240
    63 10817 86520
    64 482 3848
