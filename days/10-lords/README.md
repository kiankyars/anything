# Day 10. Ten lords a-leaping: how long a hall do they need?

**The question.** A chess knight leaps 1 one way and 2 the other. Let lord number `n` leap `n` one way and `n+1` the other. Put him in a hall `2n+1`
squares wide (nothing narrower can ever work). How long must the hall be before he can visit every square exactly once and leap back to where he started
(a *closed tour*)? Call the shortest length `a(n)`. The tenth lord needs 21 x 212.

**What was known.** George Jelliss raised the question and guessed 6n+4, which he proved for n = 1, 2, 3. Donald Knuth's
[Leaper Graphs](https://arxiv.org/abs/math/9411240) (1994) showed that the answer soon grows faster: at least n^2+5n+2 for odd n and n^2+6n+4 for even
n, once n > 3. I found no better bound for all n. Knuth's entry [A152138](https://oeis.org/A152138) in the OEIS, the encyclopedia of number sequences,
has eleven values: 10, 16, 22, 46, 56, 92, 106, 138, 172, 212, 254, due to E. Bergholt (1918), Jelliss, Knuth, and Michael Juenger, who reached n = 11
in 2010 with a travelling-salesman program. G. L. Chia and S.-H. Ong [settled halls 5 wide in 2005](https://doi.org/10.1016/j.dam.2004.11.008), all
except 5 x 18, which a [paper of July 2026](https://doi.org/10.3390/math14142601) by N. N. Mohd Yusof, S. H. Ong and K. B. Wong still sets aside. Ong's
thesis of 2001 and the paper of 2005 also exclude a whole family of lengths: 2(kn+l) with 1 <= k <= l <= n never works, whatever the width.
S. Singhun, K. Karudilok and R. Boonklurb [excluded some more](https://thaijmath.com/index.php/thaijmath/article/view/960) in 2020, all below Knuth's
bound once n > 3. (I read these theorems where later papers quote them, not in the originals.) Jelliss's [Leapers at Large](https://mayhematics.com/t/pl.htm) has pictures of tours in halls 5 x 16, 5 x 20 and 7 x 22.

**What is new.**

1. *A rule for every n (proved).* No closed tour exists if the hall is `n(2n+1) = 1+2+3+...+2n` long or shorter. From n = 5 on this beats every earlier
   general bound I know. Many single lengths were excluded before, see above. For lord 12, for example, that was 106 of the 138 even lengths up to 300;
   the rule adds the other 32 and gives one reason for all.
2. *Twenty-one new values (certain).* For n = 3, 5 and every n from 7 to 32 the answer is exactly **the smallest even number above 1+2+...+2n**. So the
   list goes on: 302, 352, 408, 466, 530, 596, 668, 742, 822, ... up to a(32) = 2082. I conjecture that this continues for all n >= 7. That part is
   **not** proved.
3. *Twice a square is always unlucky (proved for every n).* A hall of length `2(n+1)^2` (8, 18, 32, 50, 72, ...) never works, although every square can
   get its two leaps there (checked for n <= 32). For n = 2 this is the missing hall, 5 x 18.
4. *The complete answer for halls up to 17 wide (certain).* A longer hall can be worse! "from 36" means every even length from 36 on. The first two rows
   were known, apart from 5 x 18. The complete answers in the other rows I found nowhere.

| lord | hall width | lengths that work |
|---|---|---|
| 1, 2 (the knight) | 3 | from 10 |
| 2, 3 | 5 | 16, from 20 |
| 3, 4 | 7 | 22, 30, from 36 |
| 4, 5 | 9 | 46, 48, from 54 |
| 5, 6 | 11 | 56, 68, 70, from 76 |
| 6, 7 | 13 | 92, 94, 96, from 102 |
| 7, 8 | 15 | 106, 122, 124, 126, from 134 |
| 8, 9 | 17 | 138, 154, 156, 158, 160, from 168 |

**How it was found.** First forget "one single loop" and only ask that every square gets two leaps. Call that a *pairing*. The lengths without a pairing
showed a clean pattern, which became proof A. Where a pairing exists, almost all the freedom sits in small closed chains of leaps, alternately used and
unused. Swapping used and unused keeps two leaps on every square but joins or splits loops. A search that keeps swapping (`src/lords.cpp`) melts dozens
of loops into one. Where it always got stuck at two loops, a linear program (`src/rings.py`) was asked why, and its answer became proof B.

**Proof A: short halls.** Write s = n+1. Number the columns 0, 1, ..., N-1. Two columns that are d = n or d = s apart are joined by exactly 2d leaps,
other columns not at all. Choose *host* columns H and *guest* columns G. The squares of H need 2(2n+1)|H| leap-ends. The other ends sit in G, which has
only 2(2n+1)|G| seats, or leak elsewhere. So no tour exists whenever

    2(2n+1)(|H| - |G|)  >  sum of 2d over all ordered pairs (host column, non-guest column) that are d = n or s apart.   (*)

Example: lord 12 in a hall of length 300. 144 host columns need 7200 leap-ends, 132 guest columns have 6600 seats, at most 576 ends leak. 24 are
missing. For every N <= n(2n+1) there is such a choice. Let k >= 1.

* *Stripes*, if 2s(k-1)+k <= N <= 2sk-k and k <= n. Put c = max(0, N-(2k-1)s). H = k stripes of k columns starting at c, c+2s, c+4s, ...; G = k-1
  stripes of k columns starting at c+s, c+3s, .... Only the first and the last column of each stripe leak, at most 2n leaps each, so the left side of
  (*) is 2k(2n+1), the right side at most 4kn, and the gap is at least 2k.
* *Two triangles and a bridge*, if N = 2sk+j with 1-k <= j <= k and k <= n-1. Write columns as y = ps+qn, so that leaps become steps on a square grid of
  points (p,q). Take the triangle {0<=p<=k, -p<=q<=0}, its mirror image under y -> N-1-y, which turns the corner (k,0) into (k+j-1, 1-j), and the
  rectangle with these two corners. (Different points are different columns, because k < n.) Points with p+q even are hosts, the others guests. A grid
  point has four neighbours, worth n, n, s, s, together the 2(2n+1) ends that a column needs. So steps inside the region cancel, and the gap is at least
  A-B, where A adds up the steps from the slanted sides off the board and B all other steps out of the region. One triangle alone has
  A = B = (k+1)(2n+1). Joining them takes 2js out of B and adds 2(j-2)n if j >= 2; it takes out 2(2-j)n and adds -2js if j <= 0; it takes out 2(2n+1) if
  j = 1. So the gap is always at least 2(2n+j) > 0.

These cases cover 1, 2, ..., n(2n+1) without a hole. A leap changes the colour of the square, so N must be even too. The same idea forbids N = 2n(n+1)+j
for j = 1 to n (triangles of side n, gap 2j) and for j = n+1 (n+1 stripes of n+1 columns). That is why n = 2, 4, 6 are odd ones out: the few lengths
before this second gap allow pairings but no single loop, and a(n) is the first even number after it: 16, 46, 92. The knight (n = 1) misses the rule
too: 4 and 8 allow pairings but no single loop, so he needs 10.

**Proof B: twice a square.** Let N = 2(n+1)^2. For a square let f be its distance from the nearer long wall (0 to n) and z its distance from the nearer
end (0, 1, ...). Mark the squares with z < n and f+z < n; those with n < z <= n+f; and the full columns k(2n+1)+n (k = 0..n) and k(2n+1) (k = 1..n+1).
Look at the leaps between marked squares (not counting those between the second and third kind). Every marked square has exactly two of them, so they
form rings. Along a ring the row keeps moving the same way round the cycle "x to x+-n, x to x+-(n+1)" of all 2n+1 rows; from a square in the middle row
the two ways round are mirror images, so they meet in the middle row again after 2n+1 leaps. So each ring has 4n+2 squares, and there are 2n+1 rings.
Now give weights: -2 if z < n; 0 on the full columns; +2 on marked squares of the second kind; elsewhere +1 in columns k(2n+1)+n+1 to k(2n+1)+2n and -1
in the other columns. Say that a leap leaves a ring if just one of its ends lies on it. Every leap leaves at most as many rings as its two weights add
up to, except near the ends: 4n leaps fall short by 2 and 4n^2 leaps by 1. The weights sum to -2n(n+1) and every square has two leaps, so in total the
rings are left at most -4n(n+1) + 8n + 4n^2 = 4n times. A single tour must leave each ring at least twice, 4n+2 times. Too many!

**The table.** A corner square has only two leaps, so every tour uses both. Cut one, slip in a *tile* (a suitable open tour of a hall of length L), and
a tour of length N becomes one of length N+L. So L/2 tours in a row settle all longer halls. The few other lengths fail by (*) or by rings and weights
as in proof B (`halls.json`).

**How it was checked.** `verify.py` replays every tour, checks (*) with the explicit columns for all n <= 32, recounts the rings of proof B for n <= 16,
and checks each entry of the table. Two max-flow programs, written separately, find that pairings are impossible exactly where proof A says so:
`src/flow.cpp` for n <= 16 and `src/flow2.cpp` for n <= 32 (even N up to 2(n+1)^2+10). On 13 x 76 the best pairing misses 18 leaps, the very number
Knuth reported in 1994. A SAT solver (`src/satcheck.py`) that knows none of this gives the same table up to 11 wide. On 5 x 16 a complete count gives 90
closed tours, 24 up to turning and mirroring, and exactly 3 of those are symmetric, as Jelliss states. On 5 x 18 there are 5925 pairings, and none of
them is a single loop.

**Reproduce.** The first line checks everything; the second finds a new tour; the third finds the rings (it needs ortools).

    python3 verify.py                  # about 10 seconds
    g++ -O3 -march=native -o lords src/lords.cpp && ./lords 12 302 60 1 tour.txt
    python3 src/rings.py 3 32

**Honest caveats.** The formula beyond n = 32 is a conjecture. The two proofs were found and checked here, not refereed by outsiders. "New" means: not
in the OEIS as of 25 Dec 2026, and I found no earlier publication. I know Chia and Ong's theorems only from papers that quote them, and I have not seen
the 2011 revision of Knuth's article in his book *Selected Papers on Fun and Games*.
