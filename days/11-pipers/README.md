# Eleven pipers piping: the longest snake on a doughnut

Snake charmers are pipers, so this door is about snakes.

**The question.** Take an n × n board and glue its left edge to its right edge and its top to its bottom, like a doughnut
or a Christmas wreath. Lay a snake along the squares. It may bend, but it must never touch itself, not even side by side.
How many squares can it cover? There are two versions: an *open* snake with a head and a tail, and a *ring*, a snake that
bites its own tail.

## What was known

Two tables in the On-Line Encyclopedia of Integer Sequences, both started by Pontus von Brömssen in 2022:
[A357359](https://oeis.org/A357359), open snakes, for n = 3 to 9, and [A357358](https://oeis.org/A357358), rings, for n = 3
to 14 (later terms by Elijah Beregovsky).

## What is new

1. **A correction, right at eleven.** The table says the longest ring on the 11 × 11 doughnut has 73 squares. It has
   **77**. You can check the picture by eye (X = snake, the edges wrap around):

       X.XX..XX.XX
       .XX.XXX.XX.
       XX.XX..XX.X
       ..XX.XXX.XX
       XXX.XX..XX.
       X..XX.XXX.X
       .XXX.XX..XX
       XX..XX.XXX.
       X.XXX.XX..X
       .XX..XX.XXX
       XX.XXX.XX..

2. **A rule that works forever.** For n = 5, 8, 11, 14, 17, … (every n that leaves remainder 2 when divided by 3) the
   longest ring has exactly **n(2n − 1)/3** squares and the longest open snake exactly one less. Proof below.
3. **New table entries.** Open snakes for n = 10, 11, 12, 13, 14, 15, 17, 18; rings for n = 15 and 17.

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 17 | 18 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| open | 5 | 8 | 14 | 21 | 28 | 39 | 50 | **59** | **76** | **91** | **103** | **125** | **144** | **186** | **209** |
| ring | 6 | 8 | 15 | 20 | 28 | 40 | 48 | 58 | **77** | 88 | 104 | 126 | **140** | **187** | |

Bold = new here. These were not in the OEIS on 25 December 2026, and I found no earlier publication.

## The rule, and why nothing longer fits (n = 5, 8, 11, …)

**It can be done.** Leave row i, column j empty when (j − 2i) mod n is 0, 3, 6, …, n − 2. Every other square then has exactly
two neighbours. Follow the snake: right, up, right, up, … with one extra "up" per lap. A lap climbs (n + 1)/3 rows, a number
with no factor in common with n, so the snake visits every row before it returns: one single ring. Cut out one square and
you have the open snake.

**It cannot be beaten.** Call two touching empty squares a *wasted pair*; let W be the number of them.

1. Count the contacts between snake and empty squares twice. A ring with k squares has 3k = 2n² − W, an open snake
   3k = 2n² − 1 − W. So a long snake is a snake with little waste.
2. Cut a row into runs of snake squares. A run of length L and the gap after it use L + 1 columns, plus one per wasted pair in
   the gap. Runs of length 2 use exactly 3, but n has remainder 2. So each row has a *lone* square (a run of length 1), or its
   *extra length* (the sum of L − 2 over the longer runs) plus its wasted pairs is at least 2. In every row, then:
   lone + ½ (extra + wasted) ≥ 1.
3. Inner squares of a run already have two neighbours, so the squares above and below them are empty; each end square turns
   up or down once. This leaves at least 2(L − 2) wasted pairs directly above and below the run. A sideways wasted pair has
   only one run above it and one below, so: sideways waste ≥ total extra length of the rows. The same holds for columns.
4. A lone square of a row is an inner square of a vertical run. So lone squares = extra length of the columns ≤ upright waste.
5. Add up all n rows: n ≤ upright waste + ½ (sideways waste + sideways waste) = W. Hence 3k ≤ 2n² − n for a ring.

For an open snake, let s ends have their neighbour beside them and u ends above or below (s + u = 2). Then steps 3 and 4 give
n ≤ W + u/2 − s/4 by rows and n ≤ W + s/2 − u/4 by columns. The average is n ≤ W + ¼, so again W ≥ n, and
k ≤ (2n² − 1 − n)/3, which rounds down to n(2n − 1)/3 − 1.

## How it was found and checked

The other sizes come from an exhaustive computer search that adds one row at a time and gives up as soon as the waste is too
large (`src/snake_dp.cpp`). It reproduces every published value except the wrong one, and it also counts: the best ring for
n = 5, 8, 11, 14, 17 is unique up to shifting, turning and mirroring.

| claim | checked by |
|---|---|
| all snakes in the table exist | listed square by square in `data.json`, tested by `verify.py` |
| n = 11 (76 and 77) are the maximum | proof above, search, separately written Python search, SAT solver |
| n = 14 are the maximum | proof above, search, Python search |
| n = 17 are the maximum | proof above, search |
| n = 10, 12 open; 10, 12, 13 ring | search, Python search |
| n = 15 open | search, Python search |
| n = 13 and 18 open, n = 15 ring | search only so far |

## Reproduce

    python3 verify.py                                       # 35 checks, about 10 seconds
    g++ -O3 -march=native -o snake_dp src/snake_dp.cpp      # then: ./snake_dp 11 11 1   (n, allowed waste, ring?)
    python3 src/snake_sat.py 11 77 0                        # needs python-sat: "no open snake with 77 squares"

## Honest caveats

* The formula is proved only for n = 5, 8, 11, …. For n = 6, 9, 12, 15, 18 the open values fit the same formula, but that is an
  observation, not a proof. For n = 10, 13 they do not fit it.
* Entries marked "search only" rest on one program (which agrees with everything that could be cross-checked).
* I do not know how the 73 came about. The ring of 77 shows that it cannot be the maximum.
