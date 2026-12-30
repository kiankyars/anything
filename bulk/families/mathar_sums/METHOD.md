# Conjectured P-recursive recurrences for hypergeometric terms and binomial sums (label mathar_sums)

**Claim type.** A published operator P = sum_{i=0..N} p_i(n) S^{-i} with p_i in Q[n] (S^{-1} a(n) = a(n-1)); to prove: (P a)(n) = 0
for all n >= n1. The starting point is always a formula of the entry that is not marked as conjectured (field `basis`):
a closed form, a single sum, a pair a(2n)=..., a(2n+1)=..., a defining recurrence, or a closed e.g.f. It is evaluated
exactly (integers / fractions, the usual convention binomial(u,v)=u(u-1)...(u-v+1)/v!, 0 for v<0) and compared with all published terms.
All computations are exact: rational numbers, Q[n], Q(n), Q(n)[k] with FLINT. No floating point is used.

**1. Hypergeometric terms.** Every term is written uniquely as R(n) * prod (A n)!^e * prod p^{A n} * (-1)^{s n}, R in Q(n), p prime.
Terms with the same factorials and powers are "similar"; a shift n -> n-i changes only R. So P applied to a sum of terms is, per
similarity class, one rational function. All of them being 0 proves P a = 0 wherever no denominator vanishes and no factorial has a
negative argument.

**2. Sums.** Let a(n) = sum_{k=lo(n)}^{hi(n)} F(n,k), F proper hypergeometric (polynomial * factorials of integer linear forms * powers).
For J = 0,1,2,... write F(n-i,k) = P_i(n,k) H(n,k) with polynomials P_i and one common term H, and solve, by linear algebra over Q(n),
Gosper's equation sum_i c_i(n) P_i(k) = q(k) X(k+1) - r(k) X(k) for the c_i and the polynomial X together (Zeilberger's algorithm).
The found identity is then *verified* as an identity in Q(n)[k]; how it was found does not matter. It says
sum_i c_i(n) F(n-i,k) = G(n,k+1) - G(n,k), G = r X H/c.
Put K1 = max_i lo(n-i), K2 = min_i hi(n-i). For k in [K1,K2] all F(n-i,k) are honest terms of the sums (it is checked, for all n >= n0, that the
upper binomial entries and the arguments of numerator factorials are >= 0 at both ends of the range, hence on all of it, these being linear forms). Summing over k in [K1,K2] gives
L a(n) := sum_i c_i(n) a(n-i) = G(n,K2+1) - G(n,K1) + (the finitely many terms F(n-i,k) outside [K1,K2]) =: h(n).
The boundary values of G are taken as limits k = K + eps, eps -> 0 (n fixed): the identity holds for meromorphic functions of k, each
F(n-i,k) is regular at the integers of [K1,K2], so if G is regular at K1 it is regular at all K1..K2+1 and the sum telescopes in the limit. The order in eps and
the leading coefficient are computed symbolically in n (1/m! contributes a zero for m<0, m! a pole with the known residue). So h is an explicit sum of
hypergeometric terms in n (usually 0). If hi contains floor(n/d), or if floors or halves occur in F, n (and k) are split into residue classes n = d m + r, and
everything is done with m; the subsequences a(d m + s) are then separate unknown functions.

**3. From L to the published P.** The values a(n), a(n-1), ... are reduced with L a = h (right division in the Ore algebra Q(n)<S^{-1}>) to J
consecutive values and explicit hypergeometric terms. If P a reduces to 0 (all coordinates 0 in Q(n)), then (P a)(n) = 0 for every n at which none of the
finitely many denominators vanishes and for which L a = h was shown. If P a =: b does not reduce to 0, then b(n), b(n+1), ... lie in a finite dimensional Q(n)-space, so
exact elimination gives sum_{r=0..R} m_r(n) b(n+r) = 0, m_R != 0; beyond the largest integer root of m_R, R consecutive zeros of b imply b = 0 (induction). In both cases
an explicit bound nb is computed (largest integer root of all denominators, all range conditions), and P a(n) = 0 is checked by exact evaluation for every n from offset + N up to at least nb+R. This closes the
finitely many remaining n; the note says where the recurrence fails for small n, if it does.

**4. Defining recurrences** a(n) = (polynomial) a(n-1) + ... + h(n) are used as L directly.

**5. Exponential generating functions** y = sum a(n) x^n/n! built from rational functions, rational powers, exp, log and modified Bessel functions I_k(c x): the monomials in these
functions span a Q(x)-module closed under d/dx (I0' = I1, I1' = I0 - I1/x, inner factor c). P a = 0 is the coefficient form of D y = 0, D = sum_i p_i(t) (t-i)(t-i-1)...(t-N+1) x^i with t = x d/dx.
D y is computed exactly in the module; if all coordinates vanish except a polynomial of degree d, then (P a)(n) = 0 for all n >= max(N,d+1), and again small n are checked directly.

**Transcriptions.** For a few entries (man.py, cls.py) the definition was transcribed by hand; the record gives the exact formula used. Walk counts (A025180, A026070, A026083, A026328, ...): the number of
walks from 0 to c with r steps from {-1,1} followed by n-r steps from {-1,0,1} is the coefficient of x^c in (x+1/x)^r (x+1+1/x)^(n-r), i.e. a fixed combination of trinomial coefficients
sum_k binomial(m,2k+j) binomial(2k+j,k); for walks that must stay >= 0 the reflection principle (reflection at -1) subtracts one more trinomial coefficient. Triangle diagonals (A049608, A055837, ...) use the
explicit formula or the generating function of the triangle's own entry.

**Entries whose text already reports a proof** are not in the result file; they are listed with the quoted text in already_proved_in_entry.jsonl.

**False claims.** P is applied to the published terms themselves; one n with a nonzero value refutes the formula as printed. If the formula becomes true after replacing a(n) by a(n+d) (the offset was changed
or a different offset was meant), the note says so.

Programs: zb.py (parser, terms), zb2.py (telescoping, boundary values, reduction), drive.py, drive2.py (definitions, residue classes, direct checks), gf.py (generating functions), export.py.
