# DRAFT for OEIS A353071 -- NOT submitted

Status: a draft only. Nothing below has been sent to the OEIS. It is ready to paste if someone
decides to submit it (contributor shown as _Your Name_).

## Proposed change to the data

a(19) = 197 is impossible (see the first comment), and a(19) is not yet known exactly, so the
data would stop at a(18). The known later values move into comments. The values a(9) = 37 and
a(16) = 124 are kept as they are, but note that the work here only proves 37 <= a(9) <= 38 and
124 <= a(16) <= 125; they were not independently re-derived.

    %S A353071 1,4,9,7,15,36,49,64,37,100,65,144,169,123,225,124,199,324

## Proposed comments (replacing "239 <= a(23) <= 305.")

    %C A353071 a(19) is not 197: 164 <= a(19) <= 174. The 19 X 19 grid has nullity A159257(19) = 16, and only the central cell is outside every even parity cover, so averaging over the 2^16 solutions of a solvable configuration shows that some solution has at most 360/2 + 1 = 181 clicks. Splitting the grid along a flag of subspaces of the column space of the kernel gives a(19) <= 174, and there is an explicit configuration that needs 164 clicks. - _Your Name_, Dec 25 2026
    %C A353071 a(20) = 400, a(21) = 441, a(22) = 484 (nullity 0), 261 <= a(23) <= 265, a(24) = 375, a(n) = n^2 for n = 25..28, 443 <= a(29) <= 444, a(30) <= 441, a(31) = 961, a(32) <= 503, 521 <= a(33) <= 538, a(34) = 763, a(35) = 721, a(n) = n^2 for n = 36..38, a(39) <= 746, a(40) = 1600, a(41) = 1191 (Boyles). - _Your Name_, Dec 25 2026
    %C A353071 If n = 5k-1 and A159257(n) = 4, then a(n) = 17k^2 - 10k. If n = 12k-1 and A159257(n) = 6, then a(n) = 88k^2 - 24k + 1. In both cases the kernel consists of reflected copies of the kernel for k = 1 (Boyles, Theorem 3.1), so every column type of the kernel occurs k^2 times as often as for k = 1. For nullity 6 every column type then occurs an even number of times, and the averaging bound is attained. For nullity 4, k is odd (otherwise A159257(n) >= A159257(9) = 8 by Boyles, Theorem 3.1), the split bound along the flag that works for the 4 X 4 grid gives 17k^2 - 10k, and the optimal 4 X 4 configuration, transplanted, attains it. - _Your Name_, Dec 25 2026
    %C A353071 The same transplanting argument (k is odd here too, since otherwise A159257(n) >= A159257(19) = 16, A159257(33) = 16 or A159257(59) = 22) shows: if n = 10k-1 and A159257(n) = 8, then 60k^2 - 20k - 3 <= a(n) <= 60k^2 - 20k - 2; if n = 17k-1 and A159257(n) = 8, then 161k^2 - 34k - 3 <= a(n) <= 161k^2 - 34k - 2; if n = 30k-1 and A159257(n) = 10, then 506k^2 - 60k - 3 <= a(n) <= 506k^2 - 60k - 2. The lower bounds come from explicit 9 X 9, 16 X 16 and 29 X 29 configurations needing 37, 124 and 443 clicks. - _Your Name_, Dec 25 2026

## Supporting material
Certificates and a checker: `days/lights/data.json` and `days/lights/verify.py`.
