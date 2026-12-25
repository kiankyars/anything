# Day 3 - Three French hens: Poulet numbers in a row

*Poulet* is French for chicken. Poulet numbers (after Paul Poulet, 1926) are the composite numbers n with
2^(n-1) = 1 (mod n): 341, 561, 645, 1105, ... They are the numbers that fool the simplest prime test.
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
- A. Rotkiewicz proved there are infinitely many arithmetic rows of three Poulet numbers. His 2000 survey
  (Acta Math. Inform. Univ. Ostraviensis 8) lists the smallest rows of 3, 4 and 5: 561, 2465, 4369 / 1729 ... 188461 /
  172081 ... 625921. His 1964 paper "Sur les progressions arithmétiques et géométriques formées de trois nombres
  pseudopremiers distincts" (Acta Arith. 10, 325-327) is about *geometric* rows too. I could not open it (bot check),
  so the first step of the argument below may well be his.
- Twin Poulet numbers: only 4369, 4371 below 2^64 (A001567).

## What is new
**Headline.** There are exactly **7,834,968,050** trios of Poulet numbers of the form w, 1093w, 1093^2 w.
Not infinitely many: exactly that many. The smallest is **3277, 3581761, 3914864773**; the largest has 321 digits.

Also new, each checked:
- Every geometric trio of Poulet numbers below 4.4 x 10^31 has ratio 1093 or 3511. Below 2^64 (the limit of the
  big Feitsma-Galway list) there are exactly **259** of them: 218 with ratio 1093 and 41 with ratio 3511.
  (Below 10^18: 158; below 10^19: 235.) The smallest with ratio 3511 is 76725091, 269381794501, 945799480493011.
- No four Poulet numbers below 3 x 10^47 form a geometric row (it would need p^3 dividing one of them).
- If ten large *probable* primes in 2^3510 - 1 are really prime, there are exactly 42,728,304,372,875,246 trios
  with ratio 3511. (Conditional; see caveats.)
- Three in a row: **no three consecutive Poulet numbers below 10^12 are evenly spaced.** The closest call is
  7808593, 7814401, 7820201, with gaps 5808 and 5800. The tightest flock of three: 665281, 665333, 665401.
- No arithmetic row of 8 Poulet numbers ends below 10^12 (asked on primepuzzles.net, Puzzle 170). The smallest rows
  of 6 and 7 (last terms 24908785921 and 526092444001) were posted there by A. Jameel in April 2026; I confirm them.

The trio counts and the "three in a row" result are not in the OEIS (searched 25 Dec 2026), and I found no earlier
publication of them.

## Why there are only finitely many (the idea)
Say a < b < c are Poulet numbers with b/a = c/b = u/v in lowest terms. Then a = v^2 w, b = uvw, c = u^2 w.
Any prime p dividing u divides c twice, so p is a Wieferich prime; the same for v. Then p^2 is at most c, so
below 4.4 x 10^31 (just under (6.7 x 10^15)^2) only 1093 and 3511 are possible. Neither can divide a Poulet
number three times, which rules out 1093^2 and longer rows. The ratios 3511/1093 and 1093 x 3511 fail
because 3511 is not 1 more than a multiple of 364 (the order of 2 mod 1093).

For ratio 1093, write ord_q(2) for the smallest k with q | 2^k - 1. Every prime q of w has ord_q(2) dividing
1093w - 1 - (w - 1) = 1092w, hence dividing 1092. So q divides **2^1092 - 1**, a fixed number. Exactly:
w, 1093w, 1093^2 w are all Poulet numbers **if and only if** w is a product of at least two different primes of
2^1092 - 1 (other than 1093, 7, 13) with w = 1 (mod 364) and w = 1 (mod ord_q(2)) for every prime q of w.
2^1092 - 1 has 45 prime factors, so there are only 2^42 candidate products; a short count gives 7,834,968,050.

## How it was found and checked
- The factorisation of 2^1092 - 1 comes from factordb.com. I checked that the product is exactly 2^1092 - 1 and
  proved every factor prime (deterministic Miller-Rabin below 3.3 x 10^24, Pocklington certificates for the 3 largest).
- The count was done two different ways (a running tally over residues mod 1092, and a meet-in-the-middle count
  of two halves combined by modular inverses). Both give 7,834,968,050.
- The rule was tested against real Fermat tests on all 16,369 products of the 14 smallest allowed primes.
- Independently, I scanned the published list of Poulet numbers below 10^12 for w with 1093w and 1093^2 w also
  Poulet: 142 hits, exactly the 142 values the rule predicts. Same for ratio 3511 (38 hits).
- To trust that list, I wrote my own generator (`src/pspgen.cpp`: a depth-first search over largest prime factors,
  plus a sieve for primes of small order). It reproduces the list exactly up to 10^11 (all 38,975 numbers) and
  the A055550 counts at 10^5, ..., 10^11.
- Smallest arithmetic rows: `src/apmin.cpp`, and `src/ap8.cpp` (hash-based, a second program: same 6 and 7, no 8);
  geometric rows: `src/geo.cpp` (found the first 5).
  The trio counts: `src/gp_dp.py` and `src/gp_count.py`; consecutive gaps: `src/closest_calls.py`.

## Reproduce
- `python3 verify.py` (standard library, about 15 s): 27 checks, one PASS/FAIL line each.
- `src/make_data.py`, then `src/extras.py`, rebuild `data.json`; `src/pocklington.py` makes the certificates;
  `g++ -O3 -march=native src/pspgen.cpp -o pspgen; ./pspgen 100000000000` lists all Poulet numbers below 10^11.

## Honest caveats
- The 7,834,968,050 count is a theorem plus a computation; both are checked above. The proof is the short one
  sketched here; verify.py checks every fact it uses.
- "No evenly spaced consecutive triple below 10^12", the ratio-3511 part of the 158 and 235 trios, and "no row of 8"
  rest on Pinch's list below 10^12 being complete. All 101,629 entries pass the Fermat test and are composite
  (I checked), the count matches A055550 (whose table is credited to Feitsma and Galway's search to 2^64), and my
  own program reproduces the list exactly up to 10^11. verify.py itself re-derives Poulet numbers only below 3 x 10^6.
- "Ratio 1093 or 3511" holds because no other Wieferich prime is below 6.7 x 10^15. A bigger Wieferich prime,
  if one exists, could give trios above 4.4 x 10^31 with a new ratio. The 1093 count is not affected.
- The ratio-3511 total is conditional: 10 factors of 2^3510 - 1 (25 to 146 digits) are only probable primes.
  The "259 below 2^64" does not need them: one exhaustive sieve run (pspgen.cpp) showed that no prime up to
  2.2 x 10^11 with their orders of 2 is missing from the factorisation. That run was done once; the 38 trios with
  w below 10^12 are confirmed twice (published list and factor rule), the last 3 rest on that single run.
- A rough model (not a proof, `src/heuristic.py`): shuffling the gaps locally predicts about 0.3 evenly spaced
  consecutive triples below 10^12 and roughly 0.1 more up to 2^64. Seeing none is no surprise; it may never happen.
