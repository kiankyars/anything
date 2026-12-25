# Day 9 - Nine ladies dancing: queens holding hands

In German and French the chess queen is simply "the lady". So here is a dance floor for ladies.

## The question
Put queens on an n x n board. A queen "holds hands" with the first queen she meets along a row, a column or a
diagonal. We want **every lady to hold exactly two hands**, so that everybody dances in rings.
The most ladies that can do this is 2n-2 (for n >= 3). On a 9 x 9 board that is 16 ladies: a "full floor".
**In how many really different ways can the full floor dance?** (Turning or flipping the board does not count.)

## What was known
- The puzzle is in Martin Gardner's *The Last Recreations* (1997, p. 282) and, before that, in Peter Hayes, *A Problem of Chess
  Queens*, J. Recreational Math. 24 (1992), as cited in the OEIS. The maximum 2n-2 is [OEIS A051755](https://oeis.org/A051755).
- The number of ways is [A051568](https://oeis.org/A051568) = [A051758](https://oeis.org/A051758). The list went up to n = 17
  (n = 12..17 were added by Jeff Sponaugle in November 2026, n = 11 by Miguel Jorge Diaz Luna in August 2026):
  4, 2, 1, 1, 5, 2, 15, 3, 37, 5, 83, 9, 177, 17, 367 for n = 3..17. No formula and no description was given there.

## What is new
1. **Two simple formulas** for the number of ways, exact for every board up to 50 x 50
   (up to 27 x 27 found by at least two different programs, beyond that by one):
   - odd n >= 5: `3 * 2^((n-3)/2) - n`
   - even n >= 8: `2^((n-8)/2) + 1`

   New terms: n = 18..25 give **33, 749, 65, 1515, 129, 3049, 257, 6119**. For n = 49 the number is already 25,165,775 (with 96 ladies).
2. **A recipe that writes down the dances**, with no searching. It works on every board from 7 x 7 up (proved by hand in `proof.md`),
   and up to n = 50 it misses nothing. Most of the dance is a row of coin flips.
3. **The ladies form one single ring.** The rules allow several small rings, but on a full floor this never happens (n = 3..50).
4. Two little theorems for every board size: on a full floor **at least half of the ladies stand on the very edge**, and at most two
   pairs of hands are held diagonally.

For the 9 x 9 board: 15 dances, and in each of them all 16 ladies hold hands in one big ring. Here is one of the 15:
```
Q . . . . . . . .
. Q Q Q . . . . Q
. . . . . . . Q .
. . . . . . . Q .
. . . . . . . Q .
Q . . . . . . . .
Q . . . . . . . .
Q . . . . . . . .
Q . . . Q Q Q Q .
```

## Why coin flips? The cube
Pick a distance x and look at the eight edge squares that are x steps away from a corner. Twelve lines (rows, columns, diagonals)
join them in pairs: the picture is exactly a **cube**, squares = corners, lines = edges. On a full floor almost every line needs
exactly one lady. So the ladies must stand on alternate corners of the cube - and there are exactly two ways to do that.
Heads or tails, once for every distance x. That is where the powers of 2 come from.
(On odd boards the cubes sit on the edge of a square that is one row and one column smaller than the board.)
Near the corners of the board (even n), or at two "side-steps" where a wall of ladies moves one square inwards (odd n), the choice
is forced or limited. Counting the possible places of the side-steps gives the "3 x ..." and the "- n".

## How it was found
- Count lines. A board has 6n-2 rows, columns and diagonals. If 2n-2 ladies hold two hands each, exactly 6n-6 lines are in use:
  **all but four**. That is so tight that a computer can fill the board with little guessing.
- `src/rings.cpp` uses only this fact and lists all solutions. Looking at the lists gave the recipe; the recipe gave the formulas.
- Then the coin flips were turned into a tool: `src/flips.cpp` sets every free coin to "heads", so it has to try few cases
  even when there are millions of dances. That is what reaches n = 50.

## How it was checked
- All known values n = 3..17 come out right, including the 296 placements for n = 11 quoted in the OEIS.
- `src/rings.cpp`: plain complete search, n = 3..25. For n = 5 and 7..25 its list was compared with the recipe, dance by dance: identical.
- `src/cpsat.py`: a general constraint solver (OR-tools) with no special theory, n = 5..18.
- `src/corners.cpp`: a different method (fills the board from the four corners inwards, level by level), n = 3..15.
- `src/rings2.cpp`: a faster complete search without the coin trick, n = 26 and 27 (4104 and 98088 placements, 513 and 12261 different).
- `src/flips.cpp`: complete search with the coin trick (proved in `proof.md`), n = 5 and 7..50: every dance it finds is in the recipe.
- `verify.py` (plain Python, under a minute) repeats the complete search from scratch up to n = 10, checks thousands of recipe
  dances (legal, all different, one ring, right number), tests the coin trick, and tries boards up to 101 x 101 with 200 ladies.

## Reproduce
```
python3 verify.py
g++ -O3 -march=native -o rings src/rings.cpp && ./rings 18          # n=18 ... inequivalent=33
g++ -O3 -march=native -o flips src/flips.cpp && ./flips 30 1 | python3 src/recog.py
g++ -O3 -march=native -o corners src/corners.cpp && ./corners 5     # n=2..13 at once
python3 src/make_data.py 50                                           # rebuilds data.json
```

## Honest caveats
- "Exact" is established by complete computer search, for n <= 50. For larger n the recipe still gives legal dances, so the
  formulas are "at least"; that nothing else exists for every n is very likely but **not** proved here.
- How sure is each number? For n <= 18 a general solver and my own searches agree. For n = 19..27 at least two of my own searches agree; they use
  different shortcuts but share some code. For n = 28..50 there is one program (`flips.cpp`); it relies on the coin trick, which is proved by hand in
  `proof.md` and tested in `verify.py`. Every count equals the hand-proved lower bound exactly.
- New means: not in the OEIS as of 25 Dec 2026, and I found no earlier publication. Gardner's and Hayes's printed texts were not at hand.
