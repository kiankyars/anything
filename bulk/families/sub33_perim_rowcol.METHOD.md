# Formulas of the kind "for n mod m = r: a(n) = p(n) for n > K" (A259001 - A259005)

What is known first (proved with the engine tm.hpp, exact): the sequence satisfies a linear recurrence with integer
coefficients c_1..c_R for all n >= N. Put chi(x) = x^R - c_1 x^(R-1) - ... - c_R and S = N - R.

Bound on degree and period. The program divides (x^m - 1)^(D+1) by the monic polynomial chi with exact integer arithmetic
and takes the smallest D for which the remainder is 0. Let E be the shift, (E a)(n) = a(n+1). The recurrence says
(chi(E) a)(n) = 0 for all n >= S. As (x^m - 1)^(D+1) = chi(x) q(x) with an integer polynomial q, also
((E^m - 1)^(D+1) a)(n) = 0 for all n >= S. For fixed r the numbers b(t) = a(n0 + m t), n0 >= S, n0 = r mod m, therefore have
vanishing (D+1)-st differences, so b(t) is a polynomial of degree <= D in t. So for n >= S the sequence is a quasi-polynomial
of degree <= D with period dividing m.

Finite check. Let p be a polynomial of degree e. Then a(n) - p(n) on the class r mod m, n >= max(S, K+1), is a polynomial of
degree <= max(D, e); it is 0 as soon as it is 0 at max(D, e) + 1 members of the class. The program checks the first
max(D, e) + 1 members >= max(S, K+1) and also every member between K and S one by one. The values a(n) are exact
(128-bit integers with an overflow test) and come from the transfer matrix, not from the recurrence.

Generating functions "a(n) has g.f. P(x)/Q(x)", Q(0) = +-1, offset 1: with a(m) = 0 for m < 1 the statement is
sum_i q_i a(n-i) = p_n for all n >= 0. For n <= L = max(deg P, deg Q) this is checked with exact terms from the transfer
matrix; for n > L the right side is 0 and the statement is a linear recurrence for all n >= L+1, proved with the engine.
