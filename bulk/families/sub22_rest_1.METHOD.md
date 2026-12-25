# Tables T(n,k) of the slice sub22_rest_1: one recurrence for every row and every column

Sequences: A183986 (values 0..1), A184003 (0..2), A184029 (0..3): all 2X2 subblock sums the same.
A184048 (0..2), A184039 (0..3): all 2X2 subblocks have the same four values (the same multiset).
T(n,k) is, up to the constant factor 1, 1/4, 1/8, 1/9 or 1/16 of the name, the number of such (n+1)X(k+1) arrays, n,k >= 1.

## 1. Structure
Let x be an (n+1)X(k+1) array with rows R_0..R_n whose 2X2 subblocks all have sum s (entries: any real numbers).
Put t_i(j) = x(i,j)+x(i+1,j). The subblock condition is t_i(j)+t_i(j+1) = s for all j, so t_i(j) = s/2 + (-1)^j c_i for some c_i.
Hence R_{i+2}(j)-R_i(j) = t_{i+1}(j)-t_i(j) = (-1)^j (c_{i+1}-c_i): with v = (1,-1,1,-1,...) every row of even index is
R_0 + e v and every row of odd index is R_1 + e v, where e may differ from row to row.
Conversely, if R_0,R_1 are two rows with t_0(j)+t_0(j+1)=s for all j, then the array with arbitrary rows R_{i mod 2} + e_i v
has all subblock sums s, because the contribution (e_i+e_{i+1})v(j) of a column is cancelled by that of the next column.

Let V be the allowed set of entries. Call two rows in V^(k+1) equivalent if they differ by a multiple of v; the class C of a row has
r(C) elements. Whether two rows can be adjacent depends only on their classes, and (as k >= 1) an adjacent pair fixes s.
n+1 rows contain A = floor(n/2)+1 rows of even index and B = floor((n+1)/2) of odd index, B >= 1 as n >= 1. Therefore

    T'(n,k) = sum over ordered pairs (C,C') of compatible classes of r(C)^A r(C')^B
            = sum_{r,r'} N_k(r,r') r^A r'^B ,   N_k(r,r') = number of compatible pairs with these sizes.      (*)

## 2. Bound for the class sizes
Equal sums, V = {0,..,z}: a class is {R + e v}; e is fixed by the entry in column 0, which has at most z+1 values. So 1 <= r <= z+1.
Equal multisets: replace the values 0..z by real numbers w_0..w_z that are linearly independent over the rationals. Two subblocks have
the same multiset if and only if they have the same sum of w's, so section 1 applies with V = {w_0..w_z}. If R and R+e v are both in V^(k+1),
the sum of the first two entries is the same, so by independence the first two entries are the same or exchanged: at most two
possibilities for e. So 1 <= r <= 2.

## 3. Recurrence
u(n) = r^A r'^B satisfies u(n+2) = r r' u(n) for all n >= 0, and for r = r' it is r^(n+1), so u(n+1) = r u(n).
So by (*) each column of the table is annihilated, for all n >= 1, by
P_R(x) = lcm of the polynomials x-r (1 <= r <= R) and x^2 - r r' (1 <= r < r' <= R), with R = z+1 for sums and R = 2 for multisets.
 R=2: (x-1)(x-2)(x^2-2)                                                                    order  4
 R=3: (x-1)(x-2)(x-3)(x^2-2)(x^2-3)(x^2-6)                                                 order  9
 R=4: (x-1)(x-2)(x-3)(x-4)(x+2)(x^2-2)(x^2-3)(x^2-6)(x^2-8)(x^2-12)                        order 15   (x^2-4 = (x-2)(x+2))
Transposing the array gives T(n,k) = T(k,n), so the same holds for each row. The constant factor of the name does not matter.
The program (mode -tables) multiplies these polynomials out and compares the coefficients with the published recurrence: they are equal
in all five cases. It also computes all published terms of the tables with the automaton of engine SAME (all agree) and proves the
recurrence for the first columns separately with the automaton, as an independent check of this text.
