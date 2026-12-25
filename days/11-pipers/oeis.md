# Draft for the OEIS. NOT submitted.

Nothing here has been sent to anyone. A person who has read README.md and run verify.py may submit it under their own name
(replace `_Your Name_`). The live entries were read on 25 December 2026: A357359 ended at a(9), A357358 at a(14) with a(11) = 73.

## 1. A357358 (longest ring): correction first

Reason to give the editors: a(11) is 77, not 73. This is an induced cycle with 77 nodes in the 11 X 11 torus grid graph:

    . X X . X X . X X . X
    . X . X X . X X . X X
    X X . X . X X . X X .
    X . X X . X . X X . X
    . X X . X X . X . X X
    X X . X X . X X . X .
    X . X X . X X . X X .
    X . X . X X . X X . X
    . X X . X . X X . X X
    X X . X X . X . X X .
    X . X X . X X . X . X

DATA (offset 3)

    6, 8, 15, 20, 28, 40, 48, 58, 77, 88, 104, 126, 140

FORMULA

    a(n) = n*(2*n-1)/3 for n == 2 (mod 3), n >= 5. - _Your Name_, Dec 25 2026

COMMENTS

    For n == 2 (mod 3), n >= 5, the longest induced cycle is unique up to the symmetries of the torus; there are 4*n of them.
    One of them consists of all nodes (i,j) for which (j-2*i) mod n is not divisible by 3. - _Your Name_, Dec 25 2026
    a(n) = 2*n*(n-1)/3 for n = 6, 9, 12, 15. Is this true for all n == 0 (mod 3), n >= 6? - _Your Name_, Dec 25 2026

CROSSREFS

    Cf. A033568 (a(3*m-1) = A033568(m) for m >= 2).

EXTENSIONS

    a(11) corrected and a(15) from _Your Name_, Dec 25 2026

## 2. A357359 (longest open snake): more terms

DATA (offset 3)

    5, 8, 14, 21, 28, 39, 50, 59, 76, 91, 103, 125, 144

FORMULA

    a(n) = (2*n^2-n-3)/3 = A357358(n) - 1 for n == 2 (mod 3), n >= 5. - _Your Name_, Dec 25 2026
    a(n) >= (2*n^2-n-3)/3 for n == 0 (mod 3), n >= 6, with equality for n = 6, 9, 12, 15, 18. - _Your Name_, Dec 25 2026

COMMENTS

    a(17) = 186, a(18) = 209, a(20) = 259, a(23) = 344. - _Your Name_, Dec 25 2026

CROSSREFS

    Cf. A051866 (a(3*m-1) = A051866(m) for m >= 2).

EXTENSIONS

    a(10)-a(15) from _Your Name_, Dec 25 2026

## 3. Two possible new entries (a search on 25 December 2026 did not find them)

    Number of longest induced paths in the n X n torus grid graph, n >= 3 (each path counted once, not once per direction):
    36, 192, 600, 288, 196, 2816, 1296, 76800, 7744, 4608, 35828, 16464, 14400

    Number of longest induced cycles in the n X n torus grid graph, n >= 3:
    6, 168, 20, 468, 28, 32, 1728, 10000, 44, 9432, 104, 56, 64260

## How sure is each number?

* n == 2 (mod 3): proved by hand for every size (README.md, src/uniqueness.txt), and confirmed by complete searches up to n = 17.
* Open n = 10, 12, 15 and rings n = 10, 12, 13: two separately written programs. Open n = 12 also by a SAT solver.
* Open n = 13 and 18, ring n = 15: one program so far (it reproduces every older term except the 73).
