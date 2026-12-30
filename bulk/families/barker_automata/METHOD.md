# Formulas for cellular automata started from one ON cell: method and proof

Family: OEIS entries by Robert Price with conjectured formulas (mostly by Colin Barker). Starting point: always the NAME of the entry (rule number, one ON cell at stage 0). The published Mathematica programs fix the conventions: 5-celled rule: new cell = bit 2(N+S+E+W)+C of the code; stage n is read in the square [-n,n]^2; "origin to corner" etc. give the order of the digits. All published terms were compared with the exact values: every entry reported as PROVED agrees with all its published terms.

Notation. X(n,p) = state of cell p at time n; b(n) = background state (0 for even rules; for odd rules b(0)=0 and then constant 1 or period 2). Outside the light cone (|i|<=n in 1D, |x|+|y|<=n in 2D) the state is b(n).

## Step 1: a finite certificate for the pattern

By symmetry take x>=y>=0 in 2D. The map (n,x,y) -> (A,B,C) = (y, x-y, n-x-y) is a bijection from the light cone to N^3 (n = 2A+B+C). In 1D use (|i|, n-|i|) on each side.

**(a) Simple certificate** (cert.cpp, cert1.cpp). Find P (even) and K with X(..,v+P,..) = X(..,v,..) for every coordinate v>=K inside the box [0,B)^d, K+2P<B. *Claim: then it holds everywhere.* Let red(v)=v for v<K+P and K+((v-K) mod P) otherwise, and Y(A,B,C)=X(red A,red B,red C). In the box Y=X, so Y obeys the update rule there. The update of a cell uses cells whose coordinates differ by at most 2; if a coordinate is >=K+P+2, subtracting P changes neither the reduced coordinates nor the background involved (P is even), so the update equation at any point is one that was checked in the box. Hence Y has the right start and obeys the rule everywhere, and Y=X by induction on n.

**(b) Digit automaton** (digit1.cpp, digit2.cpp), for patterns with several fronts and for nested (fractal) patterns. A finite automaton that reads the binary digits of n,x,y (least significant first, two's complement for x,y) is guessed from a simulation and defines a function Y on N x Z^2. Proof that Y=X: (i) the output does not change when padding digits are read, so Y is well defined; (ii) Y(0,x,y)=1 only for x=y=0; (iii) Y(n+1,x,y)=f(Y(n,.)) for all n,x,y. For (iii) follow the automaton at the six points (n+1,x,y),(n,x,y),(n,x+-1,y),(n,x,y+-1) at once: after k digits all that matters is six states and six carries in {-1,0,1}; all reachable combinations (at most some 10^4) are listed, and the equation is checked in each of them for the last remaining arguments n=0, x,y in {0,-1}. Every (n,x,y) ends in such a case. Induction on n gives Y=X.
From the automaton, statements "X(p+(K+P)g+Q)=X(p+Kg+Q) for all p in a cone" are proved by the same exhaustive exploration for the pair of points. The light cone is cut into unimodular cones (rays (1,0),(2,1),(1,1),... ), and on each of them X is proved periodic in every coordinate from K on.

**(c) Partial description** (absint.cpp, absint2.cpp, absint3.cpp), when the interior is irregular but the axis or diagonal is not. Each class (red A, red B, red C) gets a value 0, 1 or "unknown". Start from the classes that are constant in a simulation, and replace a value by "unknown" whenever it is not forced by the update rule for all possible values of the unknown neighbours (mirror images are the same cell); repeat until nothing changes. By induction on n all remaining values are correct. Used only if all classes of the axis (A=0) or diagonal (B=0) remain. absint2/absint3 do this on 2 or 4 unimodular cones (fronts x=n/2, x+4y=n), with a box larger by the greatest change of a cone coordinate in one step.

## Step 2: from the pattern to an exact generating function

On a cone with generators g_1..g_d a digit or counting sum is a sum of h(u) w_1^{u_1}...w_d^{u_d}, where w_j is a monomial (base^e z^{n(g_j)}) and h is periodic in u_j from K on. So it is a rational function with denominator prod(1-w_j^P) and u_j-degree of the numerator at most K+P-1. Summing over the cones (each lattice point once; in 2D counts with weights 8,4,4,1 for the symmetry), adding the known background part, and multiplying by 1/(1-z) for partial sums or (1/z-1) for differences, gives a(z)=N(z)/D(z) with D explicit and an explicit bound b for deg N. The first b+1 exact terms then determine N exactly. All further simulated terms (up to n=260 or 420) were compared as a cross-check.

Stage 2^n-1: for (a) use the quasi-polynomial at 2^n-1. For (b) the sum over all x,y in [-2^n,2^n) is u M^n v, where M counts the transitions with n-digit 1; the row and column -2^n are background and are subtracted. So a(n) satisfies a recurrence of order at most dim+2.

## Step 3: the published formulas (exact arithmetic only)

G.f.: compare N*Dc with Nc*D as polynomials. Recurrence for n>k: D must divide N*Dc with quotient of degree <=k. Closed form: both sides satisfy known linear recurrences; equality is checked in exact arithmetic (in Q(i, sqrt 2, sqrt 5, ...)) from the claimed start for more terms than the sum of the orders, separately for even and odd n when the claim says so. For Stage 2^n-1 with (b) the same is done with the order bound dim+2. A claim is PROVED only for the range it states. If the range is wrong the claim is listed as FALSE together with the exact range in which it is true (126 recurrences of this kind start one or more terms too early).

## Second check

recheck.py and recheck2.py are separate plain Python programs that repeat the checks (a), (b) and (c); they confirmed all certificates of type (a), all automata, and all partial descriptions on the plain fan except rule 809 (too large for Python). Rules 213, 161 and 491 (type (c) on 2 or 4 cones) were checked by the C++ programs only.
