# Day 3 - Three French hens: Poulet numbers in a row

*Poulet* is French for chicken. Poulet numbers (after Paul Poulet, 1926) are the composite numbers n with
2^(n-1) = 1 (mod n), i.e. 2^(n-1) leaves remainder 1 when divided by n: 341, 561, 645, 1105, ...
Odd primes always do this, so these are the numbers that fool the simplest prime test.
So: what can three Poulet hens do together?

## The questions
1. Can three **consecutive** Poulet numbers be evenly spaced (like 3, 5, 7 for primes)?
2. Can three Poulet numbers form a **geometric** row, each the same multiple of the one before?

## What was known
- Richard Pinch listed all 101,629 Poulet numbers below 10^12 (OEIS [A001567](https://oeis.org/A001567) b-file).
  Jan Feitsma and William Galway found all 118,968,378 below 2^64; their counts are in [A055550](https://oeis.org/A055550).
  (The 2^64 file itself was offline today: the CECM page returns "404".)
- A Poulet number can be divisible by p^2 only if p is a *Wieferich prime*, 2^(p-1) = 1 (mod p^2).
  Only 1093 and 3511 are known; there are no others below 6.7 x 10^15 (Dorais and Klyve, 2011). See A158358, A247830.
- A. Rotkiewicz proved there are infinitely many arithmetic rows of three Poulet numbers. A survey of 2000
  (Acta Math. Inform. Univ. Ostraviensis 8) lists the smallest rows of 3, 4 and 5: 561, 2465, 4369 / 1729 ... 188461 /
  172081 ... 625921. Rotkiewicz's paper of 1964, "Sur les progressions arithmétiques et géométriques formées de trois nombres
  pseudopremiers distincts" (Acta Arith. 10 (1964), 325-328) is about *geometric* rows too, and so is "Sur les progressions
  géométriques formées de k nombres pseudopremiers distincts" (Rend. Circ. Mat. Palermo 13 (1964), 369-372). I could not open
  either (bot check), so the first steps of the argument below may well be there already. For squares they are: "Sur les nombres
  pseudopremiers carrés" (Elem. Math. 20 (1965), 39-40), as quoted in E. Lieuwens' thesis of 1971.
- Which single primes q make 1093 q a Poulet number is in [A273471](https://oeis.org/A273471) (Felix Fröhlich and Max Alekseyev, 2016)
  and on [Gérard Michon's page](http://www.numericana.com/answer/pseudo.htm#wieferich): the same rule as below, for one prime.
- Twin Poulet numbers: only 4369, 4371 below 2^64 (A001567).

## What is new
**Headline.** There are exactly **7,834,968,050** trios of Poulet numbers in which each is 1093 times the one before
(w, 1093w, 1093^2 w): not infinitely many. The smallest is **3277, 3581761, 3914864773**; the largest has 321 digits.

Also new, each checked:
- Every geometric trio of Poulet numbers below 4.4 x 10^31 has ratio 1093 or 3511. Below 2^64 (the limit of the
  big Feitsma-Galway list) there are exactly **259** of them: 218 with ratio 1093 and 41 with ratio 3511.
  (Below 10^18: 158; below 10^19: 235.) The smallest with ratio 3511 is 76725091, 269381794501, 945799480493011.
- No four Poulet numbers below 3 x 10^47 form a geometric row (one of them would be divisible by p^3 for a Wieferich
  prime p; that never happens for 1093 or 3511, and any other Wieferich prime is above 6.7 x 10^15).
- If ten large *probable* primes in 2^3510 - 1 are really prime, there are exactly 42,728,304,372,875,246 trios
  with ratio 3511. (Conditional; see caveats.)
- Three in a row: **no three consecutive Poulet numbers below 10^12 are evenly spaced.** The closest call is
  7808593, 7814401, 7820201, gaps 5808 and 5800 (in all other consecutive triples the gaps differ by 12 or more).
  The tightest flock of three: 665281, 665333, 665401 (span 120; the next tightest spans 204).
- No arithmetic row of 8 Poulet numbers ends below 10^12 (asked on primepuzzles.net, Puzzle 170). The smallest rows
  of 6 and 7 (last terms 24908785921 and 526092444001) were posted there by A. Jameel in April 2026; I confirm them.
  (A later reply there, by Bas van Dorst in October 2026, is about [another question](https://github.com/basvandorst/praime/blob/main/writeup/170.md).)

The trio counts and the "three in a row" result are not in the OEIS (searched 25 Dec 2026), and I found no earlier
publication of them.

## Why there are only finitely many (the idea)
Say a < b < c are Poulet numbers with b/a = c/b = u/v in lowest terms. Then a = v^2 w, b = uvw, c = u^2 w.
Any prime p dividing u divides c twice, so p is a Wieferich prime; the same for v. Then p^2 is at most c, so
below 4.4 x 10^31 (just under (6.7 x 10^15)^2) only 1093 and 3511 are possible. Neither can divide a Poulet
number three times, which rules out ratios like 1093^2 and rows of four. The ratios 3511/1093 and 1093 x 3511 fail
because 3511 is not 1 more than a multiple of 364 (the order of 2 mod 1093).

For ratio 1093, write ord_q(2) for the smallest k with q | 2^k - 1. Every prime q of w has ord_q(2) dividing both
w - 1 and 1093w - 1, hence 1092w, hence 1092 (it shares no factor with w). So q divides **2^1092 - 1**. Exactly:
w, 1093w, 1093^2 w are all Poulet numbers **if and only if** w is a product of at least two different primes of
2^1092 - 1 (other than 1093, 7, 13) with w = 1 (mod 364) and w = 1 (mod ord_q(2)) for every prime q of w.
2^1092 - 1 has 45 different prime factors, so there are only 2^42 candidate products; a short count gives 7,834,968,050.

## How it was found and checked
- The factorisation of 2^1092 - 1 comes from factordb.com. I checked that the product is exactly 2^1092 - 1 and
  proved every factor prime (deterministic Miller-Rabin below 3.3 x 10^24, Pocklington certificates for the 3 largest).
- The count was done two different ways (a running tally over residues mod 1092, and a meet-in-the-middle count
  of two halves combined by modular inverses). Both give 7,834,968,050.
- The rule was tested against real Fermat tests on all 16,369 products of two or more of the 14 smallest allowed primes.
- Independently, I scanned the published list of Poulet numbers below 10^12 for w with 1093w and 1093^2 w also
  Poulet: 142 hits, exactly the 142 values the rule predicts. Same for ratio 3511 (38 hits).
- To trust that list, I wrote my own generator (`src/pspgen.cpp`: a depth-first search over largest prime factors,
  plus a sieve for primes of small order). It reproduces the list exactly up to 10^11 (all 38,975 numbers) and
  the A055550 counts at 10^5, ..., 10^11.
- Smallest arithmetic rows: `src/apmin.cpp` and `src/ap8.cpp` (hash-based second program: same 6 and 7, no 8); geometric
  rows: `src/geo.cpp`; trio counts: `src/gp_dp.py`, `src/gp_count.py`; consecutive gaps: `src/closest_calls.py`.

## Reproduce
- `python3 verify.py` (standard library, 15-30 s): 31 checks, one PASS/FAIL line each.
- `g++ -O3 -march=native src/pspgen.cpp -o pspgen; ./pspgen 100000000000` lists all Poulet numbers below 10^11.
- `data.json` cannot be rebuilt from this folder alone. `src/make_data.py` needs the package sympy, the factors of 2^1092 - 1 and 2^3510 - 1 from
  [factordb.com](http://factordb.com), the certificates that `src/pocklington.py` makes, and Pinch's list of Poulet numbers (`b001567.txt` in the OEIS).
  `src/extras.py` also needs the sieve files named in its first lines.

## Honest caveats
- The 7,834,968,050 count is a theorem plus a computation; verify.py checks every fact the short proof above uses.
- "No evenly spaced consecutive triple", "tightest flock" and "no row of 8" (all below 10^12) rest on Pinch's list
  being complete. All 101,629 entries pass the Fermat test and are composite (I checked), the count matches A055550
  (whose table is credited to Feitsma and Galway's search to 2^64), and my own program reproduces the list exactly
  up to 10^11. verify.py itself re-derives Poulet numbers only below 3 x 10^6.
- "Ratio 1093 or 3511" holds because no other Wieferich prime is below 6.7 x 10^15 (PrimeGrid has since searched up to 2^64 without finding one). A bigger Wieferich prime,
  if one exists, could give trios above 4.4 x 10^31 with a new ratio. The 1093 count is not affected.
- The ratio-3511 total is conditional: 10 factors of 2^3510 - 1 (25 to 146 digits) are only probable primes.
  The "259 below 2^64" does not need them, only all prime factors of 2^3510 - 1 below 2.2 x 10^11. Two different
  searches (`pspgen.cpp`: primes with the right order of 2; `trialdiv.cpp`: trial division of the ten) found none
  missing. Each big search ran once; verify.py redoes them on smaller ranges (3 x 10^7 and 10^8).
- A rough model (not a proof, `src/heuristic.py`): shuffling the gaps locally predicts about 0.3 evenly spaced
  consecutive triples below 10^12 and roughly 0.1 more up to 2^64. Seeing none is no surprise; it may never happen.
