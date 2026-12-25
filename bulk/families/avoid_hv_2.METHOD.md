# Necklace sequences of the slice avoid_hv_2 (A209074-A209076, A209116-A209119, A209486-A209488)

These ten sequences have a fixed number k of beads and labels -n..n, so a(n) is a quasi-polynomial in n and not a
matrix power read off the array. The proof has a proved annihilator of explicit order and an explicit starting point, and
then a finite exact check. Code: template 4 in avoid_hv_2.cpp.

## 1. What the name says
A k-bead necklace with labels -n..n is a word x = (x_0,...,x_{k-1}) over {-n..n}, indices modulo k, up to rotation
(G = C_k, "not allowing reversal") or up to rotation and reflection (G = D_k, "allowing reversal"). The sum is 0. Avoiding
z z+1 z+2 means: for no i is (x_i, x_{i+1}, x_{i+2}) = (z, z+1, z+2), indices modulo k; in the same way z z-1 z-2. The set
X_n of good words is mapped to itself by G (a reflection exchanges the two patterns, and D_k occurs only where both are
forbidden). a(n) is the number of orbits of G on X_n.

## 2. Burnside and inclusion-exclusion
|G| a(n) = sum over g in G of #{x in X_n : x_{g(i)} = x_i for all i}. An event e = (i,t), t = +1 (or -1 if the second pattern
is forbidden too), says x_{i+1} = x_i + t and x_{i+2} = x_i + 2t. So

  |G| a(n) = sum_g sum_S (-1)^|S| F_{g,S}(n),   S runs through all sets of events,
  F_{g,S}(n) = #{x in {-n..n}^k : sum x_i = 0, x_{g(i)} = x_i for all i, all events of S hold}.

## 3. Blocks
All equations for (g,S) have the form x_b = x_a + d. If they contradict each other, F = 0. Otherwise the positions fall into
connected blocks j = 1..m with one free number each. Let L_j be the number of positions in block j; offsets inside a block are
normalised so that the least one is 0; w_j is the largest offset of block j; s is the sum of all offsets of all blocks. The
smallest value y_j in block j runs through -n..n-w_j. With v_j = y_j + n and sum L_j = k the condition "sum 0" becomes

  F(n) = #{v in Z^m : 0 <= v_j <= 2n - w_j, sum_j L_j v_j = kn - s}      for every n >= 0.

The program computes every value F(n) it needs from this formula, exactly (a knapsack count).

## 4. Each F is annihilated by C(E) = prod_j (E^{L_j} - 1) from an explicit n1(F) on (E = shift n -> n+1)
Let p(N) = #{v in Z_{>=0}^m : sum L_j v_j = N}, p(N) = 0 for N < 0. Its generating function prod_j 1/(1 - t^{L_j}) is a proper
rational function, hence p(N) = sum_z P_z(N) z^N for all N >= 0, z over roots of unity, deg P_z < mu(z) := #{j : z^{L_j} = 1}.
If 2n + 1 - w_j >= 0 for all j, the upper bounds are removed by inclusion-exclusion (v_j = v'_j + 2n + 1 - w_j for j in J):

  F(n) = sum_{J subset {1..m}} (-1)^|J| p(A_J n + B_J),  A_J = k - 2 sum_{j in J} L_j,  B_J = -s + sum_{j in J} L_j (w_j - 1).

Let n1(F) be the least n with 2n + 1 - w_j >= 0 for all j, A_J n + B_J >= 0 whenever A_J > 0, and A_J n + B_J < 0 whenever
A_J < 0. All these conditions stay true when n grows. For n >= n1(F):
- terms with A_J < 0 are 0;
- terms with A_J = 0 are constant, and C(1) = 0, so C(E) kills them;
- terms with A_J > 0 are sum_z P_z(A_J n + B_J) z^{B_J} (z^{A_J})^n. Put y = z^{A_J}. From z^{L_j} = 1 follows y^{L_j} = 1, so
  mu(y) >= mu(z) > deg P_z. So the term is a combination of n^i y^n with i < mu(y), and mu(y) is the multiplicity of the
  root y of C. So C(E) kills it.

## 5. One annihilator for all of them
The L_j are positive integers with sum k. For a primitive d-th root of unity y we have mu(y) = #{j : d divides L_j} <=
floor(k/d) = #{i in 1..k : d divides i}, and this is the multiplicity of y in Q_k(x) = prod_{i=1..k} (x^i - 1). So C divides Q_k
in every case, and

  Q_k(E) a (n) = 0 for all n >= n1,   deg Q_k = D = k(k+1)/2  (10, 15, 21, 28 for k = 4, 5, 6, 7),

where n1 is the maximum of n1(F) over all F that occur (functions F with the same data (L_j,w_j), s are identical; they are
collected first, and those with total coefficient 0 are dropped). The program finds n1 = 2, 5, 4, 9 for k = 4, 5, 6, 7.

## 6. The finite check
Claim: a(n) = c_1 a(n-1) + ... + c_r a(n-r) for all n >= N. Let e(n) be the difference of the two sides. For n >= n1 + r it is a
fixed combination of shifts of a with all arguments >= n1, so Q_k(E) e (n) = 0 there. Q_k is monic of degree D: D zeros in a row
from a place n2 >= n1 + r on force e(n) = 0 for all n >= n2. The program checks e(n) = 0 for every n from N to
max(N, n1 + r) + D - 1. That proves the claim for all n >= N. All numbers are exact 64/128-bit integers: n <= 58, so every count is
below 117^7 < 2^49, and the coefficients of the claims are at most 25 in absolute value.

## 7. Independent controls
A direct enumeration of all words, one per orbit (n <= 12 for k = 4, n <= 8 for k = 5, n <= 5 for k = 6, n <= 4 for k = 7), agrees with the
formula, and all published terms of the ten sequences (24 to 40 each) agree.
