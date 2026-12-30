# Slice length_n: proofs used by length_n.cpp

Status PROVED in out/mass/length_n.jsonl means: every claim that prep.py parsed from the OEIS entry holds for all n of its range,
and the computed values agree with every published term. Arithmetic is exact (tests "= 0" modulo enough 61-bit primes).

## 1. Arrays of length n (+ constant) over a fixed alphabet (part A)
a(n) = start * M^(n-n0) * fin for the automaton described above each template in the code; engine tm.hpp.

Lemma 1 (signed sums). Let |d_1|,...,|d_n| <= D be integers and suppose signs e_i with sum e_i d_i = 0 exist. Then signs with total 0 exist for
which all partial sums are at most B = 2D^3 in absolute value.
Proof. We may take d_i > 0 (zeros change nothing, signs are free). Among all sign choices with total 0 take one with sum_j S_j^2 minimal (S_j = partial sums).
Suppose S_j > B (the case S_j < -B is symmetric). Let a < j be the last index with S_a <= B/2 and b > j the first index with S_b <= B/2; they exist
because S_0 = S_n = 0. The steps in (a,j] add up to more than B/2, so more than B/(2D) of them are positive, and some value v is a positive step more
than B/(2D^2) >= D times. In the same way some value w is a negative step more than D times in (j,b]. Flip w of the steps +v and v of the steps -w.
The total stays 0. Partial sums before the first and after the last flipped step do not change (the changes -2vw and +2vw cancel); those between lie at indices
strictly between a and b, where S > B/2 >= D^3, and they decrease by an amount between 0 and 2vw <= 2D^2 (positive at index j). For D >= 1 we have
2D^2 <= 2S there, so S^2 does not grow, and it strictly drops at j because 0 < 2vw <= 2D^2 <= B < 2 S_j. This contradicts minimality.
So the automaton may forget sums beyond B.

## 2. Fixed length L, entries 0..n (part B): a(n) satisfies a recurrence whose characteristic polynomial is a known product of cyclotomic polynomials
If for n >= q0 the sequence a(n) satisfies the recurrence with characteristic polynomial P of degree R, and a claim of order r starts at N, then the defect
e(n) = a(n) - sum c_i a(n-i) satisfies the same recurrence P for n >= q0+r. Hence e(n) = 0 for n = N..max(N,q0+r)+R-1 proves the claim for all n >= N.
The values a(n1..q0+R-1) are computed from the definition; all further values follow from P; all published terms are compared.

* maximum/minimum rules (O): the rule depends only on the order type; a(n) = sum_k S_k C(n+1,k), k <= L. P = (x-1)^(L+1), q0 = -1 (empty alphabet, a = 0).
* pairs with sum n (P): the rule is invariant under permutations of the pairs {v,n-v}. There are floor((n+1)/2) such pairs and one fixed value n/2 if n is even,
  so a(n) is a polynomial of degree <= L in the number of pairs for each parity. P = (x-1)^(L+1) (x+1)^(L+1), q0 = -1.
* window sums <= c n (S): {0<=y<=1, window sums <= c} has an interval matrix (totally unimodular), so its vertices are integral: Ehrhart polynomial, P=(x-1)^(L+1), q0=0.
* x(i) in i..i+n, at most c equal: Moebius inversion over set partitions gives products of the numbers n+1-(max-min) of common values of the blocks; these are the right
  counts as soon as n+1 >= L-1. P=(x-1)^(L+1), q0=L-2.
* walks from 0 to 0 with |step| <= n (step 0 allowed or not): difference constraints are totally unimodular; the arrays with a given set of zero steps are the
  lattice points of a lattice polytope of dimension <= L-2; inclusion-exclusion. P=(x-1)^(L-1), q0=0.
* 0 never adjacent to n: for n >= 1 the n-1 other values are interchangeable: polynomial of degree <= L in n-1, q0=1.
* sum w_i x_i = c n with 0<=x_i<=n: with Q(m) = number of solutions of sum w_i x_i = m, x_i >= 0, inclusion-exclusion over x_i > n gives
  a(n) = sum_S (-1)^|S| Q((c-t_S)n - t_S), t_S = sum of w_i in S. Terms with t_S >= c vanish (negative argument). Q has generating function 1/prod(1-x^w_i) and agrees with its
  quasi-polynomial for all m > -sum w_i, hence in every term. If z is a root of order dividing w_i for i in I(z), then n -> Q((c-t)n-t) has the roots z^(c-t), and I(z) is
  contained in I(z^(c-t)). So P = prod_i (x^w_i - 1) works, q0 = 0. Zero slope least squares is the same after x -> n-x at the negative weights 2i-L-1
  (divided by 2 for odd L); the middle entry of odd L is free and gives a factor n+1, which raises each multiplicity by 1.
* partial sums divisible by one of some numbers, l = their lcm: a(n) = sum over good residue words of prod c_r(n), c_r(n) = #{1<=v<=n+1, v = r mod l} = (n+1)/l + (periodic).
  The coefficient of n^L is constant: root 1 has multiplicity <= L+1, the other l-th roots of unity <= L. q0=-1.
* squarefree words (also end-around): invariant under permutations of the alphabet; a = sum_k c_k (n+1)n...(n+2-k). P=(x-1)^(L+1), q0=-1.
* pairs x,x+1 (repeated / followed by x+1,x): the rule depends only on how the used values split into runs of consecutive integers. r runs with t <= L values in all can be placed
  in C(n+2-t,r) ways, which is a polynomial formula for n >= t-2. P=(x-1)^(L+1), q0=L-2.
* maxima of three adjacent elements: y is an image iff the largest candidate x_i = min{y_j : window j contains i} works, a condition on the order type of y; degree <= L-2.
* half the arrays without zero second difference: N_J(n) = arrays with zero second difference on the set J: chains of arithmetic progressions with segment lengths l_i >= 2,
  sum l_i <= L-1; the bounds 0..n matter only at the break points z_i, and z_i = z_(i-1) mod l_i. So N_J is a sum over residues of products of functions
  (n+1)/m + (periodic): degree <= dim = L-|J| with constant top coefficient. A root of order d needs every prime power q of d to divide some l_i, which costs
  |J| >= sum(q-1) and needs sum q <= L-1; its multiplicity is <= L - sum(q-1). q0=0.
* -n..n arrays with |sum before - sum after| <= n: S_i partial sums, T total, u_i = S_i - T/2, u_0 = -u_L. The rules are |u_(i-1) - u_i| <= n and |u_(i-1) + u_i| <= n, that is
  |u_(i-1)| + |u_i| <= n around a cycle; u is integral or half-odd in all coordinates. In every orthant this is the edge polytope {u>=0, u_i+u_j<=1} of a cycle whose vertices have
  coordinates 0, 1/2, 1, so 2v lies in the lattice. P=(x-1)^(L+1)(x+1)^(L+1), q0=0 (closed polytope cut into orthants, inclusion-exclusion on closed pieces).
* 0..2n arrays with total variation k n (length k+1): on a cone with fixed signs of the differences the total variation is linear; the cone in [0,2]^(k+1) is an order polytope whose edges
  add t * indicator of an interval, and this changes the total variation by 0, +-1 or +-2 per unit. So all vertices of the section are in (1/2)Z. P=(x-1)^(k+1)(x+1)^(k+1), q0=1.

## 3. Linear relations between entries (part C)
The rule is a Boolean combination of "x lies in a rational subspace S_r" (one or two homogeneous equations per relation and window). Expanding the indicator functions shows that a(n) is an integer
combination of the Ehrhart functions of F cap [0,n]^L, F running through all intersections of the S_r. All these F are listed (exact reduced echelon form). For the closed polytope
F cap [0,1]^L all vertices are listed exactly (a vertex is determined by F and coordinates equal to 0 or 1). A triangulation without new vertices gives
sum_n a_F(n) t^n = sum of h(t)/prod(1-t^den(v)) over half-open simplices, all fractions proper. Therefore a root of unity of order d has multiplicity at most
min(dim F + 1, number of vertices v with d | den(v)); the maximum over all F gives P, q0 = 0.

Signed sums "sum of f(window) times some signs = 0": on every closed order cone x_p(1) <= ... <= x_p(L) the f(window) are linear. The set of good arrays is the union of the sets
(order simplex) cap {e.f = 0}; intersections of such sets are faces of (order simplex) cap G, G an intersection of sign hyperplanes e.f = 0. For every order (up to equal matrices of values of f at the
vertices of the order simplex) and every G all vertices are listed in barycentric coordinates, which are unimodular coordinates (differences of consecutive sorted entries).
The bound for the multiplicities is as above. Squares with two windows: a^2 = b^2 iff a = +-b, a^2+b^2 = 0 iff a = b = 0: same hyperplanes. Cubes with three windows: +-a^3+-b^3+-c^3 = 0
has only the solutions with one of a,b,c zero and the other two equal up to sign (Euler, Fermat for exponent 3); the hyperplanes are a = 0 and a = +-b.

Four entries (A247405, A247534, A247728, A247928) also state polynomials for the classes n mod m = r. prep.py lost the condition; the formulas are written out in the code. Formula and a(n) satisfy the
recurrence with characteristic polynomial P (x^m-1)^(deg+1), so equality for that many consecutive n proves them.
