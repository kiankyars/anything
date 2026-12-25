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
