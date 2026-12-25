# Eleven pipers piping: the longest snake on a doughnut

Snake charmers are pipers, so this door is about snakes.

**The question.** Take an n × n board and glue the left edge to the right edge and the top to the bottom, like a doughnut or
a Christmas wreath. Lay a snake along the squares. It may bend, but it must never touch itself, not even side by side. How
many squares can it cover? An *open* snake has a head and a tail. A *ring* bites its own tail.

## What was known

Two tables in the On-Line Encyclopedia of Integer Sequences (OEIS), started by Pontus von Brömssen in 2022:
[A357359](https://oeis.org/A357359), open snakes for n = 3 to 9, and [A357358](https://oeis.org/A357358), rings for n = 3 to
14 (later terms by Elijah Beregovsky). Both note that about two thirds of the board can be filled.

## What is new

**1. A correction, right at eleven.** The table gives 73 for the longest ring on the 11 × 11 doughnut. It is **77**:

    .XX.XX.XX.X      Every row is the row above, moved two squares to the right.
    .X.XX.XX.XX      Follow the X's, also across the edges: each of them touches
    XX.X.XX.XX.      exactly two others, and all 77 form one single ring.
    X.XX.X.XX.X
    .XX.XX.X.XX
    XX.XX.XX.X.
    X.XX.XX.XX.
    X.X.XX.XX.X
    .XX.X.XX.XX
    XX.XX.X.XX.
    X.XX.XX.X.X

Move the rows by any other number of squares and the same 77 squares do not form a snake. Only 2 works, and its mirror image 9.

**2. A formula that works forever.** For n = 5, 8, 11, 14, … (remainder 2 when divided by 3) the longest ring has exactly
**n(2n − 1)/3** squares, and it is the only one, apart from shifting, turning and mirroring. The longest open snake has exactly
one square less.

**3. The staircase dance.** For n = 6, 9, 12, … go right, down, right, down, … for 2n − 3 moves, almost once around. Then cross to
the next staircase: either three more squares straight on, or one more square and a turn back. Repeat until all n/3 staircases
are used. Every such dance is a snake of n(2n − 1)/3 − 1 squares. For n = 6, 9, 12, 15, 18 a complete search shows that
nothing is longer and that the dances are *all* the longest snakes. Not counting shifts there are 8, 16, 32, 64, 128 of them:
one more staircase, twice as many snakes.

**4. A long snake for every board.** For n = 7, 10, 13, … there is always an open snake of 2n(n − 1)/3 − 1 squares. So now every
size from 5 on has a ready-made one, and for every n from 8 to 18 it is the longest possible. (On 7 × 7 one more square fits.)
There are ready-made long rings too.

**5. New table entries** (bold). They were not in the OEIS on 25 December 2026, and I found no earlier publication.

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| open | 5 | 8 | 14 | 21 | 28 | 39 | 50 | **59** | **76** | **91** | **103** | **125** | **144** | **159** | **186** | **209** |
| ring | 6 | 8 | 15 | 20 | 28 | 40 | 48 | 58 | **77** | 88 | 104 | 126 | **140** | **156** | **187** | **204** |

## Why nothing longer fits when n = 5, 8, 11, …

Call two touching empty squares a *wasted pair*; let W be their number. Take a ring of k squares.

1. Count the contacts between snake and empty squares twice: 3k = 2n² − W. A long snake is a snake with little waste.
2. Cut a row into runs of snake squares. A run of length L and the gap after it use L + 1 columns, plus one for each wasted pair
   in the gap. Runs of length 2 use exactly 3, but n has remainder 2. So each row has a *lone* square (a run of length 1), or its
   *extra length* (the sum of L − 2 over longer runs) plus its wasted pairs is at least 2. In every row:
   lone + ½ (extra + wasted) ≥ 1. (A row that is all snake is a ring by itself, with only n squares.)
3. Inner squares of a run already have two neighbours, so the squares above and below them are empty. Each end square turns up or
   down once. This leaves at least 2(L − 2) wasted pairs directly above and below the run. A sideways pair has only one run above
   it and one below, so: sideways waste ≥ total extra length of the rows. The same holds for columns.
4. A lone square of a row is an inner square of an upright run. So lone squares = extra length of the columns ≤ upright waste.
5. Add up the n rows: n ≤ upright waste + ½ (sideways + sideways waste) = W. So 3k ≤ 2n² − n.

**The rule in the picture reaches it.** Row i, column j is empty when (j − 2i) mod n is a multiple of 3. The snake goes right, up,
right, up, … with one extra "up" per lap. A lap climbs (n + 1)/3 rows. That number has no factor in common with n, so the snake
visits every row before it closes. The other proofs (open snakes, only one ring, all the recipes) are in `src/proofs.txt`.

## How it was checked

Every published value came out again, except the 73. Brute force over all snakes agrees for n = 3 to 6. For bigger boards two
search programs were written separately (the second first in Python, then in C++). They add one row at a time. A SAT solver, which
uses none of the ideas above, counted the longest open snakes again for n = 4 to 9, 11, 12 and 14, and found no 11 × 11 ring of 78.

* Both search programs agree on every entry for n = 3 to 12, 14, 15 and 17, and on the rings for n = 13 and 18.
* One search program so far: the open snakes for n = 13, 16, 18 and the ring for n = 16.

`python3 verify.py` (standard library, about 15 seconds of computing) re-checks every stored snake and recipe, and re-proves and
re-counts the table up to n = 12 and more with its own search. The big searches: `g++ -O3 -march=native -o snake_dp src/snake_dp.cpp`,
then `./snake_dp 11 11 1` (n, allowed waste, ring or not); the same for `src/search2.cpp`. SAT (needs
the python-sat package): `python3 src/count_sat.py 11 76`.

## Honest caveats

* Only n = 5, 8, 11, … is proved to be the maximum for every size. For the other sizes the recipes prove "at least" for every n, and
  "exactly" comes from complete searches, up to n = 18. The doubling 8, 16, 32, 64, 128 is also a search result, not a theorem.
* The two search programs share one idea (counting waste row by row), though no code.
* I do not know where the 73 came from. The ring of 77 simply shows that it is not the maximum.
