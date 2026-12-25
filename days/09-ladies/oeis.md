# DRAFT for the OEIS - NOT submitted

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Prepared on 25 Dec 2026 from the entries A051568 (offset 3) and A051758 (offset 2, the same numbers with an extra first term), both read that day
(15 and 16 terms, ending ...,177,17,367, keyword "more", no formula). A human contributor should re-check everything and put in their own name.

## A051568 (offset 3)
```
%S A051568 4,2,1,1,5,2,15,3,37,5,83,9,177,17,367,33,749,65,1515,129,3049,257,6119,513,12261,1025,24547,2049,49121,4097,98271,8193,196573,16385,393179,32769,786393,65537,1572823,131073,3145685,262145,6291411,524289,12582865,1048577,25165775,2097153
%C A051568 a(n) = 3*2^((n-3)/2) - n for odd n >= 5 and a(n) = 2^((n-8)/2) + 1 for even n >= 8 were conjectured in the Zenodo data set of Oct 12 2026 (see Links) from the terms up to n = 14. Now checked by exhaustive search for n <= 50. For every such n there is an explicit family of that many pairwise inequivalent solutions, so these values are lower bounds for all n >= 7 (and for n = 5). A computer-assisted proof that there are no other solutions for any n is in complete.md; no mathematician has read it yet. - _Your Name_, Dec 25 2026
%C A051568 For 5 <= n <= 50 no solution is symmetric, so the number of placements without identifying symmetric copies is 8*a(n); and all 2*n-2 queens always form one single closed ring under mutual attack. (For n > 50 this rests on the same computer-assisted proof.) - _Your Name_, Dec 25 2026
%C A051568 N queens that attack exactly two others each occupy exactly 3*N of the 6*n-2 lines (rows, columns, diagonals); hence N <= 2*n-1. With N = 2*n-1 only one line would be empty, so three corners would be occupied, which leads to a contradiction. So N <= 2*n-2 for n >= 3, with exactly four empty lines when N = 2*n-2. - _Your Name_, Dec 25 2026
%e A051568 One of the a(9) = 15 solutions for n = 9 (a ring of 16 queens):
%e A051568   Q . . . . . . . .
%e A051568   . Q Q Q . . . . Q
%e A051568   . . . . . . . Q .
%e A051568   . . . . . . . Q .
%e A051568   . . . . . . . Q .
%e A051568   Q . . . . . . . .
%e A051568   Q . . . . . . . .
%e A051568   Q . . . . . . . .
%e A051568   Q . . . Q Q Q Q .
%H A051568 Zenodo data set, <a href="https://doi.org/10.5281/zenodo.23323364">Queens that attack exactly k others</a>, version 1.0.0, Oct 12 2026 (made by an AI model; contact: Sean McKay).
%Y A051568 Cf. A050488 (a(n) = A050488((n-3)/2) for odd n from 5 to 49), A000051 (a(n) = A000051((n-8)/2) for even n from 8 to 50).
%E A051568 a(18)-a(50) from _Your Name_, Dec 25 2026
```

## A051758 (offset 2)
```
%S A051758 1,4,2,1,1,5,2,15,3,37,5,83,9,177,17,367,33,749,65,1515,129,3049,257,6119,513,12261,1025,24547,2049,49121,4097,98271,8193,196573,16385,393179,32769,786393,65537,1572823,131073,3145685,262145,6291411,524289,12582865,1048577,25165775,2097153
%E A051758 a(18)-a(50) from _Your Name_, Dec 25 2026
```

## Notes for the contributor
- For n = 6 the value 1 is not covered by the even formula (it starts at n = 8); n = 3 and n = 4 are also exceptions.
- Values up to n = 25 were found by plain complete search (`src/rings.cpp`), with independent checks by `corners.cpp` (n <= 15) and `cpsat.py` (n = 5..18);
  n = 26 and 27 by `src/rings2.cpp`, all values up to n = 50 by `src/flips.cpp`, which uses the flip lemma of `proof.md`.
- All values n = 3..50 were counted again by `src/budget.cpp`, which shares no code with the others and does not use the flip lemma (n = 50 takes half a minute).
- The recipe and the hand proofs are in `proof.md`; the proof that nothing is missing for any n is in `complete.md`.
