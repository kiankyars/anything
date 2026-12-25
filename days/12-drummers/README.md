# Twelve drummers drumming

**Twenty-one drummers can share a repeating round of 105 beats: once per round each plays a group of five evenly
spaced strokes, no two drummers keep the same speed, and every beat is played by exactly one drummer. With 2 to 18
drummers this is impossible. If a group may spill over into the next round, six drummers on 30 beats already work.
On a straight line (no repeats) nobody has managed it, and a computer search shows it is impossible up to 21 drummers.**

## The question
The composer Tom Johnson asked this in 2004. Take 5n beats in a row and n drummers. Each drummer plays five beats
a, a+d, a+2d, a+3d, a+4d at a steady tempo d. No two drummers may use the same tempo, and every beat must be played
exactly once. This is a *perfect rhythmic tiling* with quintuplets.

What was known:
- Triplets (3 beats each) work for many n: OEIS [A261516](https://oeis.org/A261516).
- Quadruplets (4 beats each) first work at 60 beats with 15 drummers, found in 2004 by S. B. Ekhad and L. Pudwell
  and by readers of *Pour la Science*: OEIS [A261517](https://oeis.org/A261517).
- H. Grochowski, J. Grytczuk and J. Przybyło, *Perfect rhythmic tilings*, [arXiv:2612.27446](https://arxiv.org/abs/2612.27446)
  (16 Dec 2026), proved that quintuplet tilings exist once n is large enough, without saying how large. They write
  that no explicit quintuplet tiling seems to be known; their counting heuristic expects the first one near n = 37.
- Johnson also allowed tilings that wrap around ("open" tilings), but his 2004 IRCAM lecture
  ([copy at the OEIS](https://oeis.org/A261517/a261517_2.pdf)) treats them only for duplets and triplets.

## What is new
**1. Loops (beats on a circle).** Put the beats 0, 1, ..., 5n-1 on a circle, like the seconds of a minute. A drummer
with step d starting at a hits a, a+d, ..., a+4d, counting round the circle. Every beat must be hit once and all
steps must differ. Two rules make "different step" mean "different rhythm": d and -d sound the same (forward or
backward), so 1 <= d <= 5n/2; and steps n and 2n both hit every n-th beat, so only n is allowed.
T(n) counts the loops, each turning of the circle separately (this precise setup is ours):

| n (drummers) | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| beats | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 | 45 | 50 |
| T(n) | 1 | 0 | 0 | 0 | 0 | 240 | 560 | 1280 | 22680 | 32000 |

For n >= 2 each loop has exactly 5n different turnings, so up to turning there are 8, 16, 32, 504 and 640 loops for n = 6..10.
- **Six drummers on 30 beats** is the smallest band (a lone drummer on 5 beats aside), e.g.
  `1:0 2:14 4:11 8:5 11:25 14:12` (step:start). Half of the 240 loops use the steps 1, 2, 4, 8, 11, 14, the other
  half 2, 4, 7, 8, 13, 14 (the first set times 7, counted round the circle).
  Up to turning, mirroring and multiplying the circle by a number prime to 30, there are **exactly two** loops.
  Each has a hidden symmetry: the one above is unchanged by x -> 19x + 9 (mod 30).
- **Twelve drummers on 60 beats** work in many ways. Our team's counting program finds T(11) = 282,040 and
  T(12) = 579,840 (9,664 up to turning); these two counts have been made once so far.
  The loops stored in `data.json` are all checked; in some, ten of the twelve drummers finish inside one round, e.g.
  `1:0 2:45 3:25 4:40 6:11 7:58 8:6 11:10 13:7 14:13 21:15 26:24`.

**2. Every drummer inside one round** (4d < 5n, as in Johnson's open triplet example). With 21 drummers on 105 beats
everybody finishes within one round, so each keeps a perfectly steady beat at a tempo of their own, round after round:
`16:0 1:1 8:6 17:61 22:25 10:74 23:10 6:11 20:20 9:50 24:99 12:27 25:67 5:21 13:44 4:81 26:72 19:82 11:43 15:73 3:46`.
It uses the steps 1..26 except 2, 7, 14, 18, 21; the steps 5, 10, 15, 20, 25 sit one in each class mod 5, as the residue
theorem below demands. There is none for 2 <= n <= 18 (two team programs; a third, here, up to 16) and none for
n = 19 (one program so far). n = 20 is still being searched, so we cannot yet say that 21 is the smallest crew.

**3. On a straight line there is no quintuplet tiling with n <= 21** (up to 105 beats).
- *Lemma.* Five beats must fit in 5n, so the largest tempo is L = floor((5n-1)/4). L is exactly the n-th number that
  is not a multiple of 5 (the m-th such number is floor((5m-1)/4)). So exactly n tempos not divisible by 5 are
  available, and floor((n-1)/4) that are.
- *Residue theorem.* Sort the beats into 5 classes by their remainder mod 5; each class has n beats. A drummer whose
  tempo is not a multiple of 5 hits every class once; a drummer whose tempo is a multiple of 5 hits one class 5
  times. So every class holds the same number u of the second kind, and a tiling uses all n "non-multiple" tempos
  except 5u of them, plus 5u multiples of 5. (The paper states the same divisibility condition.)
  The same proof works on the circle.
- For n <= 20 fewer than five multiples of 5 lie below L, so u = 0 and the tempos are forced: all of 1..L except the
  multiples of 5. A computer search then finds nothing, quickly. For n = 21 the case u = 1 is a bigger search
  (5.8 million nodes here, 21.7 million in a second researcher's different program); both find nothing.

## How it was found and checked
- Loops: our team's counting program `src/loop.cpp` found the numbers; `src/xcyc.cpp` (dancing links, written
  separately) gives the same T(n) for n = 1..9, and a second researcher's program agrees for n = 1..10. `verify.py`
  recounts n = 1..7 in plain Python and checks the two-class statement for n = 6 by listing all 240 loops.
  "Within one round": `xcyc` with all steps (n <= 12) and with the forced steps (n <= 16), `verify.py` for n <= 9.
  The 21-drummer loop was found by our team's `src/beats.cpp` (random restarts); `verify.py` checks it beat by beat.
- Line: `src/xc.cpp` (dancing links with the residue structure built in) and `src/lr.cpp` (a different method: fill the
  leftmost or rightmost empty beat) agree wherever both ran. First they reproduce known counts: xc gives A261516 for
  n = 5..12 and A261517 for n = 15, 16; on triplets (n = 7..11) both split the A261516 counts by u like a plain search.
  n <= 20 was confirmed by four programs (two by a second researcher in our team), n = 21 by two.
- Searches that tried to *find* a line tiling (random walks, large-neighbourhood search) found none; the best came
  within two drummers at n = 21 and n = 24 (a near miss is in `data.json`). SAT and CP solvers could not even
  re-find the known quadruplet tilings in the time we gave them.

## Reproduce
`python3 verify.py` (standard library, about 12 s of CPU) prints one PASS line per check and exits 1 on a failure.
C++: `g++ -O3 -o xc src/xc.cpp && ./xc 5 20 1` (line, u = 0) and `./xc 5 21 2` (u = 1); `g++ -O3 -o lr src/lr.cpp && ./lr 20 0`;
`g++ -O3 -o xcyc src/xcyc.cpp && ./xcyc 9 0` (loops), `./xcyc 16 2` (within one round); `./loop 5 12` for T(12);
`g++ -O3 -march=native -o beats src/beats.cpp` (needs AVX-512) for the 21-drummer search. `src/make_data.py` writes data.json.

## Honest caveats
- The circle version with these rules is our own definition. Not in the OEIS as of 25 Dec 2026, and we found no
  earlier publication; but we could not read J.-P. Davalan's 2011 tables (*Perspectives of New Music* 49).
- "No line tiling for n <= 21" is a computer proof by exhaustive search, each case done by at least two programs.
  Our own counting guess puts the first line tiling at about 31 drummers.
- T(11) and T(12) are computed once (`loop.cpp`); T(n) for n <= 10 by at least two programs, n <= 7 also in Python.
