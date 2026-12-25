# DRAFT for OEIS A353071 -- NOT submitted

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Status: a draft only. Nothing below has been sent to the OEIS. _Your Name_ stands for the contributor.

## Proposed change to the data

a(19) = 197 is impossible (see the first comment), and a(19) is not yet known exactly, so the
data would stop at a(18). The known later values move into comments. The values a(9) = 37 and
a(16) = 124 are kept as they are, but note that the work here only proves 37 <= a(9) <= 38 and
124 <= a(16) <= 125; they were not independently re-derived.

    %S A353071 1,4,9,7,15,36,49,64,37,100,65,144,169,123,225,124,199,324

## Proposed comments (replacing "239 <= a(23) <= 305.")

    %C A353071 a(19) is not 197: 164 <= a(19) <= 174. The 19 X 19 grid has nullity A159257(19) = 16, and only the central cell is outside every even parity cover, so averaging over the 2^16 solutions of a solvable configuration shows that some solution has at most 360/2 + 1 = 181 clicks. Splitting the grid along a flag of subspaces of the column space of the kernel gives a(19) <= 174, and there is an explicit configuration that needs 164 clicks. - _Your Name_, Dec 25 2026
    %C A353071 a(20) = 400, a(21) = 441, a(22) = 484 (nullity 0), 261 <= a(23) <= 265, a(24) = 375, a(n) = n^2 for n = 25..28, a(29) = 443, a(30) <= 441, a(31) = 961, a(32) <= 503, 521 <= a(33) <= 538, a(34) = 763, a(35) = 721, a(n) = n^2 for n = 36..38, a(39) <= 746, a(40) = 1600, a(41) = 1191 (Boyles). The values for 24, 29, 34 and 35 follow from the formal proof below. - _Your Name_, Dec 25 2026
    %C A353071 The formulas conjectured here for nullity 4, 6, 8 and 10 are proved (csjune, Dec 2026, formal proof in Lean, see Links). They cover a(24), a(29), a(34), a(35), a(44), a(49) and a(50), but not a(19) and a(23): these are the first two boards that follow none of the formulas (nullity 16 and 14). - _Your Name_, Dec 25 2026
    %H A353071 csjune, <a href="https://github.com/lefttosolve2/open-math-agents/pull/202610">Formal proof of the formulas for nullity 2, 4, 6, 8 and 10</a>, Left to Solve / Open Math Agents, Dec 2026.

The author of that proof may want to add this comment and link in person. Please leave it to them if they are already at it.

## Supporting material
Certificates and a checker: `days/lights/data.json` and `days/lights/verify.py`.
A formal proof of 164 <= a(19) <= 174 in Lean 4 (core only): `days/lights/lean/Lights19.lean`.
