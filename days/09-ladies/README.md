# Day 9 - Nine ladies dancing: queens holding hands

In German and French the chess queen is simply "the lady". So here is a dance floor for ladies.

## The question
Put queens on an n x n board. A queen "holds hands" with the first queen she meets along a row, a column or a
diagonal. We want **every lady to hold exactly two hands**, so that everybody dances in rings.
The most ladies that can do this is 2n-2 (for n >= 3). On a 9 x 9 board that is 16 ladies.
**In how many really different ways can the full floor dance?** (Turning or flipping the board does not count.)

## What was known
- The puzzle is in Martin Gardner's *The Last Recreations* (1997, p. 282) and goes back to Peter Hayes, *A Problem of Chess
  Queens*, J. Recreational Math. 24 (1992). The maximum 2n-2 is [OEIS A051755](https://oeis.org/A051755).
- The number of ways is [A051568](https://oeis.org/A051568) = [A051758](https://oeis.org/A051758). The list went up to n = 17
  (n = 12..17 were added by Jeff Sponaugle in November 2026, n = 11 by Miguel Jorge Diaz Luna in August 2026):
  4, 2, 1, 1, 5, 2, 15, 3, 37, 5, 83, 9, 177, 17, 367 for n = 3..17. No formula and no description was given there.

## What is new
1. **The numbers follow two simple formulas** (checked by complete search for every n up to 25):
   - odd n >= 5: `3 * 2^((n-3)/2) - n`
   - even n >= 8: `2^((n-8)/2) + 1`

   New terms: n = 18..25 give **33, 749, 65, 1515, 129, 3049, 257, 6119**.
2. **A recipe that writes down every arrangement**, with no searching. Most of the dance is a row of coin flips.
3. **The ladies always form one single ring.** The puzzle allows several small rings, but with a full floor it never happens
   (n = 4..25).

For the 9 x 9 board: 15 dances, and in each of them all 16 ladies hold hands in one big ring.

## Why coin flips? The cube
Pick a distance x and look at the eight border squares that are x steps away from a corner. Twelve lines (rows, columns, diagonals)
join them in pairs: the picture is exactly a **cube**, squares = corners, lines = edges. On a full floor almost every line needs
exactly one lady. So the ladies must stand on alternate corners of the cube - and there are exactly two ways to do that.
Heads or tails, once for every distance x. That is where the powers of 2 come from.
Near the corners of the board (even n), or at two "side-steps" where a wall of ladies moves one square inwards (odd n), the choice
is forced or limited. Counting the possible places of the side-steps gives the "3 x ..." and the "- n".

## How it was found
- Count lines. A board has 6n-2 rows, columns and diagonals. If 2n-2 ladies hold two hands each, exactly 6n-6 lines are in use:
  **all but four**. That is so tight that a computer can fill the board with almost no guessing.
- `src/rings.cpp` uses only this fact and lists all solutions (n = 25: about a minute).
- Looking at the lists gave the recipe; the recipe gave the formula.

## How it was checked
- All known values n = 3..17 come out right, including the 296 placements for n = 11 quoted in the OEIS.
- `src/rings.cpp`: complete search, n = 3..25.
- `src/corners.cpp`: a different method (fills the board from the four corners inwards, level by level), n = 3..15.
- `src/cpsat.py`: a general constraint solver with no special theory, n = 5..12.
- For n = 5..19 the complete list was compared with the recipe, arrangement by arrangement: identical.
- `verify.py` (plain Python, under a minute) repeats the complete search from scratch up to n = 10 and checks thousands of recipe
  dances up to n = 26: legal, all different, one ring, right number.

## Reproduce
```
python3 verify.py
g++ -O3 -march=native -o rings src/rings.cpp && ./rings 18        # n=18 ... inequivalent=33
g++ -O3 -march=native -o corners src/corners.cpp && ./corners 5   # n=2..13 at once
python3 src/make_data.py                                          # rebuilds data.json
```

## Honest caveats
- "Exactly" is established by complete computer search for n <= 25. For larger n the recipe still gives legal dances, so the formulas are at
  least lower bounds; that nothing else exists for every n is **not** proved here.
- New means: not in the OEIS as of 25 Dec 2026, and I found no earlier publication. Gardner's and Hayes's printed texts were not at hand.
