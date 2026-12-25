# Twelve drummers drumming

**Put sixty beats on a circle. Twelve drummers can share them: each hits five beats by starting somewhere and jumping
ahead by the same number of beats four times, no two use the same jump, and every beat is hit exactly once.
On a straight line nobody has managed this yet, and a computer search shows it is impossible with 21 drummers or fewer.**

## The question
The composer Tom Johnson asked this in 2004. Take 5n beats in a row and n drummers. Each drummer plays five beats
a, a+d, a+2d, a+3d, a+4d at a steady tempo d. No two drummers may use the same tempo, and every beat must be played
exactly once. This is a *perfect rhythmic tiling* with quintuplets.

What was known:
- Triplets (3 beats each) work for many n: OEIS [A261516](https://oeis.org/A261516).
- Quadruplets (4 beats each) first work at 60 beats with 15 drummers, found in 2004 by S. B. Ekhad and L. Pudwell
  and by readers of *Pour la Science*: OEIS [A261517](https://oeis.org/A261517).
- H. Grochowski, J. Grytczuk and J. Przybyło, *Perfect rhythmic tilings*, [arXiv:2612.27446](https://arxiv.org/abs/2612.27446)
  (16 Dec 2026), proved that quintuplet tilings exist once n is large enough. Their proof does not say how large.
  They write that no explicit quintuplet tiling seems to be known, and a counting guess puts the first one near n = 37.

## What is new
**1. Loops exist (beats on a circle).** Put the beats 0, 1, ..., 5n-1 on a circle, like the seconds of a minute.
A drummer with step d starting at a hits a, a+d, ..., a+4d, counting round the circle. We ask: every beat hit once,
all steps different. Two technical rules: d and -d sound the same (one jumps forward, one backward), so 1 <= d <= 5n/2;
and steps n and 2n both give "every n-th beat", so only n is allowed. Johnson called wrap-around tilings "open" and
looked at them for duplets and triplets in his 2004 IRCAM lecture ([copy at the OEIS](https://oeis.org/A261517/a261517_2.pdf));
we found nothing on quintuplet loops. The number T(n) of such loops is

| n (drummers) | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| beats | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 | 45 |
| T(n) | 1 | 0 | 0 | 0 | 0 | 240 | 560 | 1280 | 22680 |

Turning the circle gives 5n copies of each loop, so up to turning there are 8, 16, 32, 504 loops for n = 6, 7, 8, 9.
- The smallest crew is **six drummers on 30 beats**, steps 1, 2, 4, 8, 11, 14, for example
  `1:0 2:14 4:11 8:5 11:25 14:12` (step:start). Up to turning, mirroring and multiplying the circle by a number
  prime to 30, the 240 loops form **exactly two** classes. Each loop has a hidden symmetry: the first one is left
  unchanged by x -> 19x + 9 (mod 30).
- **Twelve drummers on 60 beats**: there are many. Our team's counting program finds T(12) = 579,840 loops
  (9,664 up to turning). This number comes from one program so far; the loops we store are all checked. In some, ten of the twelve drummers finish their five beats inside one round, e.g.
  `1:0 2:45 3:25 4:40 6:11 7:58 8:6 11:10 13:7 14:13 21:15 26:24`.

**2. If every drummer must finish inside one round** (4d < 5n), there is no loop for 2 <= n <= 12 (checked here) and
none up to n = 18 (our team's other program).

**3. On a straight line there is no quintuplet tiling with n <= 21** (up to 105 beats). This rests on a small lemma.
- *Lemma.* The largest possible tempo is L = floor((5n-1)/4) (five beats must fit in 5n). L is exactly the n-th
  number that is not a multiple of 5. So exactly n tempos not divisible by 5 are available, and floor((n-1)/4) that are.
- *Residue argument.* Sort the beats into 5 classes by their remainder mod 5; each class has n beats. A drummer whose
  tempo is not a multiple of 5 hits every class once. A drummer whose tempo is a multiple of 5 stays in one class
  and hits it 5 times. So every class holds the same number u of such drummers. A tiling therefore uses all n
  "non-multiple" tempos except 5u of them, plus 5u multiples of 5. (This is the k = 5 case of the paper's condition.)
- For n <= 20 there are fewer than five multiples of 5 below L, so u = 0 and the tempo set is completely forced:
  all of 1..L except 5, 10, 15, 20. A computer search then finds nothing, quickly. For n = 21 the case u = 1 is a
  bigger search (5.8 million nodes); it also finds nothing.

## How it was found and checked
- Loops: our team's first counting program found the numbers; `src/xcyc.cpp` (dancing links, written separately)
  gives the same T(n) for n = 1..9, and `verify.py` counts n = 1..7 again from scratch in plain Python and checks the
  two-class statement for n = 6 by listing all 240 loops.
- Line: `src/xc.cpp` (dancing links with the residue structure built in) and `src/lr.cpp` (a different method: fill the
  leftmost or rightmost empty beat) agree on every case they both ran. First they reproduce known counts: xc gives
  A261516 for n = 5..12 and A261517 for n = 15, 16; on triplets (n = 7..11) both split the A261516 counts by u in the
  same way as a plain search.
  The case n <= 20 (u = 0) was confirmed by four programs, two of them by a second researcher in our team.
  The case n = 21, u = 1 has so far been run by `xc.cpp` only.
- The near miss in `data.json` (19 drummers on 105 beats, 10 holes) shows how close one can get at n = 21.

## Reproduce
`python3 verify.py` (standard library, about 10 s of CPU) prints one PASS line per check.
C++: `g++ -O3 -march=native -o xc src/xc.cpp && ./xc 5 21 2` (u = 1), `./xc 5 20 1` (u = 0), `./lr 20 0`,
`g++ -O3 -o xcyc src/xcyc.cpp && ./xcyc 9 0` (loops), `./xcyc 12 1` (within one round). `src/make_data.py` writes data.json.

## Honest caveats
- The circle version is our own definition. "Not in the OEIS as of 25 Dec 2026, and we found no earlier publication."
  We could not read J.-P. Davalan's 2011 tables (*Perspectives of New Music* 49), which may contain small cases.
- "No line tiling for n <= 21" is a computer proof by exhaustive search. n <= 20 is confirmed by several programs;
  n = 21 by one program so far. The first quintuplet line tiling, if the counting guess is right, needs about 30 drummers.
- T(12) = 579,840 is computed once; T(n) for n <= 9 is computed by two programs, and n <= 7 also in plain Python.
