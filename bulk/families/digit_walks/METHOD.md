# Digit words with small neighbour differences: method and proofs

Notation. A(b,n) = number of words x_1...x_n over {0,...,b-1} with |x_i - x_{i+1}| <= d (i<n). C(b,n) = the same with the
cyclic condition |x_n - x_1| <= d as well. A(0,n) = C(0,n) = 0 for n >= 1. d >= 1. F(d,n) = largest coefficient of
(1+x+...+x^(2d))^n. Lean 4 proof of Theorems 1 and 2: out/lean/DigitWalks.lean.

## 1. Recursion in the base (365 entries A124696 ... A126553, R. H. Hardin)

**Lemma (translation count).** A word is determined by its first digit and its steps s_i = x_{i+1}-x_i in [-d,d]. For a step
sequence s let r(s) be the range (max minus min) of its partial sums, the empty sum included. Exactly max(0, b-r(s)) starting
digits keep the word inside {0,...,b-1}. So the number of words over b digits minus the number over b-1 digits is the number
of admissible s with r(s) <= b-1. (In Lean: words over b digits without the digit 0 correspond to words over b-1 digits, and
words that contain 0 correspond to the step sequences with r(s) <= b-1.)

**Theorem 1 (cyclic).** For n >= 1, b >= 1:  C(b,n) = C(b-1,n) + F(d,n)  if and only if  b >= d*floor(n/2)+1.
Proof. The admissible s are the n cyclic steps in [-d,d] with sum 0. Two positions are joined by two arcs with k and n-k
steps, so r(s) <= d*min(k,n-k) <= d*floor(n/2). The closed walk with heights d*min(i,n-i) attains this bound. So the
difference equals the number N of all admissible s exactly when b-1 >= d*floor(n/2), and is smaller otherwise. N is the
coefficient of x^(nd) in (1+...+x^(2d))^n. It is the largest coefficient: if g_n(k) is the coefficient of x^(nd+k), then
|k| <= |l| implies g_n(k) >= g_n(l), by induction on n, because g_{n+1}(k)-g_{n+1}(k+1) = g_n(k-d)-g_n(k+d+1) >= 0 for k >= 0
and g_{n+1} is even. QED

**Theorem 2 (linear).** For n >= 1, b >= 1:  A(b,n) = A(b-1,n) + (2d+1)^(n-1)  if and only if  b >= d(n-1)+1.
For n >= 2 and b = d(n-1):  A(b,n) = A(b-1,n) + (2d+1)^(n-1) - 2.
Proof. All (2d+1)^(n-1) sequences of n-1 steps are admissible, r(s) <= d(n-1), and equality holds only for the two constant
sequences s = (d,...,d) and s = (-d,...,-d). QED

**Comparison with the entries.** The ranges in the entries are exactly the ranges of validity: base >= d*int(n/2)+1 (cyclic),
base >= dn-(d-1) and base = dn-d (linear). The parameters of each entry were parsed from its text and compared with the
theorem. n=0 (conventional term a(0)=1) is outside the statements.
- d = 5..9 cyclic (120 entries): the formula is written with F(d); proved as printed.
- linear, d = 1..5 (133 entries, 3 of them without the word "Empirical"): proved as printed.
- d = 1..4 cyclic (112 entries): the printed summand is A002426(n+1), A005191(n+1), A025012(n+1), A025014(n+1). These
  sequences have offset 0, so the printed formula is false (n=2, b=d+1: the difference is 2d+1 = A(2), not A(3)). It is an
  index slip: with (n) in place of (n+1) it is Theorem 1. In A124696 the range was also garbled in editing ("base>=1.int(n/2)+1",
  a product, became "base = 1..floor(n/2)+1").

Six more entries carry the same lines with other wording: A002714, A126473, A126474, A126501 (linear, proved as printed) and
A124805, A124806 (cyclic, d = 2, same index slip). A057960 repeats the d = 1 line without saying what a(base,n) means there; it is
left OPEN.

The 2026 note by R. Wiktorowicz that these entries link to treats recurrences in n for a fixed base. Its propositions do not
contain the recursion in the base, and it says itself that the finite check was run for six entries only.

## 2. Fixed base: Barker's generating functions, recurrences and closed forms (28 entries) and A126364

With the b x b band matrix M and u = (1,...,1): a(n) = u^T M^(n-1) u (linear) and a(n) = tr M^n (cyclic) for n >= 1, a(0)=1.
Let Q have degree r. For n >= r+1 the residual e(n) = [x^n] Q(x) sum a(m)x^m is a fixed linear functional of M^(n-r-1), so by
Cayley-Hamilton it satisfies a monic recurrence of order b. If e(r+1) = ... = e(r+b) = 0, then e(n) = 0 for all n >= r+1.
Together with the finitely many smaller n this proves "g.f. = P/Q" and the recurrences, by integer arithmetic only (barker.py).
The closed forms 1+u^n+v^n satisfy the proved order-3 recurrence and agree at n = 1,2,3.
A126364, "a(n) = 3*a(n-1) - A025565(n), n >= 2": false from n = 12 on (a(12) = 1161634, right side 1161632), true for
2 <= n <= 11. 3a(n-1)-a(n) is twice the number of (n-1)-digit words that end in 0; this is A025565(n) only while such a word
cannot step past the digit 9.

## 3. Matrices with nondecreasing rows and columns (43 entries A140901-A140943)

The matrices are the plane partitions in a p x q x r box (reverse the order of rows and columns). MacMahon's theorem (Stanley,
EC2, section 7.21) gives their number M = prod_{i=0}^{r-1} i!(p+q+i)!/((p+i)!(q+i)!), symmetric in p,q,r. S. Fried noted in
A140901 (2023) that this applies to all these entries. The "empirical" formula is E = prod_{i=0}^{r-1} C(s,p+i) i!/(s-i)^(r-i-1),
s = p+q+r-1. Claim: E = M for all p,q >= 0, r >= 1. Since s-p-i = q+(r-1-i), the product of (s-p-i)! over i is prod (q+i)!. So
E/M = (s!)^r / ( prod_i (s-i)^(r-1-i) * prod_i (p+q+i)! ), and prod_i (p+q+i)! = prod_j (s-j)!. Finally
prod_{j<r} s!/(s-j)! = prod_{j<r} prod_{i<j} (s-i) = prod_i (s-i)^(r-1-i), so E/M = 1. QED
The other conjectures in A140901 and A140934 are identities between polynomials in n of known degree (checked at more points
than the degree), generating functions of such polynomials, and sums evaluated by exact partial fractions (extra2.py).

## 4. Nondecreasing sequences with sum 0 (47 entries A158138-A158184)

Claim: a(n) = p(n)^2 - sum_{j=0}^{2n-1-L} A000712(j) for 0 <= 2n-1-L <= floor(n/2), L = length, p = A000041.
Proof. The positive parts and the absolute values of the negative parts form two partitions of n with together at most L parts;
zeros fill the rest. So a(n) = p(n)^2 - #{pairs with 2n-j parts, 0 <= j <= 2n-1-L}. Write the numbers of parts as n-j1 and n-j2,
j1+j2 = j. Removing 1 from every part maps the partitions of n with exactly n-j1 parts onto the partitions of j1 with at
most n-j1 parts. If j <= floor(n/2) then j1 <= n-j1, so the bound on the number of parts is void and the count is p(j1). So
there are sum p(j1)p(j2) = A000712(j) pairs. QED  (For j = floor(n/2)+1 the bound excludes something, so the range is sharp.)

## Checks

check.py: published terms of all 365 entries against the definition (A126404 agrees after a shift by one: its offset should be 0);
Theorems 1 and 2 for d <= 9, n <= 9 and all bases up to 9d+2, 7614 exact tests, no failure. extra.py: all published terms of the
90 other entries; MacMahon's count against a direct count for small boxes.

## 5. The same argument for any connected graph: n X n arrays (18 entries A125530-A125547)

Let G be a finite connected graph with diameter D, and N(b) the number of maps f: V -> {0,...,b-1} with |f(u)-f(v)| <= d on every
edge. Up to an additive constant such maps form a finite set of classes; let F be their number. A class with range r contributes
max(0,b-r), so N(b+1)-N(b) is the number of classes with r <= b. Always r <= dD, and f(v) = d*dist(u,v), with u,v at distance D,
attains it. So N(b+1) = N(b)+F if and only if b >= dD. (Cycle: D = floor(n/2). Path: D = n-1.) For the n X n grid D = 2(n-1), which
is the range "base>=2.diff.(n-1)" of the entries, and F(n,diff) is by definition A068744(diff), A068745(diff), A068746(diff),
A068747(diff) for n = 3,4,5,6 (offset 0). For n = 2 the grid is a 4-cycle and F is the central coefficient of
(1+...+x^(2diff))^4 = (2diff+1)(8diff^2+8diff+3)/3 = A063496(diff+1) (offset 1). (Both sides are polynomials in diff of degree 3,
because the central coefficient is C(4diff+3,3)-4C(2diff+2,3); they agree at 9 points.) The entries print A068744(diff+1) etc.: an
index slip for n = 3..6, false as printed (n=3, diff=1, base=4: 1665, not 87825). This part is not in the Lean file.

## 6. Costas arrays (8 entries A170808-A170815)

Claim: for n <= 2m+2 the permutations of 1..n whose differences at every distance h <= m are distinct are the Costas arrays
(A008404). Proof. Suppose f(i+h)-f(i) = f(j+h)-f(j) with i < j and h > m. Put k = j-i. Then f(i+k)-f(i) = f(i+h+k)-f(i+h), a
repeated difference at distance k, and k <= n-1-h <= n-2-m <= m because j+h <= n and i >= 1. So a repetition at any distance forces one at a
distance <= m. QED

extra3.py checks parts 5 and 6: published terms for n <= 3 (grids) and n <= 8 (Costas) from the definition, the grid slope for
n = 3, diff = 1,2,3 on both sides of the threshold, and all published terms with n <= 2m+2 against A008404.
Only Theorems 1 and 2 are formalized in Lean; parts 2 to 6 are proved on paper plus exact integer computation.
