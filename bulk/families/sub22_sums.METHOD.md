# Slice sub22_sums: the sequences that are not one row automaton

All other sequences of the slice are proved by the engine in tm.hpp; the comment above each model in
sub22_sums.cpp says what a state is and why the automaton counts what the name says.
The eleven sequences below are produced by `sub22_sums --extra SLICE.txt OUT.jsonl`.

Notation: an array x has rows i and columns j counted from 0. The block at (i,j) is [[a,b],[c,d]] with
a = x(i,j), b = x(i,j+1), c = x(i+1,j), d = x(i+1,j+1), and D(i,j) = a + d - b - c.

## 1. Tables T(n,k): (n+1) X (k+1) arrays over 0..z, every 2X2 block sums to 2z
(A183632 z=2, A183642 z=3, A183652 z=4, A183662 z=5, A183672 z=6, A183680 z=7)

The OEIS entry A183632 already contains this proof (comments by Daniel Veljjanoski, Nov 2026), also for general z.
Let w(i,j) = x(i,j) if i+j is even and z - x(i,j) if i+j is odd. This is a bijection of the arrays over 0..z.
A block of x sums to 2z iff w(i,j) + w(i+1,j+1) = w(i,j+1) + w(i+1,j). All blocks do so iff w(i,j) = p(i) + q(j),
and p, q are unique if min p = 0. With r = max p the condition 0 <= w <= z says r <= z and 0 <= q(j) <= z - r.
The number of p in {0..r}^(n+1) with minimum 0 and maximum r is 1 for r = 0 and
(r+1)^(n+1) - 2 r^(n+1) + (r-1)^(n+1) for r >= 1. Hence

    T(n,k) = (z+1)^(k+1) + Sum_{r=1..z} ((r+1)^(n+1) - 2 r^(n+1) + (r-1)^(n+1)) (z+1-r)^(k+1).

For fixed k this is a linear combination of 1^n, 2^n, ..., (z+1)^n, so a column satisfies the recurrence with
characteristic polynomial (x-1)(x-2)...(x-(z+1)); T(n,k) = T(k,n) by transposition, so rows do too.
The program expands the polynomial, compares it with the published coefficients, and compares the formula with all
published terms.

## 2. A213698, A213699: twice a(n) = number of m X m symmetric arrays over 0..n without a 2X2 block of sum 2n (m = 3, 4)

Let V = m(m+1)/2 be the number of free entries (6 or 10). The block at (i,j) and the block at (j,i) have the same sum,
so there are m(m-1)/2 different linear forms l_B, with coefficients 0, 1, 2 and coefficient sum 4.
By inclusion and exclusion over the sets S of blocks,

    2 a(n) = Sum_S (-1)^|S| #{ x in Z^V : 0 <= x <= n, l_B(x) = 2n for all B in S } = Sum_S (-1)^|S| L_S(n),

where L_S(n) counts the integer points of n P_S, P_S = { x in [0,1]^V : l_B(x) = 2 for all B in S }, a closed rational polytope.
Ehrhart's theorem: for n >= 1, L_S(n) is a quasi-polynomial in n of degree <= dim P_S <= V whose period divides the least
common multiple of the denominators of the coordinates of the vertices of P_S.

Vertices. Let v be a vertex of P_S and R the set of coordinates with 0 < v_r < 1. The normals of the active constraints span
R^V, so the forms l_B (B in S), restricted to the coordinates in R, have rank |R|. Choose |R| of them that are independent there:
v is then the only solution of these |R| equations with the coordinates outside R fixed to their values in {0,1}.
The program goes through all R, all |R|-subsets of blocks with a nonsingular matrix, and all 0/1 values outside R, and takes the
least common multiple L of the denominators of all solutions that lie in the cube. This covers every vertex of every P_S
(and perhaps some points that are no vertices, which can only enlarge L).

So 2 a(n) is, for n >= 1, a quasi-polynomial of degree <= V with a period dividing L. For a claimed recurrence of order r, stated
from N >= r + 1 on, the defect e(n) = a(n) - c_1 a(n-1) - ... - c_r a(n-r) is, for n >= N, again such a quasi-polynomial: on each
residue class modulo L it is a polynomial of degree <= V. It is 0 for all n >= N as soon as it is 0 for the L(V+1) consecutive values
n = N, ..., N + L(V+1) - 1. The program computes a(n) exactly (128-bit integers) up to there and checks these defects.

How a(n) is computed for m = 4, with d = x11, e = x12, g = x22 (indices from 0) fixed and d + 2e + g != 2n:
x00 occurs only in the block (0,0), x33 only in (2,2), x03 only in (0,2). The sum over x01 of the number of admissible x00,
under the condition of block (0,1), is a function f(x02); in the same way h(x13) for x23, x33 and block (1,2).
The rest is Sum f(x02) h(x13) (n+1 - [0 <= 2n - x02 - x12 - x13 <= n]), done with prefix sums.

## 3. A253151, A253159, A253428: (n+1) X (k+1) arrays over 0..1 with D nondecreasing in every row and column
(A253428: also D(i,j+1) <= D(i+1,j), that is from ne to sw)

Lemma. There are constants A, B, C with T(n,k) = A + B 2^n + C 2^k for all n, k >= 4.

Proof. (a) For any columns s < t the sum D(i,s) + ... + D(i,t-1) equals (x(i+1,t) - x(i,t)) - (x(i+1,s) - x(i,s)) and lies in -2..2.
A row of D is a nondecreasing sequence of integers, its negative entries are a prefix and their sum is >= -2, so at most
the first two are negative; in the same way at most the last two are positive. The same holds for the columns of D. So the negative
entries of the n X k array D lie in its upper left 2X2 corner, the positive ones in its lower right 2X2 corner, and all others are 0.
For n, k >= 4 the two corners are disjoint, no two entries that are compared with each other lie in different corners, and every
corner entry has the same zero neighbours for all n, k >= 4. So the set of admissible pairs (corner, corner) does not depend on n, k.

(b) Fix such a pair. The arrays with this D are x(i,j) = u(i) + v(j) + S(i,j) with u(0) = 0, v(j) = x(0,j) in {0,1},
u(i) = x(i,0) - x(0,0), and S(i,j) = sum of D(i',j') over i' < i, j' < j. S(i,j) depends only on the class of i among
{0}, {1}, middle rows 2..n-2, {n-1}, {n}, and on the class of j among {0}, {1}, middle columns 2..k-2, {k-1}, {k}.
Hence whether x is a 0..1 array depends only on u and v at the special rows and columns and on the SETS P and Q of values that
u takes on the n-3 >= 1 middle rows and v on the k-3 >= 1 middle columns. Column 0 is in 0..1, so P has at most two elements
(two consecutive integers), and likewise Q. If both had two elements, the middle entries would take three different values,
impossible. The number of maps from m >= 1 middle rows onto P is 1 if |P| = 1 and 2^m - 2 if |P| = 2.
So for a fixed pair, fixed special values and fixed P, Q the count is a constant, a constant plus a multiple of 2^n, or a constant
plus a multiple of 2^k, with factors that do not depend on n, k. Sum over the finitely many cases. QED

The constants follow from T(4,4), T(5,4), T(4,5), computed by the row automaton (MODEL 3 in the source). The program also compares the
formula with the automaton for n = 4..15, k = 4, 5, 6.
For n >= 6 all of n, n-1, n-2 are >= 4, so every column k >= 4, every row >= 4 (by the same formula) and the diagonal satisfy
a(n) = 3a(n-1) - 2a(n-2). For A253159 (where T(n,k) = T(k,n), D being invariant under transposition) the columns k = 1, 2, 3
are proved by the engine. The closed forms given in the three entries follow from the constants, and for k <= 3 from the
recurrence for n >= 6 together with the values at n = 4 and n = 5.
