# Twelve drummers drumming

**Twenty-one drummers can share a repeating round of 105 beats. In every round each of them plays one group of five
evenly spaced strokes, no two use the same spacing, and every beat is played by exactly one drummer. No smaller band can
do this, apart from a lone drummer on five beats. If a group may run on into later rounds, six drummers on 30 beats are
enough. On a straight line, without repeats, no such rhythm seems to be known yet.**

## The question
The composer Tom Johnson asked this in 2004. Take 5n beats in a row and n drummers. Each drummer plays five beats
a, a+d, a+2d, a+3d, a+4d at a steady tempo d. No two drummers may use the same tempo, and every beat must be played
exactly once. This is a *perfect rhythmic tiling* with quintuplets.

What was known:
- Triplets (3 beats each) work for many n: OEIS [A261516](https://oeis.org/A261516).
- Quadruplets (4 beats each) first work at 60 beats with 15 drummers, found in 2004 by S. B. Ekhad, L. Pudwell and D. Zeilberger
  and by readers of *Pour la Science*: OEIS [A261517](https://oeis.org/A261517).
- Quintuplets: J.-P. Davalan's [web pages](https://jeux-et-mathematiques.davalan.fr/rythm/index.html) (2002-2014) say that
  Davalan's computer searches found none on the line for n = 2 to 27.
- H. Grochowski, J. Grytczuk and J. Przybyło, *Perfect rhythmic tilings*, [arXiv:2612.27446](https://arxiv.org/abs/2612.27446)
  (16 Dec 2026), proved that quintuplet tilings exist once n is large enough, without saying how large. They write
  that no explicit quintuplet tiling seems to be known; their counting heuristic expects the first one near n = 37.
- Circles are not a new idea. Johnson allowed tilings that wrap around ("open" tilings); a lecture of 2004 at IRCAM
  ([copy at the OEIS](https://oeis.org/A261517/a261517_2.pdf)) treats them only for duplets and triplets. Davalan went
  further: a search engine still shows a circle from Davalan's site with four strokes, twelve drummers on 48 beats, each inside one round.
  The old site had a section "Circular Perfect Rhythmic Tilings" with tables. That section is offline (25 Dec 2026), so
  **we do not know whether five strokes are in it**. N. Alon, M. Dębski, J. Grytczuk and J. Przybyło
  ([arXiv:2603.02786](https://arxiv.org/abs/2603.02786)) use a circle as a tool: with very many drummers, nearly all fit.

## What we found (new as far as we can tell)
**1. Loops (beats on a circle).** Put the beats 0, 1, ..., 5n-1 on a circle, like the seconds of a minute. A drummer
with step d starting at a hits a, a+d, ..., a+4d, counting round the circle. Every beat must be hit once, and no two
drummers may play the same pattern, not even turned to another place. In terms of steps: all different, 1 <= d <= 5n/2
(d and -d give the same pattern), and never 2n (steps n and 2n both hit every n-th beat).
T(n) counts the loops, each turning of the circle separately:

| n (drummers) | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| T(n) | 1 | 0 | 0 | 0 | 0 | 240 | 560 | 1280 | 22680 | 32000 | 282040 | 579840 |
| up to turning | 1 | 0 | 0 | 0 | 0 | 8 | 16 | 32 | 504 | 640 | 5128 | 9664 |

(For n >= 2 each loop has exactly 5n different turnings.) The rule about 2n matters twice here: without it two drummers
could share 10 beats (0 2 4 6 8 and 1 5 9 3 7, steps 2 and 4), and twelve would have 592 more loops up to turning.
- **Six drummers on 30 beats** is the smallest band (a lone drummer on 5 beats aside), e.g.
  `1:0 2:14 4:11 8:5 11:25 14:12` (step:start). Half of the 240 loops use the steps 1, 2, 4, 8, 11, 14, the other
  half 2, 4, 7, 8, 13, 14 (the first set times 7, counted round the circle).
  Up to turning, mirroring and multiplying by a number without a common factor with 30, there are **exactly two** loops,
  each with a hidden symmetry: the one above is unchanged by x -> 19x + 9 (mod 30).
- **Twelve drummers on 60 beats**: at best ten of the twelve finish inside one round (8 loops up to turning), e.g.
  `1:0 2:45 3:25 4:40 6:11 7:58 8:6 11:10 13:7 14:13 21:15 26:24`.

**2. Every drummer inside one round** (4d < 5n, as in Johnson's open triplet example). Now the five strokes of a group are
evenly spaced in time; then 5n-4d beats pass until the drummer's next group. With 21 drummers on 105 beats it works:
`16:0 1:1 8:6 17:61 22:25 10:74 23:10 6:11 20:20 9:50 24:99 12:27 25:67 5:21 13:44 4:81 26:72 19:82 11:43 15:73 3:46`.
It uses the steps 1..26 except 2, 7, 14, 18, 21. **There is none for 2 <= n <= 20, so 21 is the smallest crew**
(n = 20 took two different programs 1.0 and 8.2 billion positions). Why 21? Up to n = 20 the facts below leave only one
possible set of steps; at n = 21 there are suddenly about 20,000. A rough counting guess expects less than one loop up to
turning for n = 20, and about 14,000 for n = 21.

## Two facts behind it, and a re-check of the straight line
- *Lemma.* Five beats must fit in 5n, so the largest tempo is L = floor((5n-1)/4). L is exactly the n-th number that
  is not a multiple of 5 (the m-th such number is floor((5m-1)/4)). So exactly n tempos not divisible by 5 are
  available, and floor((n-1)/4) that are.
- *Residue theorem.* Sort the beats into 5 classes by their remainder mod 5; each class has n beats. A drummer whose
  tempo is not a multiple of 5 hits every class once; a drummer whose tempo is a multiple of 5 hits one class 5
  times. So every class holds the same number u of the second kind, and a tiling uses all n "non-multiple" tempos
  except 5u of them, plus 5u multiples of 5. (The new paper states the same divisibility condition.) For n <= 20 fewer than
  five multiples of 5 lie below L, so u = 0 and the tempos are forced. All this holds on the line and within one round.
- On the line our searches find none for 2 <= n <= 21 (best near miss: two drummers short at n = 21, in `data.json`). This is
  **not new**: Davalan's pages go to 27.

## How it was found and checked
- `src/referee.cpp` is a later, independent check, written from the definition. It gives the same T(n) for n <= 12, none within
  one round for n <= 20 (from n = 17 on with the steps the residue theorem forces) and none on the line for n <= 21 (all tempos).
  It also reproduces A261516 for n = 5..13, A261517 for n = 15, 16, and the 21-drummer loop from four of its drummers.
- Loops: `src/loop.cpp` found the numbers; `src/xcyc.cpp` (dancing links) agrees for n <= 10, a second researcher's
  program for n <= 11. `verify.py` recounts n <= 8 in plain Python and lists all 240 loops for n = 6.
- Within one round: `src/beats.cpp` found the 21-drummer loop (random restarts); `verify.py` checks it beat by beat. "None" also
  comes from `xcyc.cpp` and a second researcher's program (n <= 19), `beats.cpp` (n = 19, 20) and `verify.py` (n <= 14).
- Line: `src/xc.cpp` (dancing links) and `src/lr.cpp` (fills the leftmost or rightmost empty beat) agree wherever both ran.

## Reproduce
`python3 verify.py` (standard library, about 15 s of CPU) prints one PASS line per check and exits 1 on a failure.
C++ (a processor with AVX-512, Ice Lake or newer): `g++ -O3 -march=native -std=c++17 -o referee src/referee.cpp`, then
`./referee 5 12 C all` (T(12)), `./referee 5 19 R free` (within one round), `./referee 5 21 L all` (line) and
`./referee 3 11 L all` (a known triplet count) take seconds each; `./referee 5 20 R free` takes about two minutes.
Others: `g++ -O3 -o xcyc src/xcyc.cpp && ./xcyc 9 0`, `g++ -O3 -o xc src/xc.cpp && ./xc 5 20 1`. `src/make_data.py` writes data.json.

## Honest caveats
- Is it new? The numbers are not in the OEIS (25 Dec 2026) and we found them nowhere else. But we could not open Davalan's
  old page on circular tilings (at the site's new address, the [chapter](https://jeux-et-mathematiques.davalan.fr/rythm/ryt4.html) that has them
  in its title shows none) or the article in *Perspectives of New Music* 49 (2011). If the tables there reach five strokes, Davalan was first.
- "None" always means a complete computer search, not a proof on paper. At least two different programs agree each time.
- Our own counting guess puts the first line tiling at about 31 drummers. It is only a guess.
