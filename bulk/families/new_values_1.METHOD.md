# new_values_1: proofs of the facts used by the program that are not visible from the code

All sequences of the slice count arrays up to renaming of the values. "New values introduced in row major order" selects exactly one array from every
class of arrays that differ by a permutation of the values, so the count is the number of set partitions of the cells (blocks = cells of equal value)
with at most q blocks that satisfy the rule. Every rule here speaks only about equality of values. The number of partitions does not depend on the
order in which the cells are visited, so k X n arrays may be scanned column by column.

## A. Grid rules (function `Grid::make`)
One step = one scan row (two rows for "2n X k"). A cell is visible as long as a later cell can still be compared with it. If d blocks are visible and
m blocks have been used, a new cell joins a visible block (1 way each), an invisible used block (m-d ways, all equivalent for the future), or opens a new
block (1 way if m<q). Counters of a cell are kept until its last neighbour has been placed; two counter values are merged only if the rule accepts them
equally for every possible number of further hits. Hence the automaton counts exactly the partitions, for every n.

## B. Set partitions of 1..N with many blocks (`partitions1D`)
The bound e(end) >= e - 1 + 2o for "no three adjacent elements all unequal" is proved in the comment above the function: call an element of position >= 3
special if it is new or joins a block that contains neither of the two elements before it. A special x(i) needs x(i-1)=x(i-2), and then x(i)<>x(i-1), so
x(i+1) is not special. Among t further elements at most ceil(t/2) are special; if F of them join old blocks, e changes by t-2*(#special-F) >= -1+2F, and F>=o
because each of the o reserved blocks must be joined again. The states that survive are finitely many (e>=-3, o<=(s-1)/2+1).

## C. Lower triangles with at most one unequal neighbour (`wallsTriangle`, A194772, A194773)
See the comment above the function; the check of the exclusions, cell by cell. Cell (r,c), 0<=c<=r<=N-1, has the sides V(c-1) (left), V(c) (right, if c<r),
H(r-1) (up, if c<=r-1), H(r) (down, if r<N-1). V(c),V(c+1) meet in cell (c+2,c+1); H(r),H(r+1) meet in cell (r+1,0); V(c) and H(r) with r>=c meet in cell
(r+1,c); for r<c the wall V(c) lives in rows >=c+1>r+1 and H(r) in rows r,r+1, so they do not meet. The bands between H-walls are not cut by V-walls, the last
H-wall H(r) touches only columns 0..r<c1, which belong to the first region of the lower part. So the regions form a path.

## D. Triangular arrays with at least N-d blocks, N=n(n+1)/2, d=1,2 (`trianglePartitions`, `triangleModel`)
Claim: for n>=5, a(n) is a polynomial in n of degree <= 4d.
Partitions into independent sets of the conflict graph G with at least N-d blocks:
 d=1: 1+P;  d=2: 1+P+T+D, where E = edges of G, P = C(N,2)-E (one block of size 2), T = independent triples (one block of size 3), D = unordered pairs of
 disjoint non-adjacent pairs (two blocks of size 2);
 T = C(N,3) - E(N-2) + sum_v C(deg v,2) - t(G) (inclusion-exclusion over the edges inside a triple, t = triangles of G),
 D = C(P,2) - sum_v C(N-1-deg v,2) (two non-adjacent pairs that are not disjoint share exactly one vertex).
Give a cell (r,c) the three coordinates x=c, y=r-c, z=n-1-r, all >=0, x+y+z=n-1; a position belongs to the triangle iff all three are >=0. All neighbour offsets
in the slice, +-(0,1), +-(1,0), +-(1,1), +-(1,-1), +-(0,2), +-(2,0), change each coordinate by at most 2. So which neighbours exist, hence deg v and the number of
triangles of G at v, depends only on the type (min(x,2),min(y,2),min(z,2)). Number of cells of a type for n>=5:
 (2,2,2): C(n-5,2);  two entries 2 and one entry u in {0,1}: n-4-u;  one entry 2 and u,v in {0,1}: 1 (as n-1-u-v>=2);  no entry 2: 0 (as x+y+z<=3<n-1).
All are polynomials of degree <=2 for n>=5. Therefore E, sum C(deg v,2), t(G), and the number of vertices of each degree are polynomials of degree <=2, N has
degree 2, P degree 4, T degree 6, D degree 8. QED.
The program computes a(1..4) from the graph and compares them with the entry, computes a(5..13) from the graph, writes the polynomial through these 9 points as
a(n) = sum_j c_j C(n-5,j) (a 9-state automaton, all c_j >= 0), compares all published terms with it, and the engine proves the claim. For n=1 the value
n(n+1)/2-1-d is negative, no array contains it, and a(1)=0.

## E. A229571 (`kingOneMistake`)
The comment above the function gives the decomposition. Details: let Y be the column next to a proper column X (height n>=2) such that all 2X2 blocks between them
have four colors, i.e. {Y_k,Y_(k+1)} is the complement of {X_k,X_(k+1)} for all k. If X alternates a,b,a,b.. then Y alternates between the other two colors: 2 ways.
If some X_k,X_(k+1),X_(k+2)=x,y,z are different, then Y_k,Y_(k+1),Y_(k+2)=z,w,x (w the fourth color), and the complements determine all other Y; so there is at most
one Y, and Y does not alternate either. For the columns L' and L, L is a solution for the column beyond L', so there is exactly one, equal to L, and so on.
Only mistakes between the columns L and R (horizontal, diagonal, antidiagonal) are counted; vertical ones are obtained from the horizontal ones by transposition of the
n X n array. The claim in the entry is stated for n>=9; the parsed claim had lost that range and the program restores it.
