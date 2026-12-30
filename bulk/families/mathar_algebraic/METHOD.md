# Method (family mathar_algebraic)

**Claim type.** For a sequence a(n), n >= o, a recurrence  sum_k p_k(n) a(n-k) = 0  with polynomials p_k. Convention: a(m)=0 for m<o; only n with all indices >= o are counted as instances.

**Starting point.** An unconditional line of the entry (NAME, formula, or comment; lines that contain "conjecture", "empirical", "apparently", "guess", ..., or stand in a block headed by such a word are not used) that gives the o.g.f. or e.g.f. y(x): an explicit expression, an algebraic equation for y, or an expression in an auxiliary function g given by an algebraic equation. The expression is expanded as a power series with exact rational arithmetic (`ser.py`) and compared with all published terms; the reading of the formula is accepted only if they agree (deviations are stated in the note).

**Step 1: the operator.** With theta = x d/dx, x^k p_k(theta+k) y = sum_n p_k(n) a(n-k) x^n. Hence for an o.g.f.

  L y := sum_k x^k p_k(theta+k) y = sum_n [ sum_k p_k(n) a(n-k) ] x^n.   (1)

For an e.g.f. y = sum a(n) x^n/n! and K the largest k,

  L y := sum_k p_k(theta+K) D^(K-k) y = sum_m [ sum_k p_k(m+K) a(m+K-k) ] x^m/m!.   (2)

So L y is, term by term, the defect of the recurrence. If L y is a (Laurent) polynomial, the recurrence holds for every n outside its finitely many exponents, and these exponents are exactly the exceptional n. Conversely the coefficients of L y show every failure. The p_k(theta+k) are rewritten in the basis x^j D^j (falling factorials), so only y, y', ..., y^(J) are needed. An inhomogeneous part q(n) is added as the rational function sum q(n) x^n.

**Step 2: exact computation of L y** (`core.py`, `ev.py`). Let K = Q(x)[t_1]/(f_1)...[t_r]/(f_r), a tower in which each t_i is a radical (t^m = c) or a root of a polynomial over the previous level; elements are vectors of rational functions over Q in lowest terms. The derivation is t' = c'/(m c) t for radicals and t' = -(d/dx f)(t)/f_t(t) in general. Over K there are further generators with known derivative: exp(u) (g' = u' g, rational powers allowed), log u, integral_0^x h, arcsin, arctan; the pairs I_0(u), I_1(u) and J_0(u), J_1(u); and for pFq(a;b;u) the functions F, theta F, ..., theta^(m-1) F with theta^m F taken from the hypergeometric equation (contiguous functions are expressed through one base function by F(a+1) = (theta+a)/a F, F(b-1) = (theta+b-1)/(b-1) F).
*Why this is a proof.* Let R be this ring. Sending each generator to the actual power series (the branch fixed by the expression; signs of square roots are fixed by the exact leading coefficient) is a homomorphism of differential rings from R to Laurent series over Q (or Q(i)), because every relation and every derivative rule used is a true identity for these series. Therefore, if the normal form of L y in R is a Laurent polynomial in x, then the series L y is that polynomial. Nothing is needed about R being a field or the generators being independent: a hidden relation could only make the test fail (status OPEN), never succeed wrongly. No floating point number and no truncated series enters this step.

For an algebraic equation P(x,y)=0 the polynomial is factored over Q; the factor f that belongs to the sequence is the only one that vanishes on the published initial terms to their full order (the true series is a root of some factor, and the others are excluded by a nonzero coefficient). The computation then takes place in Q(x)[t]/(f), so it holds for every root of f, in particular for the right branch. For a reversion y of F with Q(x,F)=0 one uses Q(y,x)=0. If the equation has coefficients in a quadratic extension, the norm to Q(x) is taken first.

**Step 3: small n.** The exponents of the polynomial L y give the exceptional n; "holds for all n >= N" in the notes is read off from them. As a cross-check the recurrence is also evaluated on the independently computed series for all n covered by the published terms; exceptions must coincide with the exponents (they always did).

**False claims.** If L y is not a polynomial, the recurrence is evaluated on the exact terms; status FALSE is given only with explicit counterexamples that already occur in the published terms. The notes say whether the recurrence becomes true (and is proved by the same method) after an index shift.

**Sequences given by a quadratic convolution** (names "a(n+1)=sum(a(p)*a(n-p)+k,p=0..n)+l for n>=1, a(0)=a0, a(1)=a1", `extra.py`). Multiply by x^(n+1) and sum over n>=1: with y = sum a(n)x^n, y - a0 - a1 x = x(y^2 - a0^2) + sum_{m>=2}(k m + l)x^m, and the last sum is (k+l)x^2/(1-x) + k x^2/(1-x)^2. This equation is used; the terms were recomputed from the name.

**Hand translated formulas** (`extras.txt`, `extras2.txt`): rewritten forms of the quoted line, e.g. sqrt(pi)/2 erf(u) = int exp(-u^2) du, arccos(1-2s^2) = 2 arcsin s, a periodic continued fraction as its fixed-point equation, (2/sqrt 3) sin(arcsin(3 sqrt 3 x/2)/3) = reversion of x(1-x^2), K(k) = (pi/2) 2F1(1/2,1/2;1;k^2), E(k) = (pi/2) 2F1(-1/2,1/2;1;k^2). (With erf, K, E the factor pi cancels in every formula used.)

**Consequences of another recurrence** (`recrec.py`; method text "consequence of the recurrence in the basis line"). Some entries contain an unconditional recurrence R of order r, valid for n >= v. For n >= v the vectors a(n-1),...,a(n-r),1 are a basis of a Q(n)-module on which the shift acts by R. The defect b(m) of the conjectured recurrence is a vector in this module. If it is 0, the claim holds for all m >= v, and smaller m are checked on the terms. Otherwise linear algebra over Q(n) gives a recurrence b(m+J) = sum r_j(m) b(m+j); beyond the largest integer pole of all rational functions that occur, J vanishing initial values (exact, from the terms) imply b = 0; smaller m are checked directly. These results are as good as the quoted recurrence line.

**Additions.** (a) If a pFq has a numerator parameter 1, it cancels n!, and F satisfies the lower order inhomogeneous equation prod_j(theta+b_j-1) F = z prod_{i, one a_i=1 left out}(theta+a_i) F + prod_j(b_j-1); this form is used then. (b) Bisections: if b is the coefficient sequence of an even or odd function and a(n)=b(2n+c), the recurrence sum p_k(n)a(n-k)=0 is the recurrence sum_k p_k((m-c)/2) b(m-2k)=0 at m=2n+c; at the other parity all terms are 0, so step 1 applies to b (`bisect.py`). (c) More hand translated formulas are in `extras4.txt`, `extras5.txt`; the derivation of each generating function that is not literally the quoted line is given in the field "note" of the result (`deriv.json`).

**What was excluded.** Entries whose text or links already contain a proof or a verification of the conjecture (list SKIP in `writeout.py`) are not in the output. `validate.py` re-evaluates every printed recurrence on the published terms for all n >= N inside the data and confirms the listed exceptions.

**Scope of the word "proved".** Each result is relative to the quoted basis line of the entry. The method text says when that line is a published recurrence rather than a generating function.
