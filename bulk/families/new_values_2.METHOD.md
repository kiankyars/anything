# Family repeated_word_alphabet (A268262 - A268266): fixed length L, alphabet 0..n

a(n) = number of words x_1..x_L over {0,..,n} in which the repeated values (values v with x_{i-1} = x_i = v for some i) make their
first appearance as repeated values in the order 0,1,2,...

Claim. Let P run over the set partitions of {1..L} (positions with equal entries form a block), b(P) = number of blocks, r(P) = number of
blocks that contain two adjacent positions. For every n with n+1 >= floor(L/2)
    a(n) = sum_P (n+1-r)(n-r)...(n+1-r-(b-r)+1)          (b-r factors).
Proof. A word is the same as a pair (P, injective map from the blocks of P to {0..n}). The repeated values are exactly the values of the r
blocks with two adjacent positions. The rule says that these r blocks, sorted by the position at which they are first repeated, get the values
0,1,..,r-1; so their values are forced, and exist if n+1 >= r. The other b-r blocks are not repeated; they get arbitrary different values
from the remaining n+1-r values, which gives the falling factorial. (A value that is not repeated is not restricted by the rule: the entry 1
may appear before 0 is repeated.) Two adjacent positions per repeated block and disjoint blocks give r <= floor(L/2), so for n+1 >= floor(L/2)
the formula holds for every P. It is a polynomial in n of degree L.

Finite check. Put n0 = max(1, floor(L/2)-1). With the Newton expansion a(n) = sum_{j=0..L} d_j C(n-n0, j), d_j = j-th finite difference at n0,
computed exactly in 64-bit integers from the values a(n0..n0+L) of the formula (L <= 8), we have d_j >= 0 because the differences of a falling
factorial (y)_s are s(s-1).. (y)_{s-j} >= 0 for integers y >= 0. So a(n) = start * M^(n-n0) * fin with M = Pascal step (j -> j, j -> j+1), start = e_0,
fin = d, and the engine tm.hpp proves the recurrence as for every other sequence. Terms with n < n0 are taken from the published data
(the engine checks the early claims on them directly).

# Family isosceles_triangle (A274067): n X 3 arrays over 3 colours without three equal values forming a (non-degenerate) isosceles triangle

The rule is not local, so the finite automaton needs a proof. Rows are letters, arrays are words; V = set of valid words (closed under removing the first or the last row).
1. Which triangles are long. Let the apex be in row a, column p, the other vertices in rows r, s, columns i, j. Equal legs mean (r-a)^2-(s-a)^2 = (j-p)^2-(i-p)^2,
   which is 0, +-1, +-3 or +-4 in three columns. If it is not 0, then {|r-a|,|s-a|} = {0,1}, {1,2} or {0,2}, so the triangle lies in 4 consecutive rows.
   If it is 0, then either r = s and {i,j} = {0,2}, p = 1 (type U1: base in one row, apex in the middle column of another row), or r-a = -(s-a) and i = j != p
   (type U2: two equal entries in column i and the same value in another column of the row exactly halfway); the remaining cases are collinear.
2. Hence a word w with n+1 >= 6 rows is valid iff w without its last row and w without its first row are valid and there is no U1 or U2 triangle that uses the first and the last row.
3. Let T = 4 and let N(w) be w with every run of more than T+1 equal consecutive rows shortened by 2 until it has T or T+1 rows. Put L = { w : N(w) is valid }.
   Claim: V and L contain the same words of every length n >= 5 (for n <= 5 = T+1 nothing is shortened, so this is trivial for n = 5; it is also true for n < 5).
   Induction step n -> n+1 >= 6. Let w have n+1 rows. The statements "w in L", "w minus last row in L", "w minus first row in L", "there is a U1 triangle in the first and last row" and
   "n+1 is odd" do not change when a run of i >= T+1 rows gets i+2 rows. So the words fall into finitely many classes, represented by words x with all runs <= T+2, where a run >= T+1 stands for i, i+2, i+4, ...
   The program lists all classes with (x minus last row) in L and checks:
   C0: every word of L stays in L when the first or the last row is removed;
   S1: x in L: no U1 triangle in first+last row, and if the length is odd, no run that can contain the middle row (for any lengths in the class) gives a U2 triangle with the first and last row;
   S2: x not in L, both shorter words in L: there is a U1 triangle in first+last row, or the length is odd and every run that can contain the middle row gives a U2 triangle.
   A run of length i with A rows before and B rows after it contains the middle row iff |A-B| <= i-1; the program allows every run for which this is possible in the class (or more).
   By 2. and the induction hypothesis these checks give: w in V iff w in L.
4. The set of reduced valid words (runs <= T+1, colours in order of first appearance) is finite: 1798 words. They are the states of the automaton: reading a row appends it and applies N.
   Its counts are therefore exactly a(n) for all n >= 0, and the recurrence is proved by the engine as usual.
