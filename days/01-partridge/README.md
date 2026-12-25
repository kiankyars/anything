# Day 1: a partridge in a pear tree

*Take one 1x1 square, two 2x2 squares, three 3x3 squares, and so on up to n squares of size n x n. Can they fill one big
square box, with no gaps and no overlaps?* This is the Partridge Puzzle. Robert Wainwright named it after this very song.

The areas always match, because 1³ + 2³ + ... + n³ = (1 + 2 + ... + n)². Fitting them is another matter. Sizes 1 to 7 are
hopeless. With **8 sizes** it suddenly works.

Our question: what if you roll the box up first?

* **Tube.** Glue the left edge to the right edge, like paper around a tree trunk. Squares may cross the seam.
* **Ribbon.** The same, but with a half twist (a Moebius band).
* **Wreath.** Glue left to right *and* top to bottom (a doughnut shape, or the screen of a Pac-Man game).

Gluing removes walls, so the squares get more freedom. Is 8 still the smallest number?

## What was known

* A flat box needs 8 sizes (Bill Cutler, William Marshall, Michael Reid and Nob Yoshigahara). Cutler and Patrick Hamlyn
  counted 2332 solutions for n = 8, with turns and mirror images counted as one. See
  [Erich Friedman's page](https://erich-friedman.github.io/mathmagic/0802.html),
  [Partridge Numbers](https://erich-friedman.github.io/papers/partridge/partridge.html) by Hamlyn and Friedman, and
  [OEIS A381976](https://oeis.org/A381976) by Danila Potapov.
* None of the flat solutions for n = 8 or 9 is symmetric. Matthew Scroggs
  [conjectured](https://www.mscroggs.co.uk/blog/119) that none ever is, and Danila P. sketched a proof in the comments there.

## What is new

1. **Rolling does not help.** On the tube, on the twisted ribbon and on the wreath, sizes 1 to n never fit for n = 2, ..., 7.
   Since a flat solution stays a solution when you glue the edges, the smallest number is exactly **8** on all four sheets.
2. **But with 8 sizes, rolling gives brand-new solutions.** `data.json` holds one for the tube. Wherever you try to cut that
   tube open in a straight line, you slice at least 3 squares, so it can never be unrolled into a flat solution.
3. **No solution is ever symmetric**, for any n from 2 up, on the flat box, the tube or the wreath: no mirror, no turn and no
   slide leaves it looking the same. (For the flat box this is Danila P.'s result. The tube and the wreath are new.)

These facts are not in the OEIS as of 25 Dec 2026, and we found no earlier publication. Experts may know unpublished work.

## Why there is no symmetry

Look at the only 1x1. It has four sides and four corners. Every neighbour is longer than the side it touches, so on each side
some neighbour sticks out past a corner. Two neighbours cannot stick out past the same corner. Four sides, four corners: each
corner is used exactly once, and the four neighbours form a **pinwheel** around the 1x1, all turning the same way.
(At a wall there would be too few corners to go round. So the 1x1 never touches a wall.)

Any symmetry must leave the only 1x1 in its place, so slides are out. A mirror would make its pinwheel turn the other way, so
mirrors are out too, on every sheet. That leaves turns.

A half turn keeps only a few points fixed: 1 on the flat box, 2 on the tube, 4 on the wreath. There is an odd number of 1x1s,
of 3x3s, of 5x5s, ..., so at least one of each odd size has to sit exactly on a fixed point. That is impossible once there are
more odd sizes than fixed points. The few small cases left over have no solutions at all, except n = 8 on the wreath, and
there a small computer search finds none with a half turn. A quarter turn done twice is a half turn, so it is out as well.

## How it was found and checked

* `src/skyline.cpp` builds a solution upwards, always filling the narrowest gap, and remembers positions it has already solved.
* `src/corners.cpp` starts from the pinwheel around the 1x1 and always works on the corner with the fewest choices.
* `src/ribbon.cpp` does the ribbon on its unrolled double copy. `src/brute.cpp` is a naive counter with no clever ideas at all.
* Known values first: the flat box gives 0 for n = 2 to 7, as published. (The long count for n = 8 was not finished.)
* All fast programs were also tested on 16 x 16 and 18 x 18 sheets that *do* have solutions; they agree with the naive counter.
* The pinwheel shows up in every one of 1903 solutions we listed for n = 8 (flat box and tube).
* On glued sheets squares could sit at fractional positions. But a whole ring of squares can always be slid until its positions
  are whole numbers, so searching whole numbers is enough.

| n = 7 search | program | positions tried | solutions |
|---|---|---|---|
| tube | `skyline.cpp`, with memory | 2 million | 0 |
| tube | `plain_skyline.cpp`, written earlier, no memory | 38 million | 0 |
| ribbon | `corners.cpp` | 329 million | 0 |
| wreath | `corners.cpp` | 294 million | 0 |

n = 2 to 6 were done by at least two programs on every sheet. `verify.py` repeats n = 2 to 5 on all four sheets in plain Python,
n = 6 for the flat box and the tube, and the half-turn search for the wreath with n = 7 and 8.

## Reproduce

```
python3 verify.py                                                            # under a minute
g++ -O3 -march=native -DN=7 -DMODE=1 -o tube7 src/skyline.cpp && ./tube7 20  # seconds
g++ -O3 -march=native -DN=7 -DMODE=2 -DSTRONG=14 -o ribbon7 src/corners.cpp && ./ribbon7 0 1           # minutes
g++ -O3 -march=native -DN=7 -DMODE=3 -DSTRONG=14 -DROWB=6 -o wreath7 src/corners.cpp && ./wreath7 0 1  # minutes
```
(These need a processor with AVX-512. `plain_skyline.cpp` and `second.cpp` run on any computer.)

## Honest caveats

* The n = 7 results are exhaustive computer searches, not proofs a person can read. For the ribbon and the wreath, n = 7 was
  searched completely by one program only (the tube by two). A second program, `src/second.cpp`, had finished 4 of the 16
  parts of the ribbon search when this was written, all with 0 solutions, and had not yet started on the wreath.
* We say "no symmetry" for the flat box, the tube and the wreath. For the ribbon we only claim that mirror symmetry is impossible.
* The 78 x 78 picture (n = 12) on the front page is just one solution of very many. It is not a record of any kind.
