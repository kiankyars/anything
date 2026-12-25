# The lights on the tree: the hardest Lights Out puzzles

**In one sentence:** the encyclopedia of integer sequences says the hardest 19 x 19 Lights Out
puzzle needs 197 presses, but that is impossible: every solvable 19 x 19 puzzle can be solved in
at most 174 presses, and we found one that really needs 164.

## The question
In Lights Out, pressing a lamp toggles it and its neighbours above, below, left and right.
On an n x n board some patterns of lit lamps can be switched off completely and some cannot.
A perfect player uses the fewest possible presses, and a(n) is the largest number of presses
a perfect player ever needs for a solvable n x n pattern: OEIS [A353071](https://oeis.org/A353071).

## What was known
- William Boyles, [Most Clicks Problem in Lights Out](https://arxiv.org/abs/2201.03452) (2022),
  posed the problem. When every pattern is solvable (nullity 0), a(n) = n^2. He also solved the
  boards of nullity 2 (5 x 5: 15, 17 x 17: 199, and 26k^2 - 12k + 1 for n = 6k - 1).
- A353071 lists a(1..22) (by Boyles), says 239 <= a(23) <= 305, and records conjectured formulas
  for boards of nullity 4, 6, 8 and 10. The nullity is the dimension of the space of "quiet
  patterns" (press sets that change nothing), OEIS [A159257](https://oeis.org/A159257).

## What is new
1. **a(19) = 197 is wrong.** The 19 x 19 board has nullity 16, so every solvable puzzle has
   2^16 = 65536 solutions. Only the centre cell is pressed the same way in all of them; each other
   cell is pressed in exactly half of them. So the solutions average at most 360/2 + 1 = 181
   presses, and the best one uses at most 181. A sharper argument (peeling, below) gives **a(19) <= 174**.
   We found a puzzle (178 lamps lit) whose best solution needs **164** presses; all 65536
   solutions were checked. So **164 <= a(19) <= 174**. (197 is what the conjectured nullity-8
   formula 60k^2 - 20k - 3 gives at k = 2, but nullity 8 does not apply here.)
2. **a(23): 261 <= a(23) <= 265** (was 239 <= a(23) <= 305).
3. **New exact terms:** a(24) = 375, a(34) = 763, a(35) = 721, and a(41) = 1191 (that one is
   covered by Boyles' theorem). a(29) is 443 or 444. Also 521 <= a(33) <= 538, and upper
   bounds a(30) <= 441, a(32) <= 503, a(39) <= 746. The other n <= 41 have nullity 0, so a(n) = n^2.
4. **Boyles' conjectured formulas, proved for the board sizes they name:**
   if n = 5k - 1 has nullity 4, then a(n) = 17k^2 - 10k; and
   if n = 12k - 1 has nullity 6, then a(n) = 88k^2 - 24k + 1.
   If n = 10k - 1 or 17k - 1 has nullity 8, or n = 30k - 1 has nullity 10, the conjectured formula
   is proved to be a lower bound, and the true value is at most 1 more.
   (Whether these nullities can occur at other sizes is still open.)

## How it was found
- The solutions of a puzzle are one solution plus any quiet pattern. So a(n) is the
  *covering radius* of the code K of quiet patterns: the farthest any press set can be from K.
- Give each cell its "type": the list of quiet patterns (from a fixed basis) that press it.
  Cells of the same type always move together, so only the number of pressed cells of each type
  matters.
- **Lower bounds (hard puzzles):** a tabu search over press sets. Each candidate is scored by the
  fewest presses over all 2^k solutions at once, using a fast update of all 2^k distances
  (`src/ls2.cpp`). Any press set x gives the puzzle "the lamps lit by x", and checking all its
  2^k solutions certifies a lower bound.
- **Upper bounds:** split lemma: for any set S of cells, the covering radius of K is at most
  (covering radius of K seen on S) + (covering radius of the quiet patterns that are off on S,
  seen on the other cells). Proof: first fix the cells of S with some quiet pattern, then fix the
  rest with quiet patterns that do not disturb S. "Peeling" applies this to the cells of one
  type class at a time along a chain of subspaces. A class of M cells costs floor(M/2), so
  a(n) <= z + (sum of floor(M_i/2)), where z counts cells that no quiet pattern touches.
  The best chain for 19 x 19 gives 174 (`src/peel.py`). For 23 x 23, splitting off a 14-cell
  block first and solving it exactly by brute force, then peeling the rest, gives 265
  (`src/hybrid.py`).
- **Proof of the formulas:** by Boyles' tiling theorem, the quiet patterns of these boards are
  copies of the 4 x 4 (11 x 11, 9 x 9, 16 x 16, 29 x 29) ones, reflected into k x k blocks. So
  the type counts are k^2 times those of the small board, and k is odd (an even k would force a
  larger nullity). For nullity 6 every type count is even: press half of every type and every
  untouched cell, and every solution has exactly the average size, so averaging is exact. The
  same one-line argument re-proves Boyles' nullity-2 theorem. Otherwise, peeling along the small
  board's chain gives the upper bound, and the small board's hardest pattern, transplanted type
  by type, gives the lower bound. These agree for nullity 4 and differ by 1 for nullity 8 and 10.

## How it was checked
- `verify.py` (standard library, a few seconds) recomputes every kernel by Gaussian elimination.
  It walks through all 2^k solutions of every stored hard puzzle, recomputes every peeling bound
  from the stored chain, re-solves the 14-cell block of the 23 x 23 bound by brute force, checks
  the table against the OEIS values, and tests the split lemma on 300 random small codes.
- It also confirms that one tempting shortcut is false: "two identical columns add exactly 1 to
  a covering radius" fails for the [7,4] Hamming code (it adds 2). Nothing here relies on it.

## Reproduce
    python3 verify.py                                     # checks everything in data.json
    cd src; for n in 4 5 9 11 14 16 17 19 23 24 29 30 32 33 34 35 39 41 44 49 50; do python3 export.py $n; done
    g++ -O3 -march=native -o ls2 ls2.cpp; ./ls2 types19.txt 540 7 12 > run19.txt
    python3 certify.py 19 run19.txt; python3 peel.py 300 19
    python3 hybrid.py 23 300 16 5; python3 make_data.py  # hybrid.py uses OR-tools for speed

## Honest caveats
- a(19) and a(23) are **not** settled: the truth may be anywhere in [164, 174] and [261, 265].
  The lower bounds come from a heuristic search. Each one is a checked example, but harder puzzles
  may exist. The upper bounds are proofs.
- Our own tools give 37..38 for 9 x 9 and 124..125 for 16 x 16. The exact values 37 and 124
  are Boyles' and fit both ranges; we did not re-prove them. Peeling cannot close these gaps:
  the parity of the type counts caps the number of odd layers (at 6 for these boards).
- Novelty: not in the OEIS as of 25 Dec 2026, and I found no earlier publication (OEIS, arXiv, web).
