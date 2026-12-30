# Method for PART B (arrays of a fixed number k of integers in 0..n or -n..n)

## 1. What is counted
a(n) is the number of points x of a lattice L in R^k that satisfy a fixed Boolean combination of conditions
  L_i(x) < = <= != b_i*n   (L_i integer rows, b_i integers; n replaced by N=n+1 in the "modulo (n+1)" family),
with x in the box |x_i| <= n (or 0 <= x_i <= n). Every rule treated here has this form:
- comparisons of neighbours, "equal", "sum zero", "t-th difference (non)zero": rows L_i with b_i=0;
- "differences also in -n..n": |difference| <= n;
- "x_i >= (sum of previous elements) mod N", 0<=x_i<=N-1: with S the sum, S mod N = S-tN on the piece tN <= S < (t+1)N; rows S and S-x_i;
- rules that depend on x mod M (parity, residues mod 3): the array splits into finitely many cosets r+M*Z^k, on each of which the rule is constant;
- necklaces: Burnside, a(n) = (1/|G|) sum_g fix(g); fix(g) counts arrays constant on the cycles of g, i.e. points y (one variable per cycle)
  with sum(cycle length * y)=0 and the rule read around the circle.
- "zero t-th differences": x is determined by its first t elements y, every x_i is an integer combination of y (leading coefficient of a difference is 1).

## 2. Structure theorem used
The hyperplanes L_i(x)=b_i, together with the box, cut the box into finitely many relatively open rational polytopes; the set counted at n is a
disjoint union of dilates n*(relint P). For n>=1 the number of lattice points of n*relint(P) is sum over faces F of P of (-1)^(dim P-dim F) #(nF ∩ L).
For a rational polytope F:  #(nF ∩ L) = sum over faces G of F of vol(nG) * mu(transverse cone of nF along nG), where mu depends on the cone only up to
lattice translation (local formula: McMullen, Lattice invariant valuations on rational polytopes, Arch. Math. 31 (1978) 509-516;
Berline-Vergne, Local Euler-Maclaurin formula for polytopes, Moscow Math. J. 7 (2007) 355-386).
vol(nG)=n^dim(G) vol(G), and the class of the transverse cone modulo translation depends on n only modulo the index
  ind(G) = least s>=1 such that s*aff(G) contains a lattice point.
So the coefficient of n^j in a(n) is a sum of functions of period ind(G), G running over j-dimensional faces; a primitive m-th root of unity can
occur in the coefficient of n^j only if m divides ind(G) for a j-dimensional G. aff(G) is an intersection of hyperplanes of the arrangement.
Hence for all n>=1 (N>=1 in the modulo family):  D(E) a = 0,  D = prod_m Phi_m(x)^(mult_m),  mult_m = 1 + max{ j : m | ind(G) for a j-flat G }.

## 3. The index bound computed by boundD()
A flat of codimension c is {L_i(x)=b_i*s, i in a set of c independent rows} (the equations that always hold, e.g. sum zero, are always among them).
If e is the largest invariant factor (Smith form) of the c x k matrix A, then e*Z^c is contained in A*Z^k, so e*b is reached by an integer point:
ind(G) divides e, for every right hand side b. boundD() runs over ALL independent subsets of the rows (whether or not the flat meets the box),
computes e, and sets mult_m >= dim+1 for all m | e. This is an upper bound for the true multiplicities.
Totally unimodular systems (all rows x_i, x_i-x_j; or all rows with consecutive ones, including the all-ones sum row) have e=1: a(n) is a polynomial, D=(x-1)^(dim+1).
Cosets r+M*Z^k: triangulate the closed cells without new vertices; the cone generators over a vertex v can be taken in M*Z^k x Z at height M*e(v), so the
generating function has the denominator prod (1-x^(M e(v_i))) over the at most dim+1 vertices of a simplex: mult_m <= dim+1 for m | M*e. Only m | M*e of vertices occur.

## 4. The finite check
Let C be the characteristic polynomial of the claimed recurrence, d(n) = a(n)-c_1 a(n-1)-...-c_r a(n-r) its defect. For n >= n1 = max(N, nStart+r)
(nStart = 1, or 0 in the modulo family) d is killed by D/gcd(D,C): (D/g)(E) C(E) a = (C/g)(E) D(E) a = 0. So deg(D/gcd(C,D)) zero defects in a row
from n1 on prove d(n)=0 for all n>=n1; the defects for N <= n < n1 are looked at one by one. All values a(n) used here are counted exactly from the model
(depth first search or dynamic programming, 128 bit integers), never taken from the OEIS. "zeros_needed" in the output is deg(D/gcd(C,D)).
Afterwards the published terms are compared: terms up to the end of the check with the direct count ("terms_counted_directly"), later ones with the
continuation by the recurrence that has just been proved.
