# Day 1: a partridge in a pear tree

*Take one 1x1 square, two 2x2 squares, three 3x3 squares, and so on up to n squares of size n x n. Can they fill one big
square box, with no gaps and no overlaps?* This is the Partridge Puzzle. Robert Wainwright named it after this very song.

The areas always match, because 1³ + 2³ + ... + n³ = (1 + 2 + ... + n)². Fitting them is another matter. With 2 to 7 sizes it
is hopeless. With **8 sizes** it suddenly works. Our question: what if you roll the box up first?

* **Tube.** Glue the left edge to the right edge, like paper around a tree trunk. Squares may cross the seam.
* **Ribbon.** The same, but with a half twist (a Moebius band).
* **Wreath.** Glue left to right *and* top to bottom (a doughnut shape: whatever leaves on one side comes back on the other).

Gluing removes walls, so the squares get more freedom. Is 8 still the smallest number?

## What was known

* A flat box needs 8 sizes (Bill Cutler, William Marshall, Michael Reid and Nob Yoshigahara). Cutler and Patrick Hamlyn
  counted 2332 solutions for n = 8, with turns and mirror images counted as one. See
  [Erich Friedman's page](https://erich-friedman.github.io/mathmagic/0802.html),
  [Partridge Numbers](https://erich-friedman.github.io/papers/partridge/partridge.html) by Hamlyn and Friedman, and
  [OEIS A381976](https://oeis.org/A381976) by Danila Potapov.
* No flat solution is symmetric. Danila Potapov [gave the reasons](https://habr.com/ru/articles/889410/comments/#comment_28034910)
  for turns and for mirrors in March 2025 (in Russian). Matthew Scroggs [conjectured](https://www.mscroggs.co.uk/blog/119) the same
  in September 2025, and Potapov answered in the comments there.
* Rolled sheets are an old playground, with other sets of squares. If all squares have different sizes, a tube or a wreath needs at
  least nine, and a twisted ribbon only two (S. J. Chapman, [Duke Math. J. 72](https://doi.org/10.1215/S0012-7094-93-07217-1), 1993, as
  quoted in its review). And Patrick Hamlyn put a cousin of the partridge puzzle, with bent pieces of three squares, on a twisted ribbon
  [in 2007](https://erich-friedman.github.io/mathmagic/0607.html).

## What is new

1. **Rolling does not help.** On the tube, on the twisted ribbon and on the wreath, sizes 1 to n never fit for n = 2, ..., 7.
   Since a flat solution stays a solution when you glue the edges, the smallest number is exactly **8** on all four sheets.
2. **But with 8 sizes, rolling gives brand-new solutions.** `data.json` holds one for the tube. Wherever you cut that tube open,
   straight from end to end, you slice at least 3 squares. Its bottom ring can be turned by itself, but above that ring every
   cut still slices at least 2. So it can never be unrolled into a flat solution. Two more solutions are for the wreath: cut it
   open anywhere, straight along or straight across, and you slice at least one square.
3. **No solution is ever symmetric**, for any n from 2 up, on any of the four sheets: no mirror, no turn and no slide leaves it
   looking the same. (For the flat box this was known, see above. The rolled sheets are new. On the ribbon we need all squares at
   whole-number positions, see below.)

These facts are not in the OEIS as of 25 Dec 2026, and we found no earlier publication. Experts may know unpublished work.

## A taste of the proof: why 4 sizes fail

Four sizes need a 10 x 10 sheet. Each column is 10 long, so it crosses at least 3 squares. A square of size k is crossed by k
columns, so the 10 columns together cross 1 + 4 + 9 + 16 = 30 squares. That is exactly 3 for each. But the column with the 1x1
would need 9 more from just 2 squares of size 4 or less. Impossible, on all four sheets. For 7 sizes the same counting leaves two
cases: some column crosses exactly four squares, all 7x7, or every column crosses exactly five. A computer has to do the rest.

## Why there is no symmetry

Look at the only 1x1. It has four sides and four corners. Every neighbour is longer than the side it touches, so on each side
some neighbour sticks out past a corner. Two neighbours cannot stick out past the same corner. Four sides, four corners: each
corner is used exactly once, and the four neighbours form a **pinwheel** around the 1x1, all turning the same way.
(At a wall there would be too few corners to go round. So the 1x1 never touches a wall.)

Any symmetry must leave the only 1x1 in its place, so slides are out. If the 1x1 were mirrored, its pinwheel would turn the
other way, so that is out too. (One full lap of the ribbon brings you back upside down: that is a mirror.) Only turns are left.

**Half turns** keep only a few points fixed: 1 on the flat box, 2 on the tube, 4 on the wreath. There is an odd number of 1x1s, of
3x3s, of 5x5s, ..., so at least one of each odd size has to sit exactly on a fixed point. That is impossible once there are more
odd sizes than fixed points. The few small cases left over have no solutions at all, except n = 8 on the wreath, and there a
small computer search finds none with a half turn. A quarter turn done twice is a half turn, so it is out as well.

**The ribbon** has a surprise. Mirror it across a line, and one lonely point on its far side stays fixed, too. Around that point
the mirror acts like a half turn, so the 1x1 could sit there. (`verify.py` shows this on a 12 x 5 ribbon.) But there is an odd
number of 3x3s, and a mirror swaps squares in pairs, so one 3x3 must stay in place as well, centred on the mirror line.
From the middle of this 3x3 to the middle of the 1x1 it is half a lap, T/2. For squares at whole-number positions that is a whole
number, so T is even. But the lonely point is also T/2 above the edge, and the middle of a 1x1 is always at some whole number plus
a half. So T is odd. Both cannot be true.

## How it was found and checked

| n = 7 | complete searches (positions tried), all with 0 solutions |
|---|---|
| tube | `skyline.cpp` (2 million), `plain_skyline.cpp` (38 million), `columns.cpp` (61 million) |
| ribbon | `corners.cpp` (329 million), `second.cpp` (1535 million), `columns.cpp` (59 million) |
| wreath | `corners.cpp` (294 million), `second.cpp` (1521 million), `columns.cpp` (194 million) |

* The skyline programs build upwards and always fill the narrowest gap. `corners.cpp` and `second.cpp` start from the pinwheel and
  always work on the corner with the fewest choices. `columns.cpp` uses the column counting above. Its method was worked
  out as a cross-check from the rules alone, before looking at the other programs. For n = 2 to 6, too, at least two programs per
  sheet all found 0.
* Known values: the flat box gives 0 for n = 2 to 7 and 18656 = 8 x 2332 for n = 8, exactly as published.
* `skyline.cpp`, `ribbon.cpp`, `corners.cpp`, `second.cpp` and `columns.cpp` were also tested on small sheets that *do* have
  solutions. There they agree with naive counters like `brute.cpp`.
* On glued sheets squares could sit at fractional positions. But a whole ring of squares can always be slid until its positions
  are whole numbers, so searching whole numbers is enough. (For half turns, slide opposite rings by opposite amounts.)
* On the wreath all squares could even lean at the same angle. That needs a right triangle with whole sides and long side T, so
  up to n = 8 only n = 4 and n = 5 are possible at all, and `verify.py` finds nothing there.
* The web page of this present has one more program. It repeats the complete search for wreaths with 2 to 7 sizes on your phone, and
  for ribbons with 2 to 5 sizes.

## Reproduce

```
python3 verify.py                                           # about 20 seconds; repeats n = 2 to 5 on all sheets, not n = 7
g++ -O3 -march=native -o columns src/columns.cpp
./columns 7 tube ; ./columns 7 ribbon ; ./columns 7 wreath  # about a minute each, or less
```
The first lines of each file in `src/` say how to run it. `columns.cpp`, `second.cpp`, `plain_skyline.cpp`, `bits.cpp`
and `brute.cpp` run on any computer. The others need a processor with AVX-512.

## Honest caveats

* The n = 7 results, and n = 8 with a half turn on the wreath, are exhaustive computer searches, not proofs a person can read.
* A ring of squares on the ribbon could also be shifted by half a unit. Then the argument above fails, and a mirror-symmetric
  solution is not ruled out for n = 9, 10, 13, 14, ... (where T is odd). We leave that case open.
* The 78 x 78 picture (n = 12) on the front page is just one solution of very many. It is not a record of any kind.
