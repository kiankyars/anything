# links_tilings: proofs that do not go through the generic automaton argument alone

## A. k nonattacking knights on the lower triangle of an n X n board (A194486-A194491)

T_n = {(i,j): 1<=j<=i<=n}. For cells u,v write u~v if u=v or a knight move joins them. The number of k-sets of pairwise nonattacking knights is

  a_k(n) = 1/k! * sum over (u_1..u_k) in T_n^k of prod_{i<j} (1-[u_i~u_j])
         = 1/k! * sum over set partitions pi of {1..k} of prod_{B in pi} W_|B|(n),

  W_m(n) = sum over (u_1..u_m) in T_n^m of sum over connected graphs G on {1..m} of prod_{ij in G} (-[u_i~u_j]).

Only tuples that are connected under ~ contribute to W_m, and the inner sum (Ursell function) does not change under translation.

Places of a shape S (finite set of cells (i,j)). Put e(S) = max i - min j - min(i-j). The translate by (a,b) lies in T_n iff b+min j>=1, a+max i<=n,
(a-b)+min(i-j)>=0. With b'=b+min j-1>=0 and a'=n-a-max i>=0 the last condition is a'+b' <= n-1-e(S). So there are C(n-e(S)+1,2) translates if
n>=e(S)-1 (0 at n=e-1 and n=e) and none for smaller n.

Bound for e. If S and S' share a cell p, e(S u S') <= e(S)+e(S'): measured from p, e is the sum of three nonnegative maxima (max i - p_i),
(p_j - min j), (p_i-p_j-min(i-j)). A pair joined by a knight move has e<=3 (the moves (2,1),(1,2) and their negatives give 2, (2,-1),(1,-2) and their
negatives give 3), a pair of equal cells has e=0. A connected m-tuple is a tree of m-1 such pairs, so e<=3(m-1).

Hence W_m(n) is a polynomial in n of degree <=2 for n>=3m-4, and a_k(n) is a polynomial of degree <=2k for n>=3k-4.

A recurrence a(n)=c1 a(n-1)+..+cr a(n-r) then has a defect that is a polynomial of degree <=2k for n>=3k-4+r; 2k+2 zeros in a row prove it from there on,
and the finitely many earlier n are checked one by one. All values a_k(n) used are computed exactly by the program (option --triangle-knights) from
  j a_j = sum_{m=1..j} W_m/(m-1)! a_(j-m)
where W_m is obtained by listing all connected sets of at most 7 cells (1, 4, 28, 234, ... fixed "polyknights") with all multiplicities. They agree with all published terms.

## B. Tours of T cells with a fixed finite set of moves

A tour is a sequence of T different cells; it is determined by its first cell and its shape. A shape with extents e_1,..,e_d (max-min in each coordinate)
has prod max(0,n-e_i) places on the n^d board. All shapes are enumerated by the program. So a(n) is exactly the sum of finitely many such products; the
program writes it as an automaton (chain D waits until n=max e_i, chain Z counts C(t,j)) and the generic engine proves the recurrence.

## C. "for n mod 4 = r" formulas in the knight-distance family (A253417 and others)

These lines are formulas for one residue class. They are not recurrences for all n; a claim taken from such a line as if it held for all n is a parser artefact.
