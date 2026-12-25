# Draft for the OEIS. NOT submitted.

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Nothing here has been sent to anyone. `_Your Name_` stands for the contributor. The entries, their drafts and the list of open proposals were read on 25 December 2026.

## 1. A357358 and A357359: somebody was faster

The published tables end at a(14), with a(11) = 73, and at a(9). But Kristof Szabo proposed longer ones on 22 December 2026, and they are
waiting for the editors: [rings](https://oeis.org/draft/A357358), a(11) = 77 and a(15) to a(20), and
[open snakes](https://oeis.org/draft/A357359), a(10) to a(18), both with the formula for n == 2 (mod 3). **So do not send these terms
again.** The complete searches of this project give the same values for every n up to 18, which may be worth a word to the editors:

    rings, n = 3 to 18:        6, 8, 15, 20, 28, 40, 48, 58, 77, 88, 104, 126, 140, 156, 187, 204
    open snakes, n = 3 to 18:  5, 8, 14, 21, 28, 39, 50, 59, 76, 91, 103, 125, 144, 159, 186, 209

Only this comment for A357358 is not in the draft:

COMMENTS

    For n == 2 (mod 3), n >= 5, the longest induced cycle is unique up to the symmetries of the torus; there are 4*n of them.
    One of them consists of all nodes (i,j) for which (j-2*i) mod n is not divisible by 3. - _Your Name_, Dec 25 2026

Sources that the drafts may want to name (the first to publish a(11) = 77 and the formulas was VerifyHash):

LINKS

    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25235509">Longest induced cycles in the n X n torus grid: exact values for all n = 2 mod 3 and n = 15</a>, Zenodo, Dec 15 2026.
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25235681">Longest induced cycles in the n X n torus grid: constructions for all n = 0, 1 mod 3, and a(19) = 228</a>, Zenodo, Dec 15 2026.
    VerifyHash, <a href="https://doi.org/10.5281/zenodo.25229279">Longest induced paths in the n X n torus grid: exact values for n = 2 mod 3</a>, Zenodo, Dec 15 2026.
    Samuel Kroger and Hamidreza Validi, <a href="https://arxiv.org/abs/2612.04002">The Longest Induced Path Problem: Approximation Hardness, Primal Heuristics, and MIP Formulations</a>, arXiv:2612.04002, 2026.

## 2. Two possible new entries (a search on 25 December 2026 did not find them)

    Number of longest induced paths in the n X n torus grid graph, n >= 3 (each path counted once, not once per direction):
    36, 192, 600, 288, 196, 2816, 1296, 76800, 7744, 4608, 35828, 16464, 14400, 4096, 30056, 41472

    For n = 5, 8, 11, 14, 17, 20 this is 4*n^2*(5*n-7)/3 (n = 20: 49600). For n = 6, 9, 12, 15, 18 it is 2^(n/3+1)*n^2. Both are observed, not proved.

    Number of longest induced cycles in the n X n torus grid graph, n >= 3 (4*n for all n == 2 (mod 3), n >= 5, proved):
    6, 168, 20, 468, 28, 32, 1728, 10000, 44, 9432, 104, 56, 64260

    Cf. A360916 and A360914 (the same counts for the ordinary grid, without glued edges).

## How sure is each number?

* n == 2 (mod 3): proved by hand for every size (README.md, src/proofs.txt), and confirmed by complete searches up to n = 17 and for n = 20.
* The other terms come from complete searches by four separately written programs (src/snake_dp.cpp, search2.cpp, check_rows.cpp,
  check_diagonals.cpp). At least three of them agree on every term, except the open snake for n = 16 (159), which only one has
  finished.
