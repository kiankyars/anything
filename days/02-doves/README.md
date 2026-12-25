# Day 2 - Two turtle doves: Secret Santa for couples

**The new fact.** Whether two couples or two million come to your Secret Santa: if you pull names from a hat again and again
until nobody has themselves, their partner or a swap, you need between 12 and 15.21 tries on average. Among all parties of
couples and single guests, the unluckiest is exactly **four couples**.

## The question
Everybody's name goes into a hat, everybody pulls one. The draw is *legal* if
1. nobody gets their own name or their partner's, and
2. nobody swaps: if Ann draws Bob, Bob must not draw Ann.
3. (Optional, the "mirror rule") if Ann draws Bob, then Ann's partner must not draw Bob's partner.

If the draw is not legal, everything goes back into the hat. How often does it work?

## What was known
- The number encyclopedia OEIS lists the number of legal draws for 1 to 7 couples, without a formula:
  [A367537](https://oeis.org/A367537) (rules 1+2) and [A367538](https://oeis.org/A367538) (all three rules), by Jeremy F. Alm, 2023.
- A close relative, [A322750](https://oeis.org/A322750) by Russell Y. Webb, is dated 25 December 2018. It uses rules 1+2 and also wants all
  couples linked: no group of couples may give only among itself. Three days later a question was added:
  "Is there a way to compute the percentage of graphs satisfying the condition in the limit as n approaches infinity?"
  On 25 December 2026 it was still there without an answer. (Since 20 December 2026 the page links a table up to 225 couples by Vladeta Jovovic.)
- The simpler games are classics. In big parties, "not yourself" alone works 1 time in e = 2.72, and "not yourself, not your partner" 1 time in
  e^2 = 7.39 (S. Penrice, [Derangements, Permanents, and Christmas Presents](https://doi.org/10.1080/00029890.1991.11995765), Amer. Math. Monthly 1991).
  "Not yourself, no swaps" works 1 time in e^(3/2) = 4.48; that follows from A. Steinicke, M. Penz and B. Penz,
  [On a combinatorial problem in the Secret Santa ritual](https://arxiv.org/abs/2003.06269), 2020.
- That the draw is only fair if *all* slips go back after a mistake, also for couples, is explained in the blog Possibly Wrong
  ([2010](https://possiblywrong.wordpress.com/2010/10/24/deranged-secret-santa/),
  [2024](https://possiblywrong.wordpress.com/2024/12/15/another-secret-santa-puzzle/)). For groups without couples
  [R. Godino, T. Scoquart and T. Vercueil](https://github.com/thibthibaut/secret-santa-formula) have a formula for how unfair the shortcut is.

## What is new
1. **The percentage.** For more and more couples the chance tends to e^(-5/2) = 8.2085 %, one try in 12.18. Asking for linked
   couples does not change that limit, so this also answers the 2018 question. With the mirror rule it is e^(-3) = 4.9787 %, one try in 20.09.
2. **The unluckiest party.** Two couples: exactly 1 in 12. Three: 1 in 15. Four: 221/3360 = 1 in 15.20. After that every extra
   couple helps, for ever. Even if single guests may join, no party of couples and singles with at least one legal draw has a
   smaller chance than four couples and nobody else (eight singles need only 4.5 tries). With the mirror rule it is again four couples: 5/168 = 1 in 33.6.
3. **Exact counts for any size.** A proven formula and a fast step-by-step rule for both sequences. The first new numbers
   (8 couples) are 1,551,337,330,704 and 844,582,798,080; `src/` has 200 terms of each. (For rules 1+2 they also follow from Jovovic's table,
   through point 5.)
4. **Only 14 really different ways.** Forget the names and who is who inside a couple. Then the 2,652 legal draws of four couples
   show just 14 patterns (6 with the mirror rule). For 3, 5, 6, 7 couples it is 4, 87, 839, 10,212 patterns (2, 42, 438, 5,419).
   In 2023 OEIS editor Andrey Zabolotskiy wrote that such a count "would be of interest"
   ([discussion of A367537](https://oeis.org/history?seq=A367537)). All 14 are written out in `data.json`.
5. **A link.** Every draw splits into linked groups of couples, so A367537 and A322750 determine each other (for experts: one exponential
   generating function is exp of the other). Andrew Howroyd noted the same in 2024 for the version with swaps, [A322751](https://oeis.org/A322751).
6. **Numbers for an old warning.** Do not put only the bad slip back and pull again. With four couples pulling couple by couple, 33 % of such
   draws get stuck, and among the rest some legal outcomes are 15 times as likely as others. Other pulling orders do not cure it: 26 to 33 %
   get stuck, and the 15 never falls below 8. The warning itself is old (see above); the numbers for four couples without swaps are new.

A small coincidence: the 2018 entry thanks the seven other members of the gift group that inspired it. That makes eight
people, so presumably four couples - the unluckiest number of couples there is, in the version of the rules used there too (11/168 = 1 in 15.27).

| couples | legal draws (rules 1+2) | tries | legal draws (rules 1+2+3) | tries |
|--:|--:|--:|--:|--:|
| 2 | 2 | 12.00 | 0 | - |
| 3 | 48 | 15.00 | 32 | 22.50 |
| 4 | 2,652 | 15.20 | 1,200 | 33.60 |
| 5 | 251,328 | 14.44 | 126,720 | 28.64 |
| 8 | 1,551,337,330,704 | 13.49 | 844,582,798,080 | 24.77 |
| 60 | (198 digits) | 12.34 | (198 digits) | 20.60 |
| ever more | | 12.18 | | 20.09 |

## How it was found
Think of a couple in which one gives to the other as two people glued together. Counting with glue, adding and subtracting,
gives an exact sum. Its generating function obeys a small differential equation, and that turns into a one-line rule. If P(n)
is the chance for n couples, then
`P(n) = P(n-1) + 3 P(n-2)/((2n-1)(2n-3)) + 2 P(n-3)/((2n-1)(2n-3)(2n-5)) + (a correction that dies out extremely fast)`.
The two added terms are positive and soon far bigger than the correction: that is why every extra couple helps.
In a big party a blind draw breaks on average one "not yourself", one "not your partner" and half a "no swaps" rule: 5/2 in total,
which is where e^(-5/2) comes from. Full proofs: `src/proofs.txt`.

## How it was checked
- All 14 known values come out right. So do all 226 values of the A322750 table, through the link of point 5 (17 of them in `verify.py`).
- A second program that uses no formula, only additions (households arrive one at a time), agrees for 1 to 15 couples, both rule sets.
- A separate check, written from the rules alone, agrees too: `src/couples.cpp` lists which couple gives to which (run for 1 to 11 couples,
  both rule sets), and a count in `verify.py` fills the rings of givers person by person (rules 1+2, run up to 225 couples).
- The pattern counts come from a formula for symmetries (Burnside's lemma). Listing the patterns directly gives the same up to 8 couples.
- The step from generating function to rule is a polynomial identity, checked exactly. "For ever" rests on a finite check plus an induction
  step. Apart from the proof, `verify.py` traps the limits: between 0.08208498 and 0.08208501, and between 0.04978702 and 0.04978712.

## Reproduce
- `python3 verify.py` (standard library only, a few seconds of computing) prints one PASS/FAIL line per claim.
- `python3 src/formula.py`, `python3 src/insertion.py 1 11`, `python3 src/patterns.py`, `python3 src/patching.py`, `python3 src/make_data.py`,
  `g++ -O3 -o /tmp/couples src/couples.cpp && /tmp/couples 1 10`.
- `node src/test_sampler.js` tests `src/sampler.js`, the fair draw for your own party. It shuffles until the draw is legal. Every shuffle is
  equally likely, so every legal draw is equally likely too. It also counts the legal draws exactly for any couples + singles,
  tells which pattern you got, and (bonus, rules 1+2 only) handles households of any size.

## Honest caveats
- That the limit is e^(-5/2) is a natural guess for anyone who knows Poisson statistics, and a specialist would call its proof routine
  (see for example Greenhill, Janson, Kim and Wormald, [Permutation pseudographs and contiguity](https://www2.math.uu.se/~svantejs/papers/sj140.pdf), 2002).
  New are the written proof, the exact counts and the four-couples theorem. I found none of them in the OEIS on 25 December 2026
  or in web and arXiv searches; I may have missed something.
- For rules 1+2 the counts up to 225 couples were already hidden in Jovovic's table for A322750 (use the link of point 5).
  For the mirror rule I found no further terms anywhere.
- "Unluckiest" is about couples and singles with at least one legal draw (one couple alone has none). Bigger households can be unluckier.
- The dip at four couples can be seen in the fractions printed with A322750 since 2018 (linked couples, 2 to 7 of them). New is the
  proof that nothing worse ever comes, however many couples and singles there are.
- "Tries" is an average. One party in twelve to fifteen is done after the first pull; some will need fifty.
- The proofs were checked by computer where possible, but no outside mathematician has read them. `oeis.md` is a draft, not submitted.
