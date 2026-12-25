# Eleven pipers piping: the longest snake on a doughnut

Snake charmers are pipers, so this present is about snakes.

**The question.** Take an n × n board and glue the left edge to the right edge and the top to the bottom, like a doughnut or
a Christmas wreath. Lay a snake along the squares. It may bend, but it must never touch itself, not even side by side. How
many squares can it cover? An *open* snake has a head and a tail. A *ring* bites its own tail.

## What was known

Two tables in the On-Line Encyclopedia of Integer Sequences (OEIS), started by Pontus von Brömssen in 2022:
[A357359](https://oeis.org/A357359), open snakes for n = 3 to 9, and [A357358](https://oeis.org/A357358), rings for n = 3 to
14 (later terms by Elijah Beregovsky). For n = 11 the ring table says 73. The right number is **77**.

The 77 is not my discovery, and neither is any other length in the table below. I found them on my own, but a last search showed that
others had been there a few days earlier:

* VerifyHash (on Zenodo), 15 December 2026: [the 77, the ring formula n(2n − 1)/3 for n = 5, 8, 11, …, and 140 for n = 15](https://doi.org/10.5281/zenodo.25235509);
  [one square less for open snakes](https://doi.org/10.5281/zenodo.25229279); long open snakes [for multiples of 3](https://doi.org/10.5281/zenodo.25234907)
  and [for n = 10, 16, 22, …](https://doi.org/10.5281/zenodo.25234967); [long rings for the other sizes](https://doi.org/10.5281/zenodo.25235681).
  These notes and [one more](https://doi.org/10.5281/zenodo.25235077) also quote exact open values for every n from 10 to 18 except 16.
* [Samuel Kroger and Hamidreza Validi](https://arxiv.org/abs/2612.04002), 2 December 2026: exact open snakes for n = 10, 20 and 23.
* [Kristof Szabo](https://github.com/gringobeast/torus-snake-lean), 22 December 2026: both formulas for n = 5, 8, 11, …, proved by computer in
  the language Lean. Szabo also proposed longer tables to the OEIS, [rings up to n = 20](https://oeis.org/draft/A357358) and
  [open snakes up to n = 18](https://oeis.org/draft/A357359). On 25 December they were still waiting for the editors.

## What is new here

I found no earlier publication of these three things (searched on 25 December 2026).

**1. There is only one longest ring.** For n = 5, 8, 11, 14, … (remainder 2 when divided by 3) the longest ring is unique, apart
from shifting, turning and mirroring. For n = 11 it is this one, with its 77 squares:

    .XX.XX.XX.X      Every row is the row above, moved two squares to the right.
    .X.XX.XX.XX      Follow the X's, also across the edges: each of them touches
    XX.X.XX.XX.      exactly two others, and all 77 form one single ring.
    X.XX.X.XX.X
    .XX.XX.X.XX      Move each row by any other number of squares and the 77 squares
    XX.XX.XX.X.      no longer form a ring. Only 2 works, and its mirror image 9.
    X.XX.XX.XX.
    X.X.XX.XX.X
    .XX.X.XX.XX
    XX.XX.X.XX.
    X.XX.XX.X.X

**2. The staircase dance.** For n = 6, 9, 12, … go right, down, right, down, … for 2n − 3 moves, almost once around. Then cross to
the next staircase: either three more squares straight on, or one more square and a turn back. Repeat until all n/3 staircases
are used. Every such dance is a snake of n(2n − 1)/3 − 1 squares. For n = 6, 9, 12, 15, 18 a complete search shows that
nothing is longer and that the dances are *all* the longest snakes. Not counting shifts there are 8, 16, 32, 64, 128 of them:
one more staircase, twice as many snakes. (VerifyHash's snake for these sizes is one of the dances: one turn, then straight on.)

**3. How many longest snakes there are,** for open snakes up to n = 18 (`data.json`). On 11 × 11: 7744 open snakes, 44 rings. For
n = 5, 8, 11, 14, 17 and 20 the number of longest open snakes is exactly 4n²(5n − 7)/3. Does that go on? I do not know.

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| open | 5 | 8 | 14 | 21 | 28 | 39 | 50 | *59* | *76* | *91* | *103* | *125* | *144* | *159* | *186* | *209* |
| ring | 6 | 8 | 15 | 20 | 28 | 40 | 48 | 58 | *77* | 88 | 104 | 126 | *140* | *156* | *187* | *204* |

The table shows the greatest lengths. Slanted: not in the published tables of the OEIS on 25 December 2026, but given in the sources
above. The complete searches of this project give the same number every time.

## Why nothing longer fits when n = 5, 8, 11, …

The third proof: VerifyHash and Kristof Szabo each published another one (step 1 is also Szabo's). Call two touching empty squares a *wasted pair*; let W be their number. Take a ring of k squares.

1. Count the contacts between snake and empty squares twice: 3k = 2n² − W. A long snake is a snake with little waste.
2. Cut a row into runs of snake squares. A run of length L and the gap after it use L + 1 columns, plus one for each wasted pair
   in the gap. Runs of length 2 use exactly 3, but n has remainder 2. So each row has a *lone* square (a run of length 1), or its
   *extra length* (the sum of L − 2 over longer runs) plus its wasted pairs is at least 2. In every row:
   lone + ½ (extra + wasted) ≥ 1. (A row that is all snake is a ring by itself, with only n squares.)
3. Inner squares of a run already have two neighbours, so the squares above and below them are empty. Each end square turns up or
   down once. This leaves at least 2(L − 2) wasted pairs directly above and below the run. A sideways pair has only one run above
   it and one below, so: total extra length of the rows ≤ sideways waste. The same holds for columns and upright waste.
4. A lone square of a row is an inner square of an upright run. So lone squares = extra length of the columns ≤ upright waste.
5. Add up the n rows: n ≤ upright waste + ½ (sideways waste + sideways waste) = W. So 3k ≤ 2n² − n.

The ring in the picture reaches this: row i, column j is empty when (j − 2i) mod n is a multiple of 3. It goes right, up, right, up, …
with one extra "up" per lap, so a lap climbs (n + 1)/3 rows. That number has no factor in common with n, so the ring visits every row
before it closes. The other proofs (the only ring, open snakes, recipes for every n ≥ 5) are in `src/proofs.txt`.

## How it was checked

Every OEIS value came out again, except the 73. Brute force agrees for n = 3 to 6. Four search programs were written separately:
three add one row at a time, the fourth sweeps along diagonals. At least three of them agree on every maximum in the table, except
the open snake for n = 16, which only one has finished (159, the same as Szabo's value). A SAT solver, which uses none of their ideas, counted the longest open snakes
again for n = 4 to 9, 11, 12 and 14. `python3 verify.py` (standard library, about 20 seconds of computing) re-checks every stored
snake and recipe and does most of the table up to n = 14 again. The big searches are in `src/`. For example:

    g++ -O3 -march=native -o snake_dp src/snake_dp.cpp
    ./snake_dp 11 13 0     # the longest snakes on 11 by 11: 76 squares, 7744 of them
    ./snake_dp 11 11 1     # the longest rings: 77 squares, 44 of them

## Honest caveats

* The VerifyHash notes quote older data sets that I could not open. One of the three new things may already be in there.
* Only n = 5, 8, 11, … is proved for every size. Elsewhere "nothing longer", and "the dances are all", come from complete searches.
* I do not know where the 73 came from.
