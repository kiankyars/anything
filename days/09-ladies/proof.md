# The proofs

What is proved here for **every** board size: the maximum 2n-2, two facts about all full dances, that the recipe always works
(so the formulas, first guessed in a [data set of October 2026](https://doi.org/10.5281/zenodo.23323364) that also proves one odd family,
are lower bounds for every n), and the "flip lemma" that makes complete searches on big boards possible.
That the recipe misses nothing is proved in [complete.md](complete.md), with the help of a computer. For n <= 50 it was also checked by complete search, by two
programs that rest on different lemmas (sections 5 and 6).

**Notation.** m = n-1. Squares are (r, c) with 0 <= r, c <= m, row 0 on top. The lines are the rows, the columns, the *sum* diagonals
r+c = 0..2m and the *difference* diagonals r-c = -m..m: 6n-2 lines. A line with t >= 1 queens has exactly t-1 handholds on it.
A *dance* is a set of queens with exactly two hands each; it is *full* if it has 2n-2 queens.

## 1. Counting lines
**Lemma 1.** N queens with two hands each occupy exactly 3N lines.
*Proof.* There are 4N pairs (queen, line through her) and N handholds, so 4N - (occupied lines) = N. []

**Theorem 1.** For n >= 3 a dance has at most 2n-2 queens. In a full dance exactly four lines are empty.
*Proof.* 3N <= 6n-2 gives N <= 2n-1. If N = 2n-1, just one line is empty. Every corner square is a (one-square) diagonal, so three
corners are occupied, say (0,0), (0,m), (m,0). Queen (0,m) has a hand in her row and one on the long diagonal towards (m,0), so nobody
else is in column m; in the same way nobody else is in row m. Then the sum diagonals 2m and 2m-1 are both empty, a contradiction.
For N = 2n-2, 3N = 6n-6 lines are occupied. The bound is reached: n = 3, 4, 6 in data.json, all other n >= 5 in section 3. []

**Theorem 2.** In every full dance (n >= 3) at most two handholds are diagonal, and the distances of all queens to the edge add up to at
most n-1. So at least half of the ladies stand on the very edge of the board.
*Proof.* Give a diagonal the *level* min(s, 2m-s) or m-|d|: corners have level 0, the two long diagonals level m. If a square is a steps
away from the nearest edge, its two diagonals have levels adding up to m+2a (in the top left quarter: r+c and m-|r-c|, sum m+2min(r,c)).
There are 4m+2 diagonals; their levels add up to 2m^2. Let e <= 4 of them be empty. The 2m queens give 4m (queen, diagonal) pairs, so the
handholds on diagonals number 4m - (4m+2-e) = e-2 <= 2. Add up levels over all queens, with D = sum of the distances a:
2m^2 + 2D = 2m^2 - (levels of the empty diagonals) + (levels of the at most two surplus pairs) <= 2m^2 + 2m. So D <= m. []

## 2. Why coin flips: the cube
Take 1 <= x < m/2 and the 8 edge squares T_x=(0,x), T'_x=(0,m-x), B_x=(m,x), B'_x=(m,m-x), L_x=(x,0), L'_x=(m-x,0), R_x=(x,m), R'_x=(m-x,m).
The 12 lines: rows x, m-x; columns x, m-x; sums x, m-x, m+x, 2m-x; differences x, -x, m-x, x-m, each contain exactly two of them, and each
square is on three. This is the graph of a cube. If each of these lines is to hold exactly one lady and she stands on one of these squares, the ladies
form one of the two colour classes {T_x, R_x, B'_x, L'_x} or {T'_x, R'_x, B_x, L_x}: heads or tails.

## 3. The recipe
"Double: s = 5 at P, Q" means: the only queens on that line are P and Q. All lines not mentioned hold exactly one queen.

### 3a. Even n >= 8, main family: 2^((n-8)/2) dances
A = {2, m-3} plus one number of each pair {j, m-j}, 4 <= j <= (m-1)/2. So A and m-A = {m-a} split {2, ..., m-2}.
Queens: (0,a), (a,m), (m,m-a), (m-a,0) for a in A, and (m,0), (m,m), (0,1), (1,0), (m-1,0), (2,m-1).
- Row 0: columns 1 and A. Row m: 0, m-A, m. Row 2: m-1, m. Every other row has one queen. Column 0: rows 1, m-A, m-1, m. Column m: A, m.
  Every other column has one queen.
- Sums: a, m-a give 2..m-2; m+a, 2m-a give m+2..2m-2; then m, 2m, m-1, m+1 and 1 twice. Empty: 0, 2m-1. Double: 1 at (0,1), (1,0).
- Differences: -a, a-m give -(m-2)..-2; a, m-a give 2..m-2; then m, 0, -1, 1, m-1 and -(m-3) again. Empty: -m, -(m-1).
  Double: -(m-3) at (0,m-3), (2,m-1).

The ring: (1,0), down column 0, (m,0), along row m, (m,m), up column m, (2,m), (2,m-1), (0,m-3), back along row 0, (0,1), (1,0).

### 3b. Even n >= 8, one extra dance
(0,0), (0,1), (0,3); (1,j) for j = 4,6,..,m-3; (1,m); (i,0) for i = 2,4,..,m-1; (i,m) for i = 3,5,..,m-2; (m-2,2); (m-1,j) for j = 5,7,..,m-2; (m,2), (m,m-1).
- Rows with more than one queen: 0, 1, m-2, m-1, m. Columns: 0, 2, m. No row or column is empty.
- Sums 0..2m-1 occur once each. Empty: 2m. Differences: empty m, -m, -(m-2); double -3 at (0,3), (1,4) and 1 at (m-1,m-2), (m,m-1).

The ring: (0,0), (0,1), (0,3), (1,4), along row 1, (1,m), down column m, (m-2,m), (m-2,2), (m,2), (m,m-1), (m-1,m-2), back along row m-1, (m-1,0),
up column 0, (0,0).

### 3c. Odd n >= 5: 3*2^((n-3)/2) - n dances
Write m = 2k+2. The pairs {j, m-1-j}, 1 <= j <= k, split {1, ..., m-2}. Choose 1 <= p <= q <= k and a set A with one number of each pair that
contains 1, ..., q (so k-q free coin flips). A' = {m-1-a} is the other half of {1, ..., m-2}.

**Type I (steps on the top and on the right wall), p <= q.** (0,0), (1,m), (m,0), (m,m-1), and for each a in A:
top (0,a) if a < p, else (1,a); right (a+1,m) if a < q, else (a+1,m-1); left (m-a,0); bottom (m,m-1-a).
- Row 0: 0..p-1. Row 1: the a >= p, and m. Row m: 0, A', m-1. Row i (2..m-1): one queen, right if i-1 is in A, left if i-1 is in A'.
  Column 0: 0, m-A, m. Column m: 1..q. Column m-1: a+1 for a >= q, and m. Column j (1..m-2): one queen, top if j is in A, bottom if not.
- Sums: empty p, 2m; double m+q at (q,m), (q+1,m-1). Differences: empty -m, -(m-1-q); double -(p-1) at (0,p-1), (1,p).

The ring: (0,0), along row 0, (0,p-1), (1,p), along row 1, (1,m), down column m, (q,m), (q+1,m-1), down column m-1, (m,m-1), back along row m, (m,0), up column 0.

**Type II (steps on the top and on the left wall), p < q.** (0,1), ..., (0,p), (1,m), (m,0), (m,m), (1,a+1) for the a >= p, and for each a in A:
right (a+1,m); left (m-a,0) if a < q, else (m-a,1); bottom (m,m-a).
- Row 0: 1..p. Row 1: a+1 for a >= p, and m. Row m: 0, m-A, m. Row i (2..m-1): one queen. Column 0: m-q+1..m. Column 1: 0 and m-a for a >= q.
  Column m: 1, A+1, m. Column j (2..m-1): one queen.
- Sums: empty 0, p+1; double m-q+1 at (m-q+1,0), (m-q,1). Differences: empty -m, m-q; double -p at (0,p), (1,p+1).

The ring: (0,1), along row 0, (0,p), (1,p+1), along row 1, (1,m), down column m, (m,m), back along row m, (m,0), up column 0, (m-q+1,0), (m-q,1), up column 1, (0,1).

**Why every lady has two hands.** In all four cases there are 2m queens. A queen in the middle of a row or column has two hands there, and the tables say that she is alone on
her other lines. The queens at the two ends of such a line are exactly the turning points named in the ring; each belongs to two of the lines
with several queens and is the end of both (or, on a line with two queens, one of the two). So everybody has exactly two hands and there is one single ring. []

## 4. Counting the recipe
Odd n: for each q there are 2^(k-q) sets A, q choices of p in type I and q-1 in type II. The sum over q = 1..k of (2q-1) 2^(k-q) is
3*2^k - 2k - 3 = 3*2^((n-3)/2) - n. Even n: (m-7)/2 = (n-8)/2 free pairs, plus one extra dance.

**All these are really different, and none is symmetric** (so the number of placements is 8 times as large).
- Odd n: exactly two corners are occupied and they share a side. That side has k+2 queens, one neighbouring side has k+2, the other has x <= k and the opposite
  side y <= k, where (x,y) = (p,q) in type I and (q,p) in type II. A symmetry carrying one dance to another respects all this; so type, p and q agree, the
  symmetry is the identity (it keeps the side and does not swap its neighbours), and A can be read off from row m.
- Even n, main family: the occupied corners are (m,0) and (m,m); column 0 has |A|+3 queens, column m has |A|+1. So again only the identity is possible.
  The extra dance has one occupied corner, with 3 queens on one side of it and (m+1)/2 >= 4 on the other: different from the others, and not symmetric. []

**Conclusion.** For every odd n >= 5 there are at least 3*2^((n-3)/2) - n, and for every even n >= 8 at least 2^((n-8)/2) + 1 essentially different full dances.

## 5. The flip lemma, and how the search reaches big boards
Take a square part of the board, rows r0..r0+s and columns c0..c0+s, and 1 <= x < s/2. On its four sides lie the classes (coordinates inside the part)
A = {(0,x), (x,s), (s,s-x), (s-x,0)} and B = {(0,s-x), (s-x,s), (s,x), (x,0)}. As in section 2 both classes use the same 12 lines, one queen on each.

**Flip lemma.** Let a dance contain all of B, and let each of the four side lines also hold a queen before position x and one after position s-x. Then replacing B by A
gives another dance.
*Proof.* Each queen of B has neighbours on both sides along her side line. These are her two hands, so she is alone on her other three lines. So each of the 12 lines holds
just its queen of B, and after the swap just its queen of A. The queens of A have two hands along the sides and no others. For any other queen nothing changes: she is not on the 12 lines, and along
a side line the outermost queens, which decide who has a neighbour to the left and to the right, have stayed. []

Read a board row by row: such a flip moves the first changed queen to the left. So after finitely many flips from B to A every full dance becomes a *normal* one, in which no B can be flipped any more
(for the five parts: whole board, s = m, and the four corner parts with s = m-1). Flips can be undone, and they never touch a corner square of the board.

**The recipe is closed under flips.** A flip, in either direction, needs at least three queens on each of the four side lines. In 3a rows 1, m-1 and columns 1, m-1 hold one queen each, so only the whole board is possible; row 0 ends at column m-3, so
x >= 4, and the flip changes one coin. In 3b row m holds two queens and columns 1, m-1 one, so no flip is possible. In type I row m-1 and column 1 hold one queen and row 0 ends at p-1 < m/2; what is left is the
part with rows 1..m, columns 0..m-1, where column m-1 starts in row q+1, so x > q: again one coin. In type II row m-1 and column m-1 hold one queen, row 0 ends at p; what is left is
rows 1..m, columns 1..m, where column 1 ends in row m-q, so x > q: one coin. []

Turning or mirroring the board permutes the five parts and at most exchanges the letters A and B, so the recipe together with all its turned and mirrored copies is closed under flips in both directions.
So: **if all normal full dances of an n x n board belong to the recipe (up to turning and mirroring the board), then all full dances do.** Flips never touch the corners and leave the outermost queens of every border line
in place, so it is enough to look at one of each kind of corner pattern, and at one of two mirror images. The program `src/flips.cpp` lists all normal full dances in this way. There are very few: k^2 with k = (n-3)/2 for odd n (one for each type and each p, q) and 2 for even n (3a with all coins "heads", and 3b); and in practice
the number of cases the program has to try grows only like a power of n. It found that every normal full dance is in the recipe for all n <= 50.

**Cover count.** To stop hopeless cases early the search also uses the following identity. For 0 <= K < m/2 call the 4(K+1) diagonals at distance <= K from a
corner *short*, and the 4K+2 diagonals at distance <= K from the two main ones *long*. Let E_s, E_l be the numbers of empty short and long diagonals, and X_s, X_l the numbers of handholds on
them. Let a <= b be the distances of a queen to the nearest horizontal and to the nearest vertical side, put in order. Give her one mark if b-a <= K < a+b, and one mark if m-a-b <= K.
Then the number of marks is E_s + X_l - E_l - X_s - 2, so it is never more than 4 in a full dance.
*Proof.* One of her diagonals is at distance a+b from a corner and at distance m-a-b from a main diagonal; the other is at distance b-a from a main diagonal and at least m/2 from every corner. So her marks are
(number of long diagonals through her) - (number of short ones). Now add up: the long diagonals carry 4K+2 - E_l + X_l queens, the short ones 4K+4 - E_s + X_s. And by the count in Theorem 2, X_l <= e-2 and E_s <= e <= 4. []

## 6. The budget: a second search that knows nothing about coins
`src/budget.cpp` (and `budget_search` in `verify.py`, in plain Python) goes through all full dances again, without the recipe, the flips or the cover count.
It uses Theorem 1 and the following.

**Budget lemma.** For a square write d = r-c and a = r+c-m; then |d|+|a| = m - 2(distance to the edge) <= m. For 1 <= t <= m call the differences with |d| >= t and the
sums with |a| >= m+1-t *outer for t*. In a full dance let E_t be the number of empty outer lines, X_t the number of handholds on outer lines, and I_t the number of queens
on no outer line. Then E_t = 2 + X_t + I_t.
*Proof.* There are 2(m+1-t) + 2t = 2m+2 outer lines, and no square is on two of them, because |d|+|a| <= m. So the outer lines carry 2m+2 - E_t + X_t queens,
and that is 2m - I_t. []

Only four lines are empty. So for every t there are at most two queens that are "inner" or surplus. While the board is being filled, the number
(empty outer lines so far) + (lines that may still become empty) - 2 - X_t - I_t is the *budget* of t. It starts at 2 and never grows. A square that would
overdraw a budget is closed at once. (Adding up the lemma over all t gives once more, as in Theorem 2, that the distances to the edge add up to at most n-1.)

**Memory.** In how many ways a half filled board can be finished depends only on its free squares, on the directions in which each of them already sees a queen, and on the
queens that still miss a hand. `budget.cpp` remembers this number, so boards with the same future are counted once, and millions of coin flips cost next to nothing.
(It recognises a board by a 128 bit fingerprint, so a mix-up is not strictly impossible, only absurdly unlikely. `budget_search` in `verify.py` works without any
memory and gives the same numbers up to n = 19.)

**What it shows.** The program counts all placements, turned and mirrored copies included. For n = 5 and 7 <= n <= 50 it finds exactly 8 times the formula. By section 4 the
recipe with its images already gives that many different placements. So nothing is missing, and all full dances of these sizes are single rings.

## 7. What is missing for a proof for every n
A plan, **not** a proof. There are at most four empty lines and at most two handholds on diagonals. So on a big board there is a long stretch of distances x where none of them occurs. If one can
show that in such a stretch the four walls are straight, then the coins there are free, all of them can be set to "heads", and one of them can be cut out of the board (two rows, two columns, four queens).
That would turn a full dance for n into one for n-2, and the searches above would be the start of an induction. The budget lemma should help: E_t and X_t can only change
at the (at most six) empty or doubled diagonals, so the number I_t of inner queens stays constant in between. The open point is to exclude strange walls (for example two wavy walls next to each other)
in long stretches. Up to n = 50 they do not occur.
