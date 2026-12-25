# DRAFT for OEIS A317185 - NOT submitted

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

A317185: Number of edges in a minimum gossip graph on n nodes.
Current data (12 terms): 0, 1, 2, 4, 5, 6, 7, 12, 9, 13, 11, 18

Proposed extension:

    %S A317185 0,1,2,4,5,6,7,12,9,13,11,18,17,21,19,32
    %C A317185 a(n) is the least number of edges of a graph on n nodes in which gossiping (every node starts with one item, a call between two adjacent nodes shares all items both know, calls of the same round are disjoint) can be completed in the minimum possible number of rounds, which is ceil(log_2(n)) for even n and ceil(log_2(n))+1 for odd n > 1 (Knoedel).
    %C A317185 Fertin and Labahn (1999 preprint) state that the values for n <= 16 were known except for n = 13. They also quote a(n+k) <= a(n)+k for even n and odd k with 2^p-k < n <= 2^p (Fertin), so a(13) <= a(8)+5 = 17. - _Your Name_, Dec 25 2026
    %C A317185 For k >= 2, a(2^k) = k*2^(k-1) (attained by the hypercube) and a(2^k-2) = (k-1)*(2^(k-1)-1) (see Labahn). - _Your Name_, Dec 25 2026
    %C A317185 The numbers of nonisomorphic minimum gossip graphs are 2, 1, 1, 2, 6, 4, 1, 12, 294, 1 (n = 5..14). - _Your Name_, Dec 25 2026
    %H A317185 Guillaume Fertin and Roger Labahn, <a href="https://www.math.uni-rostock.de/math/pub/preprints/preprint/1999/pre99_02.html">Compounding of Gossip Graphs</a>, Preprint, Universitaet Rostock, 1999.
    %H A317185 Roger Labahn, <a href="https://doi.org/10.1002/net.3230230416">Some minimum gossip graphs</a>, Networks 23 (1993), 333-341.
    %e A317185 For n = 13 take a cube (8 nodes, 12 edges) and hang one pendant node on 5 of its corners (5 edges). The pendant nodes call in rounds 1 and 5, the cube gossips along its three directions in rounds 2, 3, 4. So a(13) <= 17, and an exhaustive search shows that 16 edges are not enough.
    %E A317185 a(13) from _Your Name_, Dec 25 2026; a(14)-a(16), known from Labahn (1993) and Fertin (2000), recomputed and added

Notes for the submitter
- a(14) and a(16) are cases of the known formulas for 2^k-2 and 2^k; the 1999 preprint lists a(15) as known and cites Fertin's study. They were recomputed here.
- Please check the attribution of the two formulas in the original papers before submitting.
- New is the lower bound a(13) >= 17 (16 edges are not enough) and the count 294. The upper bound a(13) <= 17 follows from Fertin's recipe.
- a(13) was found by exhaustive computer search with two different programs, and a referee's separate program agrees. All three list the same 294 networks; see README.md.
- The network counts for n = 5..14 were found by both programs. For n = 12 and 14 every node needs degree >= 3 (counting argument in verify.py), so only the 85 and 509 connected cubic graphs have to be tested.
- a(17) <= 20 is certain. Two complete searches found no graph with 19 edges. One takes the graphs from geng, the other builds them from 2-cores plus layers of pendant nodes. But both decide in the same way whether a graph works, and they are not in this folder. Do not submit a(17) before an independent check.
