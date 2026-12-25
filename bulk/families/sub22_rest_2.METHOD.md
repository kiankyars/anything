# Slice sub22_rest_2: methods

## 1. Transfer matrix (sub22_rest_2.cpp)
The automaton is described at the top of sub22_rest_2.cpp. It places one cell per step; K steps give one row. The recurrence is proved by the engine tm.hpp.
Nothing is fitted: the rule is read from the name, and every published term from the first n on is reproduced.

## 2. Polynomial claims with support points beyond the published terms (A226868, A227254, A227556, A227639)
The claim "a(n) = P(n) for n > B", deg P = D, is the recurrence of order D+1 with characteristic polynomial (x-1)^(D+1) for n >= B+D+2 (proved by the engine)
plus the D+1 values n = B+1..B+D+1. Values that OEIS does not list are computed from the automaton and compared with P modulo 8 primes of 61 bits
(product > 2^487; all values are below 3^(4*32) < 2^203).

## 3. Claims for one residue class of n (A253392..A253396, residue.py)
The recurrence R of order r (claim 0) is proved for all n >= N. The claimed quasi-polynomial Q (period 2, degree <= D) satisfies R for all n: the defect of Q
is again a quasi-polynomial of period 2 and degree <= D, and it is 0 at 2(D+1) consecutive n. Q(n) = a(n) for r consecutive n below N, so Q(n) = a(n) for all later n;
the remaining small n of the claimed range are compared one by one.

## 4. Square arrays and fixed arrays 0..n with idempotent 2X2 blocks (A224543, A224659..A224664, A224666..A224668; diagonal.py)
A block [a b; c d] of nonnegative integers is idempotent iff: trace 0 and all entries 0; or a=d=1, b=c=0; or {a,d}={0,1} and at least one of b, c is 0 (the other is arbitrary).
(From b(a+d)=b, c(a+d)=c, a^2+bc=a, d^2+bc=d: b or c nonzero gives a+d=1, then bc=a-a^2=0.) So diagonal entries of blocks are 0 or 1. In an N x K array with N,K>=3 every cell
is a diagonal entry of some block except the upper right and the lower left corner. Only these two cells can be larger than 1, and for them only "zero or not zero" matters.
Hence the number of arrays with entries 0..n is A + B n + C n^2 for all n>=1 (two cells, n nonzero values each). This proves A224666..A224668 from the values n=1,2,3.

STRUCTURE. Let a cell (i,j) in the interior (1<i<N, 1<j<K) be 1. The four blocks around it say: exactly one of W,S is 1; exactly one of N,E is 1; not both E,S; not both N,W.
So either W=E=1, N=S=0, or N=S=1, W=E=0. In the first case the interior neighbours left and right are again interior ones of the first kind (their E or W neighbour is 1),
so row i is full of ones; in the second case column j is full of ones. Full interior rows and full interior columns cannot both occur (they would cross in an interior cell),
and two neighbouring rows cannot both be full (a block of four ones is not idempotent). So the interior is (Z) zero, or (H) a nonempty set of full rows, no two adjacent, or (V) the same for columns.

BORDER. Next to a full row the neighbouring rows are 0 in all K cells, because a block with lower row 11 must be 00/11 and one with upper row 11 must be 11/00.
Where the interior neighbours are 0, the allowed blocks give: the first row is 1^p 0^* on columns 2..K-1, the last row 0^* 1^t, the first column 1^u 0^* downwards on rows 2..N-1, the last column 0^* 1^s.
Between two full rows the border cells are therefore all 0 (the run would have to start next to a full row).
Case H with first full row x>=2: rows above it can be filled in top(2)=1 or, for x>=3, top(x) = K+x-3+n ways:
upper left cell 0: everything 0 (1 way); upper left cell 1: nothing else (1), or a run of p=1..K-1 further ones in row 1 (p=K-1 reaches the corner, which has n values: K-2+n ways), or a run of 1..x-3 ones
down the first column (it must end before the zero row x-1). By the half-turn symmetry of the rule the part below the last full row has top(N+1-x') ways. The rows between the first and the last
full row, at distance d, can be chosen in F(d) ways: F(0)=1, F(1)=0, F(d)=F(d-1)+F(d-2) (no two adjacent). So H(N,K) = sum over x,y>=2, x+y<=N+1 of F(N+1-x-y) top(x) top(y), and V(N,K)=H(K,N) by transposition.
Case Z: E(N,K) = sum over (p,u) and (t,s) of the corner weights: upper left (p,u)=(0,0): 2, exactly one positive: 1, both positive: 0; the same for (t,s) at the lower right; upper right corner: its block has
diagonal [p=K-2], [s=N-2], so 1+n values if exactly one holds and 1 value otherwise; the same at the lower left with [u=N-2], [t=K-2].
T(N,K) = E(N,K)+H(N,K)+H(K,N) for N,K>=3. (Test in diagonal.py: equal to the transfer matrix values for N=K=3..8, n=1..3, to brute force on rectangles, and to all published terms.)

DIAGONAL. For N,K>=3, E is a polynomial of degree <=2 in N=K. The generating function of H(.,L) for fixed L is z^4 P^2/((1-z)^3 (1-z-z^2)) at z^(N+1), with P=(1-z)^2+z(L+n)(1-z)+z^2 of degree 2 in z and degree 1 in L.
The numerator has degree 8 and the denominator degree 5, so for N+1>=4 H(N,L) = sum_{k<=2} L^k (polynomial of degree <=2 in N + combination of phi^N, psi^N). With L=N, T(N,N) lies for all N>=3 in the kernel of
(x-1)^5 (x^2-x-1)^3, order 11. The defect of a claimed recurrence lies in the same kernel as soon as all indices are >=3, so 11 zeros in a row prove it for all later n; diagonal.py tests more than 50 consecutive n and all earlier n of the claimed range.

## 5. Square arrays with "minimum plus upper median = lower median plus maximum" (A235876, A235885; diagonal.py)
min+um = lm+max with min<=lm<=um<=max forces lm=min and um=max: the block consists of two equal pairs (or four equal entries). Let r be a row and s the next one. If r_j != r_(j+1) then {s_j,s_(j+1)}={r_j,r_(j+1)};
if r_j=r_(j+1) then s_j=s_(j+1). So a constant row is followed by any of the q constant rows. For a row that is not constant, take a place with r_j != r_(j+1): either s agrees with r there, and then s=r everywhere,
or s exchanges the two values there; the exchange carries over to the next change of value r_m != r_(m+1) only if {r_m,r_(m+1)} is the same pair, so it is possible exactly if r has exactly two different values, and then s is r with the two values exchanged.
So for N rows and K columns: T = q^N + C(q,2)(2^K-2) 2^(N-1) + (q^K - q - C(q,2)(2^K-2)). With N=K=n+1: a(n) = 2 q^(n+1) - q + q(q-1)(2^n-1)^2.
All bases 1, 2, 4, q are roots of the characteristic polynomials of the claims: (x-1)(x-2)(x-3)(x-4) for q=3, (x-1)(x-2)(x-4) for q=4.

## 6. A236647: the published recurrence is cut off
The published line ends with 12746672*a(n-34). It fails at n=35 (true value 470259440232820855339223326337397112, formula 470259440232820855339223326192312504). The true recurrence has the same first 34 coefficients and
four more terms, +1733120*a(n-35) +12956032*a(n-36) +5889024*a(n-37) -243712*a(n-38), for n>39 (proved by the engine; chk236647.py is an independent program that confirms it for n<=80).
