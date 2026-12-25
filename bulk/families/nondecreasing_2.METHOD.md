# Slice nondecreasing_2: proofs that are not plain transfer matrices

All transfer matrix models are described next to their code in nondecreasing_2.cpp. `exact` mode uses the same models; it only evaluates
a(n) exactly beyond the published terms when a polynomial claim needs more initial values than the OEIS lists. supp.py rewrites two kinds of
formula lines as "recurrence + initial values", which is equivalent to the formula:
* "for n mod m = r: a(n) = P_r(n)" (r=0..m-1, degree <= d): b(n)=P_{n mod m}(n) satisfies (E^m-1)^(d+1) b = 0, so a=b for n>=N0 iff a satisfies this
  recurrence from N0+m(d+1) on and a(n)=b(n) for n=N0..N0+m(d+1)-1.
* "a(n) = c*2^(n+s) + polynomial of degree d": the same with (E-2)(E-1)^(d+1).

## 1. Fixed shape, entries 0..n  (A229775, A229776, A229795-A229797, A250141-A250146)
Let the array have N cells and let the rule be invariant under strictly increasing maps f of the values. Then
a(n) = sum_{j=1..N} c_j binomial(n+1,j), c_j = number of valid arrays using exactly the values 1..j:
choose the set of j values that occur and relabel it by 1..j. So a(n) is a polynomial of degree <= N in n for all n>=0.
* Lexicographic comparison of rows or columns only compares entries with each other: invariant.
* The median of three terms commutes with f, so "medians nondecreasing" is invariant.
A published polynomial P of degree <= N with a(n)=P(n) at N+1 values of n is therefore equal to a(n) for all n>=0. The values a(n) are computed exactly
(for the lexicographic arrays column by column: state = last column and the set of adjacent row pairs that already differ).

## 2. Lattice points of nP  (A225311-A225315, A225346-A225352)
Row i of the m X n array is -1..-1,1..1 with p_i ones, 0<=p_i<=n, and row sum 2p_i-n. So a(n) = #(nP meet Z^m) with
P = {p in [0,1]^m : sum i p_i = T, (sum p_i = m/2)}, T=m(m+1)/4; dim P = d = m-1 (m-2), because (1/2,..,1/2) in P is interior to the cube.
* Ehrhart: a(n) is a quasi-polynomial for all n>=0. P has a triangulation without new vertices; its half-open simplices S contribute
  N_S(z)/prod_{v in S}(1-z^den(v)) to sum a(n)z^n. A primitive e-th root of unity is thus a pole of order at most the number of vertices v of one simplex
  with e | den(v); these are affinely independent, so the order is at most mu(e) = 1+dim aff{v vertex of P : e | den(v)}.
  Hence a(n) lies in the shift invariant space of functions on Z of dimension D = sum_e phi(e) mu(e) spanned by n^i w^n, w^e=1 primitive, i<mu(e).
* Vertices: m-c coordinates are 0 or 1 (c=1 or 2 equations), the other c are the unique solution of the equations. All are enumerated; ranks are exact (integers).
* Reciprocity (Macdonald): the quasi-polynomial at -n is (-1)^d times the number of p in Z^m with 1<=p_i<=n-1 and the equations for n. With p=q+1 these are
  the points for n-2, because sum i = 2T and sum 1 = 2(m/2). So a(-n) = (-1)^d a(n-2) for n>=2 and a(-1)=0.
* The defect a(n)-c1 a(n-1)-...-cr a(n-r) lies in the same space, so D consecutive zeros (n negative allowed) prove the recurrence for all n.

## 3. Sorted 0/1 lines with unbounded cross sums  (A266357, A266423, A266465, A266542, A266930, A266936, A233302)
Lines are the rows of an n X 3 matrix or the columns of a 3 X n matrix. They are sorted, so the matrix is given by the multiplicities m_v of the 8 possible lines,
sum m_v = t (t=n; t=n+1 for A233302, where the columns are sorted by the weighted sums 0,1,4,5,9,10,13,14, all different).
* Cross order: for adjacent positions j,j+1 the first present v with different bits there must have bits (0,1). Line sums: popcount monotone along the present v.
  Both depend only on the set V of present lines. Cross sums: g_j(m) = +-(s_{j+1}-s_j) >= 0, linear in m.
* a = sum over admissible V of #{m in Z_{>0}^V, sum=t, g>=0} = sum_V sum_{W subset V} (-1)^|V-W| #{m in Z_{>=0}^W, sum=t, g>=0}. For t>=1 each inner number is
  the Ehrhart function of the polytope {m in K, m=0 outside W, sum m=1}, K = {m>=0, g>=0}: a face of K cut by sum m=1. Its vertices are u/deg(u), u a primitive
  extreme ray of K, deg(u)=sum u_v, and den(u/deg u)=deg(u).
  As in section 2, a is for t>=1 annihilated by prod Phi_e(E)^mu(e), mu(e) = rank{u : e | deg(u)}; D = sum phi(e) mu(e) = 17 here.
* Extreme rays of K: supports of size 1, 2 (one g_j=0) or 3 (g_1=g_2=0). Extra non-extreme vectors would only enlarge D.
* a(t) is computed exactly for t<=N by adding the lines v=0..7 in order (state: t, the two cross sum differences, decided pairs, last popcount).
  D consecutive zero defects with all indices t>=1 prove the recurrence in the whole published range.

## Cross-checks and remarks
* Sections 2 and 3 were done twice: in nondecreasing_2.cpp (mode `ehrhart`) and in quasi.py + ehr.cpp / cone.py; vertices, D and all defects agree.
* A250628: the formulas by residue class of n are published without a range. They fail at n=1,2,3 (2111, 12332, 56241 instead of 2183, 12360, 56232) and hold for all n>3.
* A250726-A250728: supp.txt replaces the claims that prep.py read from the two "n mod 2 = r" lines as if they were valid for all n.
* A278547: the binomial formula of M. Englander is a polynomial of degree <= 11 like the proved one and agrees with a(n) at 28 consecutive n, so it holds for all n.
* A263794: A058187(n-1)+floor((n+3)/2) is annihilated by (E^2-1)^4, and so is a(n) by the proved recurrence; they agree at 52 consecutive n, so the formula of F. Zaludek holds for all n.
