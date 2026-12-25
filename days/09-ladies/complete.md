# The recipe misses nothing: a proof that walks from the edge to the middle

Notation as in [proof.md](proof.md) (called [P] below): m = n-1, squares (r,c) with 0 <= r,c <= m, a *full dance* is a set of 2m queens
in which every queen has exactly two *hands* (a hand = the nearest other queen in one of the eight directions). [P] proves that a full dance has exactly four
empty lines (Theorem 1), and that the recipe gives, with all turned and mirrored copies, 8a(n) different full dances (sections 3, 4), where
a(n) = 3*2^((n-3)/2) - n for odd n >= 5 and a(n) = 2^((n-8)/2) + 1 for even n >= 8.

The *depth* d of a queen is her distance to the nearest edge of the board.

## Results

**Main theorem.** For every n >= 6 every queen of a full dance has distance at most 2 from the edge. For every n >= 7 the full dances on the n x n board are exactly the dances of the recipe of [P] and their turned and mirrored copies.
Up to turning and mirroring there are 3*2^((n-3)/2) - n of them for odd n >= 7 and 2^((n-8)/2) + 1 for even n >= 8.

The proof has three parts. Theorem A (section 4, a finite automaton) settles all dances with depths <= 2, for all n. The search with symbolic numbers (sections 5 and 6) shows that a dance with a deeper queen must begin in one special way, called K. Section 7 shows by hand that this way is impossible.
Used from [P]: Theorem 1 (exactly four empty lines) and sections 3 and 4 (the recipe gives 8a(n) different full dances, all of depth <= 2).

In a few words: the board is taken apart into square frames, from the edge to the middle. What has happened in the outer frames leaves
only a small debt for the inner ones (ladies whose second diagonal has not been met yet, rows and columns that still need somebody).
Since a full dance leaves only four lines empty, this debt is always small, and the same situations come back on boards of every size. So a program can walk
through all of them with unknown numbers in place of fixed sizes, and treat all boards at once.

The proof is computer assisted. Sections 1-5 prove, by hand, that two programs do the right thing; section 6 says what they found; section 7 is by hand again.
The programs use integers and exact fractions only.

## 1. Counting

**Lemma 1.** Let e be the number of empty diagonals (all 4m+2 of them, the four one-square ones in the corners included). Then 2 <= e <= 4, exactly 4-e rows and columns are
empty, and the *surplus* X = sum of (queens on the diagonal - 1) over the non-empty diagonals is e-2.
*Proof.* The 2m+1 difference diagonals r-c = const carry 2m queens, one each. So (empty ones) - (surplus on them) = 1. The same holds for the sum diagonals. Add up: e - X = 2.
In all four lines are empty. []

So there are at most two surplus queens on diagonals; no diagonal holds more than three queens.

## 2. Classes and balls

The *class* of a row or column is its distance to the nearer parallel edge. A diagonal has a distance s to the nearest corner of its own direction (r+c or 2m-r-c; m-|r-c|) and a distance l to the
main diagonal parallel to it (|r+c-m|; |r-c|); s + l = m. If s < m/2 it is a *short* diagonal of class s, if l < m/2 a *long* diagonal of class l, and if s = l = m/2 (m even; there are four of these)
a *middle* diagonal.
For 1 <= x < m/2 there are 12 lines of class x: two rows, two columns, four short and four long diagonals. Class 0: four edge lines, four corners, two main diagonals.
Let x' be the last class below m/2. So n = 2x'+2 (no middle row) or n = 2x'+3 (then M = m/2 = x'+1 is the class of the middle row and column).

For a queen q let a <= b be her distances to the nearest horizontal and the nearest vertical edge, put in order: a = d is her depth, b = y is called her *position*.

**Lemma 2.** Let q have depth d and position y < m/2. Her row and column have the classes y (the *position line*) and d (the *depth line*); if d = y both are position lines.
One of her diagonals (the *first*) is long of class y-d. The other (the *second*) is short of class y+d if y+d < m/2, a middle diagonal if y+d = m/2, and long of class m-y-d if y+d > m/2.
For 0 <= d < y she stands on one of eight squares; they and their lines are the tables `oK, oS, dK, dS, sC, lL` in `core.h`:

| name | square | position line, side | depth line, side | second diagonal | first diagonal |
|---|---|---|---|---|---|
| T | (d,y) | column y, top | row d, left | corner TL | D-: r-c = -(y-d) |
| B | (m-d,y) | column y, bottom | row m-d, left | corner BL | S+: r+c = m+(y-d) |
| T' | (d,m-y) | column m-y, top | row d, right | corner TR | S-: r+c = m-(y-d) |
| B' | (m-d,m-y) | column m-y, bottom | row m-d, right | corner BR | D+: r-c = y-d |
| L | (y,d) | row y, left | column d, top | corner TL | D+ |
| R | (y,m-d) | row y, right | column m-d, top | corner TR | S+ |
| L' | (m-y,d) | row m-y, left | column d, bottom | corner BL | S- |
| R' | (m-y,m-d) | row m-y, right | column m-d, bottom | corner BR | D- |

If y+d > m/2 the second diagonal is, for the corners TL, BR, TR, BL, a long diagonal of type S-, S+, D-, D+ (table `mate`).
A queen on the middle row or column (d < y = M) has two long diagonals, both of class M-d; if d = 0 these are middle diagonals, and the queen on the centre has the two main diagonals.
*Proof.* For T: r-c = -(y-d), r+c = d+y, and d+y = m-(m-y-d). The other cases follow by turning and mirroring; the last sentences are read off from (d,M), (M,d), ... []

The diagonals of type TL, BR (short), D-, D+, and the main diagonal D0 form *system A*, the types TR, BL, S-, S+, S0 *system B*. A queen with y < m/2 has her first diagonal in system A exactly if her second diagonal is
short in A or long in B.

We walk through the classes x = 0, 1, 2, ... towards the middle. A queen of depth 0 (*edge queen*) shows up in one class only, x = y. Every other queen (a *ball*) *starts* at class y-d on her first diagonal, is *placed* at
class y, and *lands* at class y+d on her second diagonal. A long second diagonal is met too, at class m-y-d; there we let a second ball start for the same queen, a ball that is never placed. In the same
way a queen on the middle row or column starts two balls, one on each of her diagonals. These double balls are put together in the middle (Lemma 5).

## 3. The state after a class, and one step

**The state S_x** of a full dance after class x <= x' consists of
- `ed` and `X`: the number of empty ones among the diagonals of class <= x that are short or long, and the surplus on them;
- for every row and column of class k <= x its *status*. Its squares at distance <= x from its left (top) end form the first side, those at distance <= x from the other end the second side, the rest is the inside.
  E: no queens on the two sides. F: queens on the first side only, and at least one inside. S: the same with the second side. BO: queens on both sides. X: queens on one side only and none inside. Lines with status X
  are dropped (except the four edge lines): no queen will ever come there again;
- U: the balls that have started and are not placed: a ball for each pair (queen, long diagonal of class k <= x through her), except first diagonals of queens with position <= x.
  With each ball we keep the type of the diagonal, her *age* x-k, and the number of hands she has on this diagonal (0, 1 or 2);
- V: the balls (queens with d >= 1) that are placed (y <= x) and whose second diagonal is not a short one of class <= x: we keep the corner, the *rest* y+d-x >= 1, and the number of hands on the second diagonal (the *promise*).

**Lemma 3 (one step).** Let 1 <= x <= x'. The state S_x arises from S_(x-1) and the following data by the rules (a)-(f): the set P of edge queens of class x; the queens placed at class x (which balls of U, on which of the squares);
the number of balls that start on each long diagonal of class x; and for each queen the lines on which she has her hands.
(a) First every age grows by 1 and every rest shrinks by 1. The balls of V with rest 0 land.
(b) A placed ball of type D-, D+, S-, S+ stands on one of the two squares T,R' / L,B' / T',L' / B,R. Her depth is her age, so her depth line is a row or column of class (age) and of the kind given by the table, and it is not closed.
A placed ball on a main diagonal has age x and stands on a corner square (x,x), ... of the ring; both her lines are position lines.
(c) On each short diagonal of class x stand exactly the landing balls and the edge queens of P with this corner; the edge queens stand at its ends. One queen: no hand. Two queens: one hand each. Three: the middle one has two, the others one.
No queen: `ed` grows by 1. Otherwise `X` grows by (number - 1).
(d) On each long diagonal of class x stand exactly the edge queens of P that belong to it, at its ends, and the balls that start there. The rules for hands, `ed` and `X` are the same.
(e) Each of the four rows and columns of class x gets its status from the queens placed there now (edge queens and balls), ordered by depth from both ends, and the decision "is there a queen inside?" (only needed if all of them are on one side).
A queen has a hand in the direction of the edge unless she is the outermost, and in the direction of the middle unless she is the innermost and the status is X.
(f) On her depth line (an edge line, if d = 0) a placed queen has h hands and changes the status as follows (`app` in `core.h`). E: h=0 gives X; h=1 gives F or S, according to her side. Status F and she is on the first side: h=2 gives F,
h=1 gives X. Status F and she is on the second side: h=1 gives BO. The same for S with sides exchanged. BO: h=2 gives BO. All other values of h are impossible. (Two queens on the two sides of the same depth line are treated one after the other.)
(g) Every edge queen of P has exactly 2 hands in all, on her position line, her depth line and her two diagonals. A placed ball has 2 hands: on the first diagonal (known since the start), position line, depth line, and the rest is her promise on the second diagonal.
A landing ball has kept her promise: it is the number of her hands in (c).
*Proof.* (b) At class x = y the age is y-(y-d) = d; the squares are those with this first diagonal in Lemma 2. The depth line has class d < x, and she is a queen inside of it with respect to S_(x-1). (c) A queen on a short diagonal of class x has this diagonal as second
diagonal with y+d = x: she is an edge queen with y = x, or a ball with y < x, placed before. Squares at the two ends are edge squares. (d) A queen on a long diagonal of class x has it as first diagonal (y-d = x: an edge queen of class x, or y > x), or as second
diagonal with m-y-d = x < m/2 (then d > 0, a ball by our convention), or she is on a middle line with d = M-x > 0. Edge squares are its ends. (e) is the definition of the status; all queens on a line of class x at distance <= x from its ends have position x and are placed now.
(f) Seen from her, the queens towards her own edge are those already on her side (same side, smaller position), the queens towards the middle are the inside ones and those of the other side. If the status was E there is nobody towards the edge, so h <= 1, and h=1 exactly if somebody is inside or on
the other side: then the line waits for this queen. If it was F and she is on the first side, she has a neighbour towards the edge; h=2 says that the line goes on. If she is on the second side she has nobody towards the edge, but the first side is occupied: h=1. BO: both. X: no queen comes.
(g) is the definition of a dance. []

For class 0 the same rules give all states S_0: choose the occupied corners, the number of balls on the two main diagonals, and for an edge line with one occupied corner whether it goes on. A corner queen has two hands on her two edge lines and her main diagonal (`initial` in `core.h`).

The function `trans` in `core.h` runs through all data of Lemma 3 for one class. It ignores two things: which one of three queens on a diagonal is the middle one, and that two balls cannot stand on the same square if they have different types of hands. Also, two balls on a main diagonal may be put on the same corner square of the ring, and after a widening (Lemma 9) the age of such a ball is no longer tied to x. So it may allow too much, never too little.

**Lemma 4 (what is needed to finish).** Let S be the state after class x <= x' of a full dance. Write U, V for the numbers of balls, f_A for the number of balls of U and V that belong to system A (for a ball of V: the system of her corner), f_B for system B,
s = (surplus - empty) over the long diagonals of class <= x, h_U and h_V for the sums of the hands of the balls in U and of the promises in V.
(a) f_A <= 2 and f_B <= 2.
(b) 2*#E + #F + #S = 2U - 2s + 4 - 2X + h_U - h_V, where #E, #F, #S count the rows and columns of class <= x with these statuses (edge lines included).
(c) Let rE = e-ed and rX = e-2-X be the numbers of empty diagonals and surplus queens still to come (middle diagonals included). There are 0 <= El <= rE, 0 <= Xl <= rX and g in {0,1,2} with g = s + Xl - El, f_A + f_B + (rE-El) - (rX-Xl) + Xl - El = 2g and |f_A-g| + |f_B-g| <= rE + rX.
(d) If some ball in V has a promise >= 1, and U does not contain a ball of the mate type with the same number of hands for each such ball (different balls for different ones), then X <= 1.
*Proof.* Take system A and K = x. Let A_l, A_s be the numbers of queens on long and on short diagonals of A of class <= K. Queens on short ones also stand on long ones of A of class <= K (|r-c| <= min(r+c, 2m-r-c)), and the others are exactly the balls counted by f_A
(first diagonal long in A, not landed; or second diagonal long in A). So f_A = A_l - A_s. There are 2K+1 long and 2K+2 short ones, so f_A = -1 + (Es - Xs) + (Xl - El), with the numbers of empty diagonals and surplus queens on short/long diagonals of A of class <= K. The same for B. Call Es and Xl *increasing*, El and Xs *decreasing* events.
First let m be odd, K = x'. All queens stand on a difference diagonal that is long in A or short in B, and on a sum diagonal that is long in B or short in A. So A_l + B_s = 2m = B_l + A_s, and f_A = f_B =: g at the end. Adding the two formulas, with X = e-2, gives g = (Xl - El) over all long diagonals.
g is the number of queens with two long diagonals, so g >= 0, and g <= Xl <= 2. As f_A(K) <= g + (later decreasing events) <= Xl - El + El + Xs = e-2 <= 2, (a) follows; (c) follows with the true numbers El, Xl.
Now let m be even. Let Eσ, Xσ (Eδ, Xδ) be the numbers of empty and surplus on the two middle sum (difference) diagonals. Counting as before, f_A - f_B = (2 - Eσ + Xσ) - (2 - Eδ + Xδ) at x'. Put a = Xσ-Eσ, b = Xδ-Eδ and s' = the value of s at x'. The sum of the two formulas gives
f_A + f_B = -2 + 2s' - (X-ed at x') = 2s' + a + b, because X - ed at x' is -2 - a - b. So f_A = s'+a and f_B = s'+b. (a): f_A(K) <= f_A(x') + (decreasing events in between) <= s' + a + El + Xs <= Xl + Xs + Xσ <= e-2 <= 2. (c): if 0 <= s' we take g = s' <= Xl <= 2 and count no middle diagonal as long; then |f_A-g|+|f_B-g| at x' is
|a|+|b| <= number of middle events. If s' < 0 then a, b >= -s' >= 1 because f_A, f_B >= 0; so Xσ, Xδ >= 1, that is all the surplus there is: s' = -1, a = b = 1 (s' <= -2 would need surplus 4). Then f_A = f_B = 0, and g = 0 with one of the two middle surplus queens counted as long does it. In both cases the equation for f_A + f_B holds because both sides change
by the same amounts, and going back from x' to x each event changes f_A or f_B by one.
(b) Let p be the number of queens with position <= x. Each stands on two rows/columns of class <= x. Count the hands of these p queens on rows and columns: a line with t of them on its two sides gives 0 (E), 2t-1 (F, S), 2t-2 (BO, X). There are 4(x+1) rows and columns of class <= x, so the sum is
4p - (#F+#S) - 2(4x+4-#E-#F-#S) = 4p + 2#E + #F + #S - 8(x+1). The other hands of these queens, 2p minus this, are on diagonals. On short diagonals of class <= x only these queens stand. So their diagonal hands are 2X - h_U + h_V (all hands on the diagonals of class <= x, minus those of the balls of U, plus the promises). Finally the long diagonals of class <= x carry
4x+2+s queens, and these are the p queens (first diagonals) and the balls of U: p = 4x+2+s-U. Putting p in gives (b).
(d) If X = 2 there is no surplus to come. A ball of V with a promise has company on her second diagonal. If this were a short diagonal of class > x or a middle diagonal, its surplus would still be to come. So it is long, of class k = m-y-d; if k > x its surplus would still be to come as well. So the second ball of this queen is in U, with the mate type and the same hands. []

Part (b) determines s from the state, so (c) can be tested; this is `booksOK`. Part (d) is `promisesOK`.

**Lemma 5 (the middle).** Let S be the state after the last class x'.
(a) n = 2x'+2. Every ball of V has her second ball in U: mate type, the same number of hands, and rest = age + 1; this is a bijection between V and U. No row or column has status F or S, and ed + #E = 4.
(b) n = 2x'+3. Move on to class M = x'+1 (ages +1, rests -1). The balls of V with rest 0 land on the four middle diagonals; each other ball of V has her second ball in U: mate type, same number of hands, rest = age. The remaining balls of U form pairs of equal age,
one of system A and one of system B: D-,S- (square (d,M)); D+,S+ (m-d,M); D+,S- (M,d); D-,S+ (M,m-d); D0,S0 (the centre), where d is the age; the depth line is a row or column of class d that is not closed. In addition there are edge queens in the middle of some of the four edges.
The middle diagonals carry the landing balls and these edge queens, with hands as in Lemma 3 (c). On the middle row and column, and on the depth lines (h = 0, 2, 1 further hands for status E, BO, F or S), every queen must get exactly two hands in all;
at the end no line may have status F or S, and the number of empty lines is 4.
*Proof.* In S no queen is left for n = 2x'+2, and only the queens with y = M for n = 2x'+3. A ball of V has a second diagonal of distance y+d > x' from the corner. If n = 2x'+2 it is long, of class m-y-d <= x', so the second ball has started, her age is x'-(m-y-d) = y+d-x'-1. If n = 2x'+3 it is a middle diagonal (rest 0 at M)
or long with age M-(m-y-d) = y+d-M at class M, equal to the rest. U contains no other balls except the double balls of the queens on the middle row and column, whose diagonals are given in Lemma 2 and have class M-d, so age d. The rest is the definition of a dance and Lemma 1. []

The functions `closeNoMiddle`, `closeMiddle` (scan.h, with integers) and `tryClose` (deep.cpp, with linear forms) test exactly these conditions; two queens on the same half of a middle line are allowed in both orders.

**Lemma 6 (plain coins).** Call class x *plain* if no ball lands, is placed or starts there, P is one of the two sets {T,R,B',L'}, {T',R',B,L}, no diagonal of class x is empty or double, the four rows and columns of class x hold just their one queen of P, and the status of no edge line changes. A plain class changes nothing in the state except
that ages grow and rests shrink by one per class. If, from the edge lines alone, neither of the two sets can be used (`colourOK`: each of its four queens must have two hands on her edge line and leave the status as it is), there is no plain class any more until the status of an edge line changes. []

**Lemma 7 (nothing left to do).** Suppose ed = 4, V is empty, and every edge line has status BO or X. Then all later classes are plain.
*Proof.* There are no empty rows, columns or diagonals to come. In the next class no ball lands, so each of the four short diagonals must carry an edge queen. An edge queen on an edge line with status BO has both hands on this line; so she is alone on her other three lines. Edge lines with status X get no queen.
So P has exactly one queen for each corner, and at most one on each position line and each long diagonal of the class: four squares, no two on a common line. The cube of the 8 squares and 12 lines ([P], section 2) has only two such sets, the two coins. Each of the four rows and columns and of the four long diagonals of the class is now taken by an edge
queen who is alone there, so no ball is placed and none starts. Nothing has changed, and we can go on. []

## 4. Dances of depth at most 2: a finite automaton

Fix D and look only at dances with depths <= D (`shallow.cpp`, D = 2). In the scan, a ball of U older than D cannot be placed any more, and she cannot be a second ball either: a second ball of a queen (d,y) has age y+d-(m-x) <= d (at the middle, y <= m-x).
So states with an age > D can be dropped. Rows and columns of class > D never hold a queen as depth line; status F or S is impossible there, status E means: empty for ever (they are only counted, `eo`), BO and X are forgotten. So for x > D the step rule of Lemma 3 does not mention x any more: balls on main diagonals are dead (their age is x),
lines of class x are treated the same way for all x > D. The rules of Lemma 5 do not mention x either. Ages, rests <= D and at most 4 + 4D remembered lines: finitely many states.

**Lemma 8.** For x >= D let Q(x) be the number of ways to go from class 0 to class x in this automaton and to close the middle as in Lemma 5 (a) (n = 2x+2) or (b) (n = 2x+3), each choice of the data in Lemma 3 counted once. Then the number of full dances of the n x n board with depths <= D is at most Q.
*Proof.* A dance gives at least one way, by Lemmas 3, 5 and because the pruning rules (Lemma 4) are never violated by a dance. Different dances give different ways, since the squares of all queens can be read off from the data. Two balls with the same type, age and hands are not distinguished; the program counts a choice
for such a pair once, and nothing is lost. []

Let A be the matrix of the automaton restricted to the L states from which the middle can still be closed at some time. Then Q(x) = u A^(x-D) v for x >= D, where u is the vector of the states after class D, so Q satisfies a linear recurrence of order L (Cayley-Hamilton). 8a(n) as a function of x is 2^x + 8 for n = 2x+2 and 24*2^x - 8(2x+3) for n = 2x+3; it satisfies a recurrence with the roots 2, 1, 1.
So the difference of the two sequences satisfies a recurrence of order <= L+3 and vanishes for all x >= 3 if it vanishes for L+3 consecutive values x = 3, 4, ....

**Result of the program (D = 2).** The automaton has 144769 states, from L = 121 of them the middle can be closed. For x = 3, ..., 131 (more than L+3 = 124 values) both sequences are equal to 8a(n), computed with exact big integers.

**Theorem A.** For every n >= 7 the full dances whose queens all have distance <= 2 to the edge are exactly the dances of the recipe and their turned and mirrored copies; there are 8a(n) of them.
*Proof.* All recipe dances have depth <= 2 (look at the list: depth 0 and 1, and one queen (m-2,2) in 3b). By [P], sections 3 and 4, they and their copies are 8a(n) different full dances. By Lemma 8 and the result there are not more; for n = 7 the program prints 40 = 8a(7). []

## 5. All depths: the scan with symbolic numbers

Now the depths are not bounded. A *symbolic state* consists of
- labels: ed, X, the statuses of the four edge lines, kind and status of every remembered row and column of class 1..x, type and hands of every ball in U, corner and promise of every ball in V, and one more mark, "deep" or not;
- numbers (the *quantities*): the class x, the classes of the remembered lines, the ages, the rests. They are linear forms with rational coefficients in parameters p_1, ..., p_k >= 0, and there are finitely many side conditions c(p) >= 0, also linear.

It stands for the set of all states S_x with these labels whose quantities are the values of the forms for some parameters p >= 0 that satisfy the side conditions. The program may always replace a symbolic state by one that stands for a bigger set: then it may see too much, but it misses nothing.
In *normal form* the parameters are themselves quantities of the state. So for the states of real dances they are integers >= 0.

**Lemma 9 (operations of `deep.cpp`).** The following operations lose no state of a real dance.
(a) `feas`: a symbolic state is dropped if its side conditions have no real solution p >= 0. The test is the dual simplex method with Bland's rule in exact fractions; it stops with a solution, or with an equation "a negative number = a sum of non-negative terms". So both answers are certain.
(b) `canon`: normal form. One quantity after the other becomes a parameter (a linear change of parameters; the condition "old parameter >= 0" is kept as a side condition). A parameter that then occurs in no quantity is eliminated from the side conditions by the method of Fourier and Motzkin; this describes the projection over the real numbers, which contains
the projection over the integers.
(c) `apply`: turning and mirroring the board (8 maps of the labels; the numbers stay), and a change of order of things of the same sort.
(d) `covers`: a symbolic state w is dropped if a stored one o with the same labels contains it. The test: replace the parameters of o (they are quantities) by the corresponding forms of w; all quantities must agree as linear forms; and for every side condition f >= 0 of o, with f scaled to integer coefficients in the parameters of w, the system "side conditions of w, f <= -1" has no solution.
The parameters of w are integers for real states, so f is an integer there, and f > -1 means f >= 0.
(e) *Widening*: w is replaced by a bigger symbolic state. Two kinds are used. First, if ed = 4, all edge lines have status BO, |U| = |V| = 1, then x is replaced by x + t, t >= 0 a new parameter. Second, if an ancestor v of w in the search has the same labels, the program forms the set "v, t >= 0 classes later, some balls of U older by t, some balls of V with a rest shorter by t (but >= 1)", and
takes it instead of w if (d) shows that it contains w. []

**Lemma 10 (one symbolic step, `expandNode`).** Let S_x be a state of a full dance and let x+G be the next class that is not plain, if there is one. If one of the two coins is possible with the present edge lines, G is any number >= 1, otherwise G = 1. Let J be the set of balls of V that land at class x+G. All balls in J have rest G, the others have rest >= G+1.
The state S_(x+G) arises by adding G to x and to all ages, taking G from the rests, and then applying the rules of Lemma 3 to class x+G.
*Proof.* Lemma 6: the plain classes between x and x+G only change the numbers, and no ball lands there. []

The program goes through all sets J (also the empty one); through all choices of balls of U that are placed, each on a remembered line of the right kind (this gives the linear equation: age = class of the line) or, for balls on a main diagonal, on one of the two corner squares of the ring; if two balls are placed on the same half of the same position line, through both orders of their depths;
and through all outcomes of `trans` that are not plain. Results that violate Lemma 4 are dropped.
A ball that is placed has a depth equal to her age. The program splits into depth 1, depth 2 and depth >= 3; in the last case the new state gets the mark "deep", and the mark stays for ever.

**Lemma 11 (`tryClose`).** For every symbolic state the program tests if after T more plain classes (T = 0 if no coin is possible, else T >= 0) the middle can be closed as in Lemma 5. With ages and rests taken before the T classes the conditions are: for n = 2x'+2 a bijection of V and U with rest - age = 2T+1; for n = 2x'+3 a ball of V lands on a middle diagonal if rest = T+1,
or has a second ball in U with rest - age = 2T+2 and rest >= T+2; two balls of a queen on a middle line have equal ages and her depth line has class age+T+1. All matchings are tried; each gives linear equations. The program reports a closing as DEEP if the state has the mark "deep" or if a queen on a middle line can have depth >= 3 (the centre always counts as deep). Only x' = x+T >= 2, that is n >= 6, is looked at. []

**The search.** The program starts with all states S_0 with a given set of occupied corners. A new symbolic state is dropped if it is empty or covered by a stored one; then it may be widened; then `tryClose` is applied to it. A state as in Lemma 7 is not stored: only plain classes can follow, and `tryClose` has treated them. All others are stored and wait to be expanded. A waiting state is not expanded if a state that was stored later covers it.
(The order is free: the states with the largest number of parameters come first.) The search is *finished* if no state is waiting.

**Theorem 12.** Suppose the search from a set of symbolic states is finished. Then no full dance with n >= 6 that passes through one of these start states has a deep closing which was not reported. In particular, if no DEEP closing was reported and the start states are all states S_0 for a set C of corners, then for n >= 6 no full dance with exactly this set of occupied corners (up to turning and mirroring) has a queen of depth >= 3.
*Proof.* Take such a dance with a queen of depth >= 3, and let x_0 < x_1 < ... < x_t be the class of the start state and all later classes that are not plain. We follow the states S_(x_i), up to turning and mirroring, with the mark "deep" if a queen of depth >= 3 has been placed. S_(x_0) lies in a stored state (or in one of the kind of Lemma 7).
If S_(x_i), i < t, lies in a stored state, then also in a stored state that is expanded (if it was not expanded because of a state stored later, go to that one; this ends). By Lemmas 9 and 10 one of the results contains S_(x_(i+1)), and it is stored, or covered by a stored state, or of the kind of Lemma 7; in the last case i+1 = t.
So S_(x_t) lies in a symbolic state to which `tryClose` was applied. After x_t there are T >= 0 plain classes and then the middle. The queens of depth >= 3 are placed at some x_i, or they stand on a middle line. So by Lemma 11 a DEEP closing was reported. []

**Lemma 13 (cutting a search into pieces).** Let s be a symbolic state. If the searches from all results of `expandNode`(s) are finished without a DEEP closing, and `tryClose`(s) reports none, then no full dance with n >= 6 that passes through s and reaches the middle has a queen of depth >= 3 placed after s or on a middle line, and none at all if s is not marked.
*Proof.* The lemma is used several times in a row. The next class after s that is not plain leads into one of the results. Use Theorem 12 for it. (The program drops a result that lies in s again. Wherever this lemma is used, s has a fixed class x = 0, 1 or 2, so no later state of a dance lies in s.) []

## 6. What the program finds, and the theorems

All runs look at all n >= 6 at once. "States" is the number of symbolic states that were stored (and then expanded or found to be contained in a later one).

| occupied corners | start states | states | closings | with depth >= 3 | time |
|---|---|---|---|---|---|
| two opposite | 20 | 80 | 0 | 0 | 0 s |
| three | 2 | 13 | 0 | 0 | 0 s |
| four | 0 (each corner queen would have three hands) | 0 | 0 | 0 | 0 s |
| two on one side | 6 | 103466 | 6 | 0 | 24 s |
| none | 4 | 21807 | 0 | 0 | 11 s |
| one | 11 | 167859 in 705 searches | 3 | 0 | 85 s; two states stay open |

*One occupied corner.* The start states are expanded once, and each of the 590 results gets a search of its own (Lemma 13). One of these searches does not end. Its start state is replaced by its 111 results; two of these do not end either and are replaced by their 3 and 6 results; of these, one each does not end.
All other searches (705 in number) are finished, without a DEEP closing. `open_case.cpp` lists all ways that lead from class 0 to the two open states. Up to the mirror image at the diagonal r = c there is just one position of queens:

**The open beginning K** (m = n-1). In the four corner blocks of 4 x 4 squares stand exactly the 13 queens

    (0,0);
    (0,1), (1,m), (m,m-1), (m-1,0), (1,m-1);
    (m,2), (m-2,m);
    (m,3), (0,m-3), (3,0), (m-3,m), (m-1,m-3).

(In `run.log` the open states are printed for the mirror image of K at r+c = m; FS means status BO, and a star means a hand on that diagonal. The two open states differ only in the number, one or two, of queens further inside on the diagonal r+c = m-2. The program stores the first one in a widened form, "x = a, a >= 3". But one of its remembered rows has class 3 and is new, and a new row has the class at which it arises. So a dance is in this state exactly after class 3. Besides, section 7 holds word for word with any x0 >= 3 in place of 3 and x0+1 in place of 4.)

**Theorem B.** Let n >= 6. If a full dance on the n x n board has a queen with distance >= 3 from the edge, then n >= 10, exactly one corner is occupied, and, after turning or mirroring the board, its state after class 3 is one of the two open states; in particular its queens in the four 4 x 4 corner blocks are exactly the queens of K.
*Proof.* Theorem 12 for the sets of corners none, two opposite, two on one side, three, four; Theorem 12 and Lemma 13 for one corner. A dance through one of the open states has classes 1, 2, 3 as listed; so x' >= 3. If x' = 3, the middle follows at once; `tryClose` has tested this when the open states were made, and there was no DEEP closing. []

## 7. The two open states are impossible (by hand)

(There is a second proof of this section, written independently: [last-case.md](last-case.md).)

After class 3 a dance in one of the two open states has these properties (read them off from the labels):
(h1) four diagonals are empty already (the corners (0,m), (m,0), (m,m) and r+c = 2), so no other row, column or diagonal is empty;
(h2) all four edge lines have status BO: every edge queen with position >= 4 has a neighbour on both sides on her edge line. So she has both hands there and is **alone on her other three lines**;
(h3) V is one ball, the queen (m-1,m-3); she lands at class 4;
(h4) all balls in U (one or two, on r+c = m-2) started at class 2.

If x' = 3 (n = 8, 9), `tryClose` has treated the closing. So let x' >= 4, that is n >= 10. Call a class x with 4 <= x <= x' an *event* if a ball lands there. Class 4 is an event with exactly one landing ball.

**Lemma 14.** Let 4 <= x <= x'. (a) If x is not an event, no ball starts and no ball is placed at x. (b) If x is an event, at least one ball starts at x.
*Proof.* The four short diagonals of class x are not empty; they carry only landing balls and edge queens with position x, and an edge queen is alone there. (a) So there are four edge queens with position x. Each is alone on her row or column of class x and on her long diagonal of class x. These are four different rows/columns and four different long diagonals, that is all of class x. So there is no room for a ball.
(b) A landing ball stands on one of the four short diagonals, so there are at most three edge queens with position x. They stand on at most three of the four long diagonals of class x. The fourth is not empty, and a queen on it that is not an edge queen of class x is a ball that starts at x. []

**Lemma 15.** No full dance with even n >= 10 passes through an open state.
*Proof.* All balls start at even classes and land at even classes: this is true for the balls of (h3), (h4), and if it is true up to class x-1, then an event x is even, new balls start at x, and a ball placed at x that started at s has depth x-s and lands at 2x-s, which is even. (Second balls are balls that start, so this holds for them too.)
Suppose a queen has two long diagonals. She lands beyond the middle, at the distance y+d, and her second ball starts at class m-y-d. Here y+d is even (computed as before) and m is odd, so this start class is odd: a contradiction. So no queen has two long diagonals, and every ball lands at a class <= x'. Let t be the last event. By Lemma 14 (b) a ball starts at t; she is placed later than t, but by Lemma 14 (a) no ball is placed after t. Contradiction. []

**Lemma 16.** No full dance with odd n >= 11 passes through an open state.
*Proof.* Let M = m/2 = x'+1 >= 5.
*The middle.* The four middle diagonals are not empty. They carry only balls that land at M and edge queens on the squares (0,M), (m,M), (M,0), (M,m), and those are alone on their middle row or column and on their two middle diagonals (h2). Any two of these four squares share the middle row, the middle column or a middle diagonal. So at most one of them is occupied.
If none is occupied, at least four balls land at M, one on each middle diagonal. By Lemma 4 (a) these are all balls, U is empty at x'. But then no queen stands on the middle row (a queen there with depth >= 1 has two balls in U): it is empty, a contradiction.
So exactly one is occupied, by symmetry (0,M). (From here on we use only (h1), (h2), Lemma 4 (a), Lemma 14 and that just one ball lands at class 4; all this is symmetric.) She is alone on column M. The diagonals BR and BL of class M carry landing balls. The middle row carries a queen q, not on an edge and not in the centre (the centre lies on column M, where (0,M) is alone); let d be her depth, 1 <= d < M. She has two balls in U, one in system A and one in system B, both started at class M-d.
With the landing balls (BR is in A, BL in B) and Lemma 4 (a) we know all balls after class x': U consists of the two balls of q, and V of two balls that land at M, one at BR and one at BL.
Let t be the last event before M. The balls that start at t (Lemma 14 (b)) are never placed (Lemma 14 (a)), so they belong to U at the end; so t = M-d. After t nothing happens until M. So the following is true for s = t:

(PS) After the event s, U consists of exactly two balls, both started at s, on two different long diagonals. V consists of exactly two balls, both land at class s+d, at two different corners. All balls placed after s, and q, have depth d.

*Going back.* Let s >= 4 be any event with (PS).
Step 1. Two of the long diagonals of class s carry a starting ball, the other two are not empty, so they carry an edge queen each. So there are exactly two edge queens with position s. They are alone on two of the short diagonals of class s; the other two are not empty, so at least two balls land at s, at two different corners. At class 4 only one ball lands. So s > 4.
Step 2. Let s' be the event before s; 4 <= s' < s. By Lemma 14 (b) a ball starts at s'. After s only balls started at s are in U, so she is placed at s (Lemma 14 (a): not between s' and s). Then she is in V after s and lands at s+d. So her depth is d, and s' = s-d. In particular d < s. In the same way every ball placed at s has depth d and started at s'.
Step 3. Two of the four rows and columns of class s carry one of the two edge queens, who are alone there. The other two are not empty. A queen on such a line has position s, or depth s and a position > s. The second is impossible, since by (PS) these queens have depth d < s or 0. So each of the two lines carries a ball placed at s. Because of d < s a ball stands on only one row or column of class s. V has only two balls after s, so exactly two balls v, w are placed at s, one on each of the two lines, and V = {v, w}.
So after s' (nothing happens between s' and s) U = {v, w}, both started at s'; and all balls in V land at s = s'+d. By step 1 they are at least two, at two different corners; by Lemma 4 (a) there are at most four balls in all, so they are exactly two. All balls placed after s' have depth d.
Step 4. v and w started on different long diagonals. Suppose not; by symmetry both are on D-, r-c = -(s-d). Then they stand on (d,s) and (m-s,m-d), the two rows/columns of class s that they use are column s and row m-s, and they land at the corners TL and BR, so both belong to system A. By Lemma 4 (a) the two balls in U after s belong to system B, they are on S- and S+ of class s. So D- of class s, r-c = -s, must carry an edge queen with position s: (0,s) or (m-s,m).
But these squares are on column s and on row m-s, where v and w stand, and the edge queen is alone on that line. Contradiction.
So (PS) is true for s' too, and s' >= 4. By step 1, s' > 4, and we can go on for ever: s, s-d, s-2d, ... all > 4. This is impossible. []

## 8. The main theorem

**Theorem E.** For every n >= 6 every full dance has all its queens within distance 2 from the edge. For every n >= 7 the full dances are exactly the dances of the recipe and their turned and mirrored copies. Up to turning and mirroring there are 3*2^((n-3)/2) - n of them for odd n >= 7, and 2^((n-8)/2) + 1 for even n >= 8.
*Proof.* A queen of depth >= 3 would lead, by the searches of section 6, into one of the two open states, and with n >= 10; Lemmas 15 and 16 exclude this. (For n <= 50 this agrees with the complete searches of [P].) Now use Theorem A. []

## 9. Programs

All in the folder `src/complete/`; C++17, no libraries. `bash src/complete/run.sh` compiles and runs what the proof uses (about 3 minutes on one core); `run.log` there is what it printed.

- `core.h` (one class, Lemma 3 and Lemma 4), used by both programs below.
- `scan.h`, `shallow.cpp`: the scan with integers and the automaton of section 4. `./shallow 2`, half a minute. Output: 144769 states, 121 of them can be completed, "count = 8*a(n) for x = 3 .. 131".
- `deep.cpp` (1125 lines after automatic formatting): the symbolic search of section 5. `./deep`, about 2 minutes.
- `open_case.cpp`: the list of the ways to the two open states. A second.
- `second/`: two further programs that share nothing with these; section 10 says what they do. `bash src/complete/second/run.sh` repeats them (about 8 minutes;
  `symbolic.cpp` needs the Parma Polyhedra Library, on Debian and Ubuntu `apt install libppl-dev`), and `run.log` there is what they printed.

Tests.
1. `shallow` gives the known numbers for n = 6, ..., 19 (8, 40, 16, 120, 24, 296, 40, 664, ...), and an earlier version of the scan without any limit for the depth gave the complete numbers 20, 12, 8, 8, 40 for n = 3, ..., 7.
2. `test_steps.cpp` tests `core.h` and `scan.h` with queens of all depths. It switches the budget rules off and looks at "loose dances": sets of queens of any size in which every queen has exactly two hands, no diagonal carries three queens and at most two diagonals carry two. For n = 2, 3, 4, 5 brute force finds 5, 49, 419, 3495 loose dances, and the scan finds the same numbers.
For random loose dances with n = 6, ..., 11 and queens of depth up to 5 the scan has exactly one way through each (only 13 dances in this test, the generator is slow; greatest depths 1 to 5).
3. `test_deep.cpp` compares `deep.cpp` with the integer scan. (i) 300000 random artificial states: `tryClose` finds every closing that the integer version finds (72600 states can be closed, 1359 of them with a deep queen); in 2344 cases it accepts too much, because it allows fractions. (ii) After a finished search, random walks with integers and without a limit for the depth: every
state met after a class that is not plain must lie in a stored symbolic state. Two corners on one side, no corner: no state missing. One corner: 599 random states after class 1 in 202 different start states, 17970 walks, 6690 states checked, none missing.
4. Positive control: with the threshold for "deep" lowered from 3 to 1 (`DEEP=1 ./deep 5`) the program does report DEEP closings (3 in the first 12 seconds).

5. `open_scan.cpp` follows all dances that begin with K with integers and without a limit for the depth: no dance for n <= 35, and the number of states changes only at even classes, as Lemmas 14 and 15 say.

## 10. What the proof relies on

The hand part: Lemmas 1-11 and 13-16, Theorem 12, and Theorem 1 and sections 3 and 4 of [P]. The computer part: `core.h`, `scan.h`, `shallow.cpp`, `deep.cpp` (and `open_case.cpp`, whose list can be checked by hand). The searches of [P] for n <= 50 agree with the theorem, but are not used, except for the small sizes n <= 5, about which the theorem says nothing.

**Who has checked it.** Everybody named here is a Claude, and it all happened on 25 December 2026. No mathematician has read the proof yet.

- The one who put this folder together read the lemmas and the programs line by line.
- One referee redid the lemmas step by step, for even and for odd n, and wrote the class step and the automaton of section 4 again, starting from real squares:
  again 121 states that can be completed, and 8a(n) for 133 classes in a row. It also followed 2869 random loose dances with queens of every depth through the rules:
  10119 steps, none missing.
- A second referee treated the 293239 symbolic states that `deep.cpp` stores as a certificate and checked it for all values of the unknown numbers, with its own fractions,
  linear programs, symmetries and tests. It expanded every state again: each of the 851847 results lies in a stored state or needs no further search. Each of the 4.5
  million times that something was called impossible, it found the exact equation that proves it. The middle, too, was tested again: 9 closings, none with a deep queen.
- What the programs up to here share is one function, `trans` in `core.h`, the rules for a single class. It was compared with two separately written versions of it
  and with more than 46000 real loose dances. No difference.
- Another Claude wrote the whole search with unknown numbers a second time, from the text of sections 1-5 and without looking at the first program (only for the last of
  its 494 pieces did it look up how the first one makes a search end). The rules are computed from sample squares on a big board, and the unknown numbers are convex
  polyhedra, handled by the Parma Polyhedra Library: `src/complete/second/symbolic.cpp`. All searches end, in about four minutes: 0, 0, 0, 0, 6 and 3 closings, none with
  a deeper queen, and the only thing left over is the beginning K.
- `src/complete/second/numbers.cpp`, written separately, scans all boards up to a given size at once with whole numbers, without the recipe and without any limit
  for the depth. For every n from 3 to 110 it finds exactly the numbers of the main theorem and no deeper queen (4 minutes). With one queen fewer there are dances with deeper
  queens, and there it finds them, as many as plain trial and error does (n = 7 and 8).
- Section 7 has a second proof, written by somebody who had not seen it: [last-case.md](last-case.md). Another referee checked both, line by line, and
  looked for such dances directly: a search of its own finds none up to n = 70, a general solver that knows only the bare rules finds none up to n = 92.
