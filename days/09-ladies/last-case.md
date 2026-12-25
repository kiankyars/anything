# The last opening: no full dance begins with K

A second proof of section 7 of [complete.md](complete.md), written independently of it.

Notation as in [proof.md](proof.md): m = n-1, squares (r,c) with 0 <= r,c <= m. A *full dance* is a set of 2m queens in which every queen has
exactly two *hands* (a hand = the nearest other queen in one of the eight directions). By Theorem 1 there, a full dance has exactly four empty lines
(line = row, column or diagonal; the one-square diagonals in the corners count).

K is this set of 13 queens in the four 4 x 4 corner blocks (rows 0-3 or m-3..m, columns 0-3 or m-3..m):

    (0,0); (0,1), (1,m), (m,m-1), (m-1,0), (1,m-1); (m,2), (m-2,m); (m,3), (0,m-3), (3,0), (m-3,m), (m-1,m-3).

**Theorem K.** Let m >= 8. There is no full dance whose queens in the four corner blocks are exactly those of K.

(For m = 7 the four blocks are the whole board, and 13 queens are not 2m = 14. Turned and mirrored copies of K are excluded with K.)

The proof is by hand. Suppose there is such a dance.

## 0. Words

For a queen let d <= y be her distance to the nearest horizontal edge and her distance to the nearest vertical edge, in order of size. She is an *edge queen* if d = 0, otherwise a *ball*.
A diagonal has a distance to the nearest corner (of its own direction) and a distance to the main diagonal parallel to it: for r+c = s these are min(s,2m-s) and |s-m|, for r-c = t they are m-|t| and |t|. The two add up to m. It is *short* if the first is < m/2 (this is
its class), *long* if the second is < m/2 (this is its class), and *middle* if both are m/2. The class of a row or column is its distance to the nearest parallel edge.
System A: the short and the middle diagonals r+c = const and the long diagonals r-c = const. System B: the short and the middle r-c = const and the long r+c = const.

A queen (d,y) with d <= y < m/2 lies on r-c = -(y-d), long of class y-d (her *first* diagonal), and on r+c = y+d (her *second* diagonal): short of class y+d if y+d < m/2, middle if y+d = m/2,
long of class m-y-d if y+d > m/2. All other positions with y < m/2 arise by turning and mirroring; so this holds for them too, and first and second diagonal belong to the same system if y+d <= m/2. If y+d > m/2, both are long and belong to different systems.

Class x (1 <= x < m/2) has twelve lines: four rows/columns, four short and four long diagonals (two of A and two of B each). An edge queen with y = x lies on one short diagonal,
one long diagonal and one row or column of class x, and on the edge. Her short and her long diagonal belong to the same system.

## 1. What K gives

(a) *The four empty lines are known.* The corners (0,m), (m,0), (m,m) and the diagonal r+c = 2 are empty. So **every other row, column and diagonal holds at least one queen.** Two of the four empty ones are in A
((m,m) and r+c = 2), two in B. All four are short (classes 0, 0, 0, 2). So no row, no column, no long and no middle diagonal is empty.

(b) *Eleven of the 13 queens have both hands on rows and columns.* (0,0): right (0,1), down (3,0). (0,1): left (0,0), right (towards (0,m-3)). (1,m): left (1,m-1), down (towards (m-3,m)). (m,m-1): left (towards (m,3)), up (towards (1,m-1)).
(m-1,0): up (towards (3,0)), right (towards (m-1,m-3)). (1,m-1): right (1,m), down (towards (m,m-1)). (m,3): left (m,2), right (towards (m,m-1)). (0,m-3): left (towards (0,1)), down (towards (m-1,m-3)).
(3,0): up (0,0), down (towards (m-1,0)). (m-3,m): down (m-2,m), up (towards (1,m)). (m-1,m-3): left (towards (m-1,0)), up (towards (0,m-3)). ("Towards" = there is a queen in this direction, perhaps a nearer one.)
So these eleven are alone on their diagonals. The other two, (m,2) and (m-2,m), have one hand on their edge ((m,3), (m-3,m)) and one that we do not know.

(c) *Long diagonals of class <= 3.* Class 0: r=c is taken by (0,0), r+c=m by (1,m-1). Class 1: (0,1), (1,m), (m,m-1), (m-1,0) take all four. Class 3: (m,3), (0,m-3), (3,0), (m-3,m) take all four. Class 2: r-c = 2 is taken by (m-1,m-3).
All these queens are alone there by (b). So **a queen that is not in K and lies on a long diagonal of class <= 3 lies on one of class 2** (on r+c = m-2, or on r+c = m+2 together with (m,2), or on r-c = -2 together with (m-2,m)).

(d) *Edge queens further inside.* On each edge there are queens of K at a distance <= 3 from both ends (top (0,1) and (0,m-3); bottom (m,3) and (m,m-1); left (3,0) and (m-1,0); right (1,m) and (m-3,m)).
So an edge queen that is not in K stands between two queens and has both hands on her edge. **She is alone on her two diagonals and on the row or column that leads away from her edge.**

(e) Every queen outside K has y >= 4, because the corner blocks are the squares with y <= 3. The only ball of K with y+d > 3 is (m-1,m-3), with d = 1, y = 3, y+d = 4 (system A). The other ball, (1,m-1), has y+d = 2.
On every short diagonal of class 1, 2, 3 except r+c = 2 there is exactly one queen (K has them all, since y+d <= 3 implies y <= 3), and also exactly one on the corner square (0,0).

## 2. One class, 4 <= x < m/2

Let P be the set of edge queens with y = x. By 1(d) they are alone on their lines of class x, so they take |P| different short diagonals, |P| different long ones and |P| different rows/columns of class x. Let k = 4-|P|.
By 1(a) the k short diagonals and the k long diagonals of class x that are left are not empty; they hold balls only, because an edge queen on a short or long diagonal of class x has y = x and so belongs to P. So:

(i) *If k = 0, no ball lies on any of the twelve lines of class x.*
(ii) *If some ball lies on one of the twelve lines of class x, then k >= 1, and there is a ball with y+d = x* (on a short diagonal that is left).
(iii) In each system the number of short diagonals that are left equals the number of long diagonals that are left (every edge queen takes one of each in the same system).

**Lemma 1 (even numbers).** (1) Let 4 <= x < m/2. If some ball lies on one of the twelve lines of class x, then x is even. (2) Every ball outside K with y < m/2 has an even y and an even d.
*Proof.* (1) By induction on x. By (ii) there is a ball with y'+d' = x. If she is in K, x = 4 by 1(e). Otherwise 4 <= y' < x, she lies on a row or column of class y', so y' is even by induction.
Her first diagonal is long of class y'-d'. If y'-d' >= 4 it is even by induction. If y'-d' <= 3, it is 2 by 1(c). So d' is even, and x = y'+d' is even.
(2) She lies on a row or column of class y >= 4, so y is even by (1). Her first diagonal is long of class y-d. If y-d >= 4 it is even by (1). If y-d <= 3 it is 2 by 1(c). []

(Only section 3 uses this lemma.)

## 3. m odd

Then y < m/2 for all queens.

*No queen has a long second diagonal.* Suppose y+d > m/2 for some queen. She is not an edge queen, and not in K (there y+d <= 4 <= m/2). Her second diagonal is long of class z = m-y-d, and z is odd by Lemma 1. If z >= 4, a ball lies on a line of class z, so z is even by Lemma 1 (1), contradiction.
If z <= 3, then z = 2 by 1(c), contradiction.

So every queen lies on exactly one long and exactly one short diagonal. There are 2m long diagonals (including the two main ones), none is empty, and there are 2m queens. So every long diagonal holds exactly one queen. There are 2m+2 short diagonals, four are empty. So the 2m queens stand on only 2m-2 short diagonals, and some short diagonal holds two or more queens.
Let x be the smallest class with a short diagonal that holds two or more queens. By 1(e) x >= 4, by 1(d) they are balls, with y+d = x, y-d <= x-2, all in the same system, say A. (For B the count is the same.)
The long A-diagonals of class <= x-1 are 2x-1 in number and hold 2x-1 queens. The short A-diagonals of class <= x-1 are 2x in number, two are empty, the others hold one queen each: 2x-2 queens. Each of these 2x-2 queens also lies on a long A-diagonal of class y-d <= x-1.
So only one queen lies on a long A-diagonal of class <= x-1 without lying on a short A-diagonal of class <= x-1. But the two balls above are two such queens. Contradiction.

*A shorter end, found by a referee.* No queen has a long second diagonal. Let x be the largest class, 4 <= x < m/2, with a ball on one of its lines (class 4 is one). By (ii) and (iii) a long diagonal of class x is left. It holds a ball with y-d = x, so y > x, and she lies on a line of class y. Contradiction.

## 4. m even: the middle

M = m/2 >= 4. Middle lines: row M, column M, and the four middle diagonals r+c = M, r+c = 3M (system A), c-r = M, r-c = M (system B). By 1(a) none of the six is empty.
The queens on middle diagonals are the four *midpoints* (0,M), (M,0), (M,m), (m,M) (each on one of A and one of B) and the balls with y+d = M.

By 1(d) a midpoint queen is alone on her middle row or column and on her two middle diagonals. Any two midpoints share one of these lines. So there is **at most one midpoint queen.** She takes one middle diagonal of A and one of B. So there is a ball alpha on a middle diagonal of A and a ball beta on one of B.
And there is a queen mu on row M or column M who is not a midpoint: the midpoint queen, if there is one, takes only one of these two lines. mu is not on the centre square, because r=c holds only (0,0). So mu has y = M, 1 <= d < M, and her two diagonals are both long, of the same class M-d, one in A and one in B.

For x < M let f_A(x) be the number of queens that lie on a long A-diagonal of class <= x, but not on a short A-diagonal of class <= x. A queen on a short A-diagonal of class <= x always lies on a long A-diagonal of class <= x (since |r-c| <= min(r+c, 2m-r-c)). So for 2 <= x < M, with 1(a),
f_A(x) = (2x+1 + Xl_A(x)) - (2x+2 - 2 + Xs_A(x)) = 1 + Xl_A(x) - Xs_A(x),
where Xl_A(x), Xs_A(x) are the surplus queens (queens beyond the first one of a diagonal) on the long and on the short A-diagonals of class <= x. In the same way f_B(x) = 1 + Xl_B(x) - Xs_B(x).

alpha and mu are counted in f_A(M-1), beta and mu in f_B(M-1). So Xl_A - Xs_A >= 1 and Xl_B - Xs_B >= 1 at x = M-1. All diagonals together hold exactly two surplus queens (4m+2 diagonals, 4 empty, 2m queens on two diagonals each: 4m - (4m-2) = 2).
Therefore **exactly two diagonals hold two queens, a long one in A and a long one in B; all other diagonals hold at most one queen; and f_A(M-1) = f_B(M-1) = 2**: these are alpha and mu, beta and mu.

A queen with y < M and y+d > M has two long diagonals, one in A and one in B, and would be counted in f_A(M-1) and f_B(M-1). She is neither alpha (y+d = M) nor mu (y = M). So **every queen with y < M has y+d <= M.** Also mu is the only queen with y = M besides the midpoint queen (every ball with y = M is counted like mu).

## 5. m even: balls in the air

Now every ball with y < M gets one *token*: it *starts* at class y-d, *is placed* at class y, *lands* at class y+d <= M; it belongs to the system of her diagonals. mu gets two tokens, one in A and one in B; both start at class M-d and are placed at M (they need no landing: they are in no V_x below).
For 3 <= x <= M-1 let U_x be the set of tokens with start <= x < place, V_x the set of tokens with place <= x < landing. Always start < place < landing. The A-tokens in U_x and V_x together are just the queens counted by f_A(x). So
|U_x|+|V_x| = f_A(x)+f_B(x) = 2 + Xl(x), Xl(x) = number of double diagonals of class <= x (0, 1 or 2).
Let lambda be the larger of the classes of the two double diagonals, and x0 = max(lambda,3). For x0 <= x <= M-1: f_A(x) = f_B(x) = 2, |U_x|+|V_x| = 4.

**Lemma 2.** |U_x| >= 2 for x0 <= x <= M-1.
*Proof.* Let Q be the set of queens with y <= x, q = |Q|. The short diagonals of class <= x are 4x+4 in number, four are empty, the others hold one queen each, and these queens are in Q. The other queens of Q are those with tokens in V_x. So q = 4x + |V_x|.
Now count hands along rows and columns. There are 4x+4 rows and columns of class <= x, none is empty. Each queen of Q lies on two of them and looks along them in four directions. In a direction she has a hand, or she is the last queen of the line in this direction. There are 8x+8 pairs (line, direction). Let F be the number of those whose last queen is not in Q.
So the queens of Q have 4q - (8x+8-F) hands along rows and columns. Let H be the number of their hands along diagonals. Then 2q = 4q - 8x - 8 + F + H, so q = 4x+4 - (F+H)/2, and |V_x| = 4 - (F+H)/2, |U_x| = (F+H)/2 >= H/2.
The two double diagonals have class <= x; there are four pairs (queen, double diagonal through her), and each is one diagonal hand. All other queens are alone on their diagonals. If the queen of such a pair is not in Q, the pair belongs to a token in U_x (she has y > x and lies on this long diagonal of class <= x), and different pairs belong to different tokens.
So H >= 4 - |U_x|. Together 2|U_x| >= 4 - |U_x|, that is |U_x| >= 4/3. As |U_x| is a whole number, |U_x| >= 2. []

**Lemma 3 (in step).** For every x with x0 <= x <= M-1: V_x consists of one A-token and one B-token with the same landing class, and U_x consists of one A-token and one B-token with the same starting class.
*Proof.* Backwards, from x = M-1 down to x0. For x = M-1: U_x and V_x together are the four tokens of alpha, beta and mu. V = {alpha, beta}, both land at M. U = {mu, mu}, both started at M-d.
Now let the statement be true for x, and x-1 >= x0. Then x >= 4 and x > lambda, so no line of class x is a double diagonal. We use section 2 for class x.
If k = 0, no ball lies on a line of class x: no token starts, is placed or lands at x. So U and V are the same for x-1 and x.
If k >= 1, exactly k tokens start at x (one on each long diagonal that is left) and exactly k land at x, in each system equally many (iii). Those that start are in U_x. So the common starting class of the two tokens in U_x is x. So k = 2: one A-token and one B-token start at x, and one A-token and one B-token land at x.
The two that land are in V_(x-1). By |U_(x-1)|+|V_(x-1)| = 4 and Lemma 2, V_(x-1) is just these two, and U_(x-1) has exactly two tokens. These are not in U_x (which consists of the two new ones), so they are placed at x, and now they are in V_x. So they are the two tokens of V_x: one of A, one of B, with the same landing class z, and placed at the same class x.
So both started at 2x-z. []

**End of the proof.** Look at x0. If lambda >= 4, then x0 = lambda. The two queens on the double diagonal of class lambda are balls by 1(d) (no queen of K lies there, because y <= 3 for all of them), so their tokens on this diagonal start at lambda and are both in U_lambda. They belong to the same system. This contradicts Lemma 3.
If lambda <= 3, then x0 = 3. By 1(e) V_3 consists of the token of (m-1,m-3) only. This contradicts Lemma 3 as well. []
