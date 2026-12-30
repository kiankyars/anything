# Slice rest_1: sequences proved without a transfer matrix (code: extras.py, exact integers only)

Everywhere: e(n) = a(n) - c1 a(n-1) - ... - cr a(n-r) is the defect of the published recurrence.

## Necklaces: A208536, A208537, A208545
k = 5 or 7 beads on a circle, neighbours (also last and first) different. The cycle C_k has (n-1)^k + (-1)^k (n-1) proper colourings.
k is prime, so a nontrivial rotation fixes only constant colourings, which are not proper. For odd k every reflection exchanges two adjacent beads, so it fixes no proper colouring.
By Burnside a(n) = ((n-1)^k-(n-1))/k, and with reversal allowed ((n-1)^k-(n-1))/(2k). This is a polynomial of degree k, e(n) is a polynomial of degree <= k, so k+1 zeros in a row prove the claim.

## A212802: Eulerian circuits in C_5 x C_n (directed cycles)
Every vertex has in- and outdegree 2, so by the BEST theorem the number is the number of arborescences towards a fixed root = (1/(5n)) * product of the nonzero eigenvalues
2 - z5^h - zn^k of the Laplacian. The eigenvalues with h=0 or k=0 multiply to 5n. Hence a(n) = prod_{h=1..4} prod_{k=1..n-1} (2-z5^h-zn^k) = prod_h ((2-z5^h)^n-1)/(1-z5^h) = (1/5) prod_h ((2-z5^h)^n-1)
(this is also the formula that defines the array A212801). Expanding the product gives a sum of 16 exponentials w^n, w = subset products of the four numbers 2-z5^h, valid for all n >= 1.
e(n) is a combination of the same 16 exponentials (n >= 17), so 16 zeros in a row prove the claim (Vandermonde).

## Right triangles with legs in ratio p:q in the square grid of R x R points, R = n+1: A190099 (1:2), A190102 (1:3), A189884 (1:4), A190112 (2:3)
gcd(p,q)=1, p<q. If u is the short leg (integer vector) then the long leg is +-(q/p) J u (J = rotation by 90 degrees); it is integral only if u = p(x,y) with integers x,y. So triangles up to translation
correspond to ((x,y) != 0, sign). The 8 symmetries of the square act on these data without fixed points (rotations move u, reflections change the sign), and they keep the number of positions in the square grid.
Representatives: x>=1, y>=0, sign +: vertices 0, (px,py), (-qy,qx), bounding box W = px+qy, H = max(py,qx). Therefore
a(n) = 8 * sum_{x>=1,y>=0} (R-W)+ (R-H)+.
The summands count the integer points (R,x,y,i,j), 0<=i<R-W, 0<=j<R-H, of two half-open rational cones of dimension 5 (qx>=py and qx<py). Extreme rays, with their smallest integer R-coordinate:
(x,y)=0: four rays with R=1; (1,0): R=q, two rays; (0,1): R=q, two rays; (p,q) (common wall): R=p^2+q^2, two rays; W=H (only in the first cone): (q,q-p), R=q^2, one ray (the primitive vector divides this one).
A triangulation without new rays and the half-open parallelepiped formula show: G(t) = sum a t^R has a denominator dividing D = (1-t)^4 (1-t^q)^2 (1-t^(q^2)) (1-t^(p^2+q^2))^2 and deg(G D) <= deg D.
If C is the reversed characteristic polynomial of the claim (degree r), then G C D is a polynomial of degree <= deg D + r. So the defects satisfy the recurrence D for R > deg D + r.
The program checks that all defects from the start of the claim up to n = 2 deg D + 2r + 10 vanish; they include deg D zeros in a row at and beyond that threshold, so all defects vanish.

## A167238: partitions of a 2n x 2 grid into 4 connected regions of area n
Write a partition as a list of rows (left label, right label), labels in order of first appearance. A region is connected if and only if its rows are consecutive and in two consecutive rows of the region it has a common column.
Group equal consecutive rows into runs. There are finitely many run patterns ("types"; the program lists 541, with at most 7 runs), and a partition is a type together with positive run lengths y_i
with sum_i y_i c(i,g) = n for g=1..4, c(i,g) = number of cells of region g in a row of run i. The columns of this system are 2 e_g or e_g+e_h, i.e. a graph with loops; every basic solution of "A y = (1,1,1,1), y >= 0"
lives on components with at most one (odd) cycle and is therefore half-integral. So for every type the number of solutions is either 0 for all n, or the number of lattice points in the relative interior of the n-th dilate of a polytope
with half-integral vertices, a quasi-polynomial of period dividing 2 and degree <= 7-1 = 6 for all n >= 1 (Ehrhart-Macdonald). So a(n), n>=1, satisfies the recurrence (x^2-1)^7 of order 14, the defects e(n), n>=6, too, and 14 zeros in a row prove the claim.

## A189894: isosceles right triangles in a grid of 2n x (n+1) points
With the right angle at 0 the legs are u and J u, and every triangle arises from exactly one u != 0. For u=(x,y), x>=1, y>=0 the bounding box is (x+y) x max(x,y); the four rotations of u give this box twice and the turned box twice. So
a(n) = 2 sum_{x>=1,y>=0} ( (2n-x-y)+ (n+1-max(x,y))+ + (2n-max(x,y))+ (n+1-x-y)+ ).
The summands count the integer points 0<=i<2n-W, 0<=j<=n-H (first sum) and 0<=i<2n-H, 0<=j<=n-W (second sum), again half-open rational cones in (n,x,y,i,j), split by x>=y and x<y.
Extreme rays, by their smallest integer n: (x,y)=0: n=1, four rays; (1,0) or (0,1): n=1, two rays (i=0 or 1, j=0); (1,1): first sum n=1, i=j=0, one ray; second sum n=2, i=0 or 3, j=0, two rays.
So the denominator divides D=(1-t)^7 (1-t^2)^2, degree 11, and the argument above applies: the defects satisfy the recurrence D for n > 11+r; the program checks all defects up to n=60.
