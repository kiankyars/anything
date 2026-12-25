# Day 10. Ten lords a-leaping: how long a hall do they need?

**The question.** A chess knight leaps 1 one way and 2 the other. Let a lord leap `n` one way and `n+1` the other.
Put him in a hall that is `2n+1` squares wide (in anything narrower he gets stuck). How long must the hall be before he
can visit every square exactly once and leap back to where he started? Call the shortest length `a(n)`.

**What was known.** Donald Knuth asked this in [Leaper Graphs](https://arxiv.org/abs/math/9411240) (1994) and in the OEIS as
[A152138](https://oeis.org/A152138). Eleven values were known: 10, 16, 22, 46, 56, 92, 106, 138, 172, 212, 254. They are due to
E. Bergholt (1918), George Jelliss, Knuth, and Michael Juenger, who used a travelling-salesman program and reached n = 11 in 2010.
The best general lower bound I know of is Knuth's, about n^2 + 6n (repeated in N. Beluhov,
[Leaper Tours](https://arxiv.org/abs/2104.13017), 2022).

**What is new.**

1. A rule that holds for **every** n: no closed tour exists if the hall is `n(2n+1) = 1+2+3+...+2n` long or shorter.
2. That limit is sharp as far as I could look. For n = 3, 5 and every n from 7 to 30 the answer is simply
   **the smallest even number above 1+2+...+2n**. So the list continues

   a(12) = 302, a(13) = 352, a(14) = 408, a(15) = 466, a(16) = 530, a(17) = 596, a(18) = 668, a(19) = 742, a(20) = 822,
   and so on up to a(30) = 1832.

I conjecture that this goes on for all n >= 7. That part is **not proved**; the lower limit is.

**How it was found.** First forget "one single loop" and only ask that every square gets exactly two leaps. That is a
matching problem, and a computer settles it instantly. The widths where it fails showed a clean pattern, which became
the proof below. For the first width that survives, almost all the freedom sits in small "rings" of leaps, alternately
used and unused. Swapping used and unused around a ring keeps two leaps on every square but joins or splits loops. A
search that keeps swapping (`src/lords.cpp`) melts dozens of loops into one, in seconds for n = 12, in minutes for n = 30.

**Why shorter halls fail (the proof).** Write s = n+1 and number the columns 0, 1, ..., N-1.
Two columns that are d = n or d = s apart are joined by exactly 2d leaps; other columns are not joined at all.
Pick some *host* columns H and *guest* columns G. Each of the 2n+1 squares of a host column needs two leap-ends. A leap from H
ends in G, where there are only 2(2n+1)|G| seats, or it leaks to a non-guest column, and leaks are limited by the number of leaps
that exist. So a tour is impossible whenever

    (2n+1)(|H| - |G|)  >  sum of d over all pairs (host column, non-guest column) that are d = n or s apart.     (*)

For every N <= n(2n+1) there is such a choice. Let k >= 1.

* *Stripes*, if 2s(k-1)+k <= N <= 2sk-k and k <= n. Put c = max(0, N-(2k-1)s). H = k stripes of k columns starting at
  c, c+2s, c+4s, ...; G = k-1 stripes of k columns starting at c+s, c+3s, .... Only the first and the last column of each stripe
  leak, n each, so the left side is k(2n+1), the right side at most 2kn, and the gap is k.
* *Two triangles and a bridge*, if N = 2sk+j with 1-k <= j <= k and k <= n-1. Write columns as y = ps+qn, so that leaps are steps
  on the square grid of points (p,q). Take the triangle {0<=p<=k, -p<=q<=0}, its mirror image under y -> N-1-y (corner at
  (k+j-1, 1-j)), and the rectangle that joins the two corners. Points with p+q even are hosts, the others guests. Count the
  border: each triangle alone balances exactly (its slanted side is the edge of the board), and joining them saves
  leaks: the gap in (*) is 2n+j if j >= 2 or j <= 0, namely js-(j-2)n or (2-j)n+js, and 2n+1 if j = 1. Always positive.

These two cases cover 1, 2, ..., n(2n+1) without a hole. Also N must be even: each leap changes the colour of the square, so a closed
tour needs an even number of squares. Hence a(n) is at least the smallest even number above n(2n+1).

The same count forbids a second band, 2n(n+1) < N <= (n+1)(2n+1) = 1+2+...+(2n+1). That explains the odd ones out: for n = 2, 4, 6
the few widths before the second band allow pairings but no single loop, and a(n) is the first even number *after* it: 16, 46, 92.
(n = 1 is special: 10.)

**How it was checked.** `verify.py` replays every tour square by square, and checks (*) with explicit columns for every forbidden
N and every n up to 30. It also does an exhaustive search, using none of the theory, on the few short halls that this count does not
rule out: 3 x 2 to 3 x 8, 5 x 12, 5 x 14, 9 x 38 and 9 x 40. Separately, a max-flow program (`src/flow.cpp`) confirmed for every even N and
n up to 16 that no pairing exists exactly where the proof says so. And a SAT solver (`src/satcheck.py`), which knows nothing of the
proof, found its own tours for n = 1 to 10, 12, 14, 16 and found none on every shorter even hall for n = 1 to 5.

**Reproduce.** `python3 verify.py` (a few seconds). To search again:
`g++ -O3 -march=native -o lords src/lords.cpp && ./lords 12 302 60 1 tour.txt`.

**Honest caveats.** The values up to a(30) are certain: each has a tour you can replay and a counting proof below it. The formula for
all larger n is a conjecture. "New" means: not in the OEIS as of 25 Dec 2026, and I found no earlier publication; somebody may
have computed a few of these privately.

**Files.** `tours.json` holds all 30 tours (compressed letters), `data.json` the numbers and small boards for the web page.
