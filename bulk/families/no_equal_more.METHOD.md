# no_equal_more: proofs that are not in the comments of no_equal_more.cpp

All models but one are exact finite automata; why each of them counts what the name says is written in front of the model in `no_equal_more.cpp` (T1-T8), and `tm.hpp` proves the recurrences. The exception is A194616.

## A194616 (T9): lower triangles of a 3X3 0..n array, no element equal to the average of its horizontal and vertical neighbours

Cells e=(0,0), a=(1,0), b=(1,1), c=(2,0), d=(2,1), f=(2,2), all values in 0..n; neighbours: e-a, a-b, a-c, b-d, c-d, d-f. The OEIS term is half of the number T(n) of all arrays with
e!=a, 3a!=e+b+c, 2b!=a+d, 2c!=a+d, 3d!=b+c+f, f!=d. The claimed recurrence is homogeneous, so it holds for T/2 exactly when it holds for T.

**Bound.** Let H_i be the linear form deg(i)*x_i - (sum of the neighbours of cell i). By inclusion-exclusion, T(n) = sum over I of (-1)^|I| * L_I(n), where L_I(n) is the number of integer points x in {0..n}^6 with
H_i(x)=0 for all i in I. The forms are homogeneous, so these are the integer points of n*P_I with P_I = {x in [0,1]^6 : H_i(x)=0, i in I}, a nonempty rational polytope (it contains 0) of dimension at most 6-rank(I).
Ehrhart's theorem: for all n>=0, L_I(n) is a quasi-polynomial of degree dim P_I whose period divides p_I, the least common multiple of the denominators of the coordinates of the vertices of P_I.
Hence L_I satisfies the linear recurrence with characteristic polynomial (x^{p_I}-1)^{7-rank(I)}, and T satisfies the one with characteristic polynomial
Q = product over d of Phi_d^{m_d}, m_d = max{7-rank(I) : d divides p_I}, for all n>=0. Let D = deg Q = sum of phi(d)*m_d.

**Vertices.** A vertex of P_I is the only solution of the equations H_i=0 (i in I) together with some coordinates fixed to 0 or 1. The program runs over all 64 sets I and all 3^6 choices "fixed to 0 / fixed to 1 / free",
keeps the systems with exactly one solution, that solution being in [0,1]^6, and takes the denominators. (Solutions that are found several times do no harm.) The p_I are 1, 2, 3, 4, 5, 6, 7 or 12.

**Check.** The defect e(n) = T(n) - sum c_i T(n-i) of the claimed recurrence (order 43, n>=44, only arguments >=1 occur) is a combination of shifts of T, so it satisfies the recurrence Q as well.
If e(n)=0 for D consecutive n, starting at the first claimed n, then e(n)=0 for all later n. The program counts T(n) directly and tests e(n)=0 at n=44..44+D-1 in exact integer arithmetic; it also compares T(n)/2 with every published term.

Direct count: with a, d fixed and q=b+c, the number of (b,c) with b,c != (a+d)/2 is w(q); e avoids the values a and 3a-q, f avoids d and 3d-q, so T(n) = sum over a,d,q of w(q)*(n+1-#{a,3a-q in 0..n, distinct})*(n+1-#{d,3d-q in 0..n, distinct}).

## Claims of the triangular arrays (T8)

The entries give two polynomials, "for n mod 2 = 0" and "for n mod 2 = 1"; the shared parser of the claims dropped the residue condition. `splitParity` restores it. For even n >= N0 the claim a(n)=p(n), deg p <= m, follows from
(1) a satisfies the recurrence with characteristic polynomial (x^2-1)^{m+1} for all n >= N0+2(m+1), and (2) a(n)=p(n) at the even n in N0..N0+2m+1; p satisfies the same recurrence on the even numbers. The same for odd n.

## Values beyond the published terms

Closed forms valid only from some N on are claims "recurrence + initial values", and some initial values lie behind the last published term. `farValues` compares them with start*M^(n-n0)*fin of the automaton,
modulo 61-bit primes whose product exceeds twice (a proved upper bound of a(n) + the claimed value), and drops the ones that agree; so equality is proved, not assumed.
