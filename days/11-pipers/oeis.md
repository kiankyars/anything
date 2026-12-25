# Draft for the OEIS. NOT submitted.

Nothing here has been sent to anyone. A person who has read README.md and run verify.py may submit it under their own name
(replace `_Your Name_`). The live entries were read on 25 December 2026: A357359 ended at a(9), A357358 at a(14) with a(11) = 73.

**Give credit where it is due.** Many of these terms were published earlier in December 2026 by others (see README.md). Before sending
anything, read the entries again: the authors below may already have submitted their results. Keep the LINKS lines and the credits.

## 1. A357358 (longest ring): a correction, then more terms

Reason to give the editors: a(11) is 77, not 73 (first published by VerifyHash, 15 December 2026, see LINKS).
This is an induced cycle with 77 nodes in the 11 X 11 torus grid graph:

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

    6, 8, 15, 20, 28, 40, 48, 58, 77, 88, 104, 126, 140, 156, 187, 204

FORMULA

    a(n) = n*(2*n-1)/3 for n == 2 (mod 3), n >= 5. (VerifyHash)
    a(n) >= 2*n*(n-1)/3 for n == 0 (mod 3), n >= 6, and for n == 1 (mod 6), n >= 7, with equality for n = 6, 7, 9, 12, 13, 15, 18, 19. (VerifyHash, except n = 6, 9 and equality for n = 18)

COMMENTS

    For n == 2 (mod 3), n >= 5, the longest induced cycle is unique up to the symmetries of the torus; there are 4*n of them.
    One of them consists of all nodes (i,j) for which (j-2*i) mod n is not divisible by 3. - _Your Name_, Dec 25 2026

LINKS

    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25235509">Longest induced cycles in the n X n torus grid: exact values for all n = 2 mod 3 and n = 15</a>, Zenodo, Dec 15 2026.
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25235681">Longest induced cycles in the n X n torus grid: constructions for all n = 0, 1 mod 3, and a(19) = 228</a>, Zenodo, Dec 15 2026.

CROSSREFS

    Cf. A033568 (a(3*m-1) = A033568(m) for m >= 2).

EXTENSIONS

    a(11) corrected (found first by VerifyHash) and a(15)-a(18) from _Your Name_, Dec 25 2026; a(15) and a(17) are also in the first VerifyHash link

## 2. A357359 (longest open snake): more terms

DATA (offset 3)

    5, 8, 14, 21, 28, 39, 50, 59, 76, 91, 103, 125, 144, 159, 186, 209

FORMULA

    a(n) = (2*n^2-n-3)/3 = A357358(n) - 1 for n == 2 (mod 3), n >= 5. (VerifyHash)
    a(n) >= (2*n^2-n-3)/3 for n == 0 (mod 3), n >= 6. (VerifyHash, for n >= 12)
    a(n) >= (2*n^2-2*n-3)/3 for n == 1 (mod 3), n >= 7. (VerifyHash)

COMMENTS

    The lower bounds in the formula section are attained for 8 <= n <= 18. Are they attained for all n >= 8? - _Your Name_, Dec 25 2026

LINKS

    Samuel Kroger and Hamidreza Validi, <a href="https://arxiv.org/abs/2612.04002">The Longest Induced Path Problem: Approximation Hardness, Primal Heuristics, and MIP Formulations</a>, arXiv:2612.04002, 2026. (a(10), a(20), a(23))
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25229279">Longest induced paths in the n X n torus grid: exact values for n = 2 mod 3</a>, Zenodo, Dec 15 2026.
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25234907">Long induced paths in the n X n torus grid for every multiple of 3</a>, Zenodo, Dec 15 2026.
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25235077">An upper bound for induced paths in the n X n torus grid, n = 1 mod 3</a>, Zenodo, Dec 15 2026.

CROSSREFS

    Cf. A051866 (a(3*m-1) = A051866(m) for m >= 2).

EXTENSIONS

    a(10)-a(18) from _Your Name_, Dec 25 2026; a(10) also from Kroger and Validi; all except a(16) are also quoted in the VerifyHash links

## 3. Two possible new entries (a search on 25 December 2026 did not find them)

    Number of longest induced paths in the n X n torus grid graph, n >= 3 (each path counted once, not once per direction):
    36, 192, 600, 288, 196, 2816, 1296, 76800, 7744, 4608, 35828, 16464, 14400, 4096, 30056, 41472

    For n = 5, 8, 11, 14, 17, 20 this is 4*n^2*(5*n-7)/3 (n = 20: 49600). For n = 6, 9, 12, 15, 18 it is 2^(n/3+1)*n^2. Both are observed, not proved.

    Number of longest induced cycles in the n X n torus grid graph, n >= 3 (4*n for all n == 2 (mod 3), n >= 5, proved):
    6, 168, 20, 468, 28, 32, 1728, 10000, 44, 9432, 104, 56, 64260

    Cf. A360916 and A360914 (the same counts for the ordinary grid, without glued edges).

## How sure is each number?

* n == 2 (mod 3): proved by hand for every size (README.md, src/proofs.txt), and confirmed by complete searches up to n = 17 and for n = 20.
* All inequalities "a(n) >= ..." are proved by explicit constructions (src/proofs.txt).
* The other terms come from complete searches by four separately written programs (src/snake_dp.cpp, search2.cpp, check_rows.cpp,
  check_diagonals.cpp). At least three of them agree on every term, except the open snake for n = 16 (159), which only one has
  finished.
