# plouffe_products: proving Plouffe's e^Pi-base identities for eta products

**Claims.** Each claim has the form Sum_n a(n) exp(-kappa n Pi) = R, with kappa = 1 or 2. R is a product of rational powers of rationals, of Pi, of exp(Pi) and of Gamma(k/N), possibly with sums of radicals such as (5-5^(1/2))^14. The constant entries say "Decimal expansion of R. Equals Sum_k A(k)/exp(k Pi)". This is the same identity, and the same proof covers both.

**Step 1: starting point (basis.py, qp.py).**
- For each sequence, take a line of the entry that is not marked empirical or conjectured. In order of preference: the NAME, then an F or C line.
- Parse it exactly into C * x^s * Prod_{n>=1} (1-x^n)^{c(n)}, where c is periodic with period N. Supported forms: eta(q^d), phi, psi, chi, f(-x), f(a,b), theta_2/3/4, Product_{k>=1}(1 +- x^(ak+b))^e, "Euler transform of period N sequence", partitions into k kinds, k-cores, sums of squares or triangular numbers, and diagonal quadratic forms.
- Each of these is a classical, exact product identity. Jacobi triple product: phi = E2^5/(E1^2 E4^2), psi = E2^2/E1, f(-x) = E1, and so on, with E_d = Prod (1-x^(dn)).
- Solve c(n) = Sum_{d | gcd(n,N)} r_d to get an eta quotient Prod E_d^{r_d}.
- Expand the product exactly, using integer arithmetic and the logarithmic-derivative recurrence. Compare it with **all** published terms (S/T/U lines). Only an exact match is accepted, and this also fixes the true power of x (offset plus the first nonzero index).

**Step 2: exact left side (prove.py).**
- With q = exp(-kappa Pi), Prod_n (1-q^(dn)) = q^(-d/24) eta(i kappa d/2). So the left side is C q^(s - Sum d r_d/24) Prod eta(i r)^{r_d}.
- For r >= 1 (and eta(i/r) = r^(1/2) eta(i r) otherwise) write r = a/b in lowest terms. Then eta(i) = Pi^(1/4)/(2^(1/2) Gamma(3/4)) and eta(r i)^24 = a^(-12) Phi(r) Delta(i), where Phi(r) = a^12 Delta(r i)/Delta(i).
- Phi(r) is a root of P_n(X) = Prod_M (X - a'^12 Delta(M i)/Delta(i)). Here n = ab and M runs over the primitive matrices [[a',b'],[0,d]] with a'd = n and 0 <= b' < d.
- SL2(Z) permutes these functions; the automorphy factors work out to (n/d')^12. Their q-expansions have coefficients in Z[zeta_n], and Galois permutes the b'. So the symmetric functions are integer polynomials in j, and since j(i) = 1728, **P_n has integer coefficients**.
- We compute P_n from certified ball enclosures of its roots and accept a coefficient only when its ball contains a unique integer, at radius below 1/4. Because the coefficients are known in advance to be integers, this rounding is rigorous.
- We factor P_n over Z. The minimal polynomial of Phi(r) is the unique factor whose certified value at the ball for Phi(r) contains 0. If several factors do, the precision is raised.
- Result: the left side equals sign * Pi^a * Gamma(3/4)^b * exp(c Pi) * (product of rational powers of primes and of the algebraic numbers Phi(r)).

**Step 3: right side.**
- The right side is parsed exactly. Gamma(x) for any rational x is shifted into (0,1) by Gamma(x+1) = x Gamma(x).
- All Gamma(k/N) are then eliminated by linear algebra over Q, using two classical relations:
  - reflection: Gamma(x)Gamma(1-x) = Pi/sin(Pi x);
  - Gauss multiplication: Prod_j Gamma(x+j/p) = (2Pi)^((p-1)/2) p^(1/2-px) Gamma(px), for primes p | N.
- The elimination target is Gamma(3/4) alone. sin(Pi k/N) is kept as the algebraic integer 2 sin(Pi k/N), which lies in Q(zeta_4N)^+.
- If something does not reduce, the item is reported as not handled. It is never guessed.

**Step 4: decision.**
- Let alpha = LHS/RHS.
- **FALSE**: a certified enclosure of alpha, computed directly from the unreduced expressions, excludes 1. This is a complete disproof.
- Otherwise, after reduction, the exponents of Pi, exp(Pi) and Gamma(3/4) must cancel exactly. If they do not, the item is not called PROVED.
- What remains is a positive real algebraic alpha. Let M be the lcm of the exponent denominators, so that beta = alpha^M lies in a field K. The degree D of K is bounded by the product of: the radical degrees, deg Phi(r), and phi(S)/2 for the cyclotomic part.
- The Weil height of beta is bounded above by h, using h(xy) <= h(x)+h(y), h(x^e) = |e| h(x), h(sum of k terms) <= sum of heights + log k, h(Phi(r)) <= log||f||_2/deg f (Mahler measure), and h(2 sin) <= log 2.
- **Liouville's inequality** (product formula): any nonzero gamma in K satisfies |gamma| >= exp(-D h(gamma)). Apply it to gamma = beta - 1, with h(beta-1) <= h + log 2.
- So if a certified ball shows |beta - 1| < exp(-D(h + log 2)), then beta = 1. Since alpha > 0 is real, alpha = 1. This is the **PROVED** case.
- Every step is exact or uses certified ball arithmetic (python-flint / Arb). Floating point appears only in the cross-checks: the partial sum of the published terms.

**Offsets.**
- For sequences with offset 1, or with a q^k prefactor, Plouffe sums the listed terms from index 0. As written with the OEIS offset, LHS/RHS = exp(-k Pi) exactly, so the literal claim is FALSE.
- For each such case the re-indexed identity Sum_j a(j+k) exp(-j Pi) = R is also proved, and this is stated in the note.
- Claims whose sum starts after the first nonzero term are left OPEN.
- Items where the Liouville precision would exceed 160000 bits (degree up to 4096) are left OPEN as HEAVY.
