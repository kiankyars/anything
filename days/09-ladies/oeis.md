# DRAFT for the OEIS - NOT submitted

Prepared on 25 Dec 2026 from the entries A051568 (offset 3) and A051758 (offset 2, the same numbers with an extra first term), both read that day
(17 and 15 terms, ending ...,177,17,367, keyword "more", no formula). A human contributor should re-check everything and put in their own name.

## A051568 (offset 3)
```
%S A051568 4,2,1,1,5,2,15,3,37,5,83,9,177,17,367,33,749,65,1515,129,3049,257,6119
%C A051568 Checked by exhaustive search for n <= 25: a(n) = 3*2^((n-3)/2) - n for odd n >= 5 and a(n) = 2^((n-8)/2) + 1 for even n >= 8. For every such n there is an explicit family of that many pairwise inequivalent solutions, so these values are lower bounds for all n >= 7 (and for n = 5); that there are no other solutions for n > 25 is conjectured, not proved. - _Your Name_, Dec 25 2026
%C A051568 For 5 <= n <= 25 no solution is symmetric, so the number of placements without identifying symmetric copies is 8*a(n); and all 2*n-2 queens always form one single closed ring under mutual attack. - _Your Name_, Dec 25 2026
%C A051568 N queens that attack exactly two others each occupy exactly 3*N of the 6*n-2 lines (rows, columns, diagonals); hence N <= 2*n-2 for n >= 3, with exactly four empty lines when N = 2*n-2. - _Your Name_, Dec 25 2026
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
%E A051568 a(18)-a(25) from _Your Name_, Dec 25 2026
```

## A051758 (offset 2)
```
%S A051758 1,4,2,1,1,5,2,15,3,37,5,83,9,177,17,367,33,749,65,1515,129,3049,257,6119
%E A051758 a(18)-a(25) from _Your Name_, Dec 25 2026
```

## Notes for the contributor
- Conjectured continuation (not for the data section): a(26) = 513, a(27) = 12261, a(28) = 1025.
- The programs are in `src/` (complete search `rings.cpp`; two independent checks `corners.cpp`, n <= 15, and `cpsat.py`, n = 5..18), the recipe and the hand proofs in `proof.md`.
