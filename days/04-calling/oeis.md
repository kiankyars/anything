# DRAFT for OEIS A317185 - NOT submitted

A317185: Number of edges in a minimum gossip graph on n nodes.
Current data (12 terms): 0, 1, 2, 4, 5, 6, 7, 12, 9, 13, 11, 18

Proposed extension:

    %S A317185 0,1,2,4,5,6,7,12,9,13,11,18,17,21,19,32
    %C A317185 a(n) is the least number of edges of a graph on n nodes in which gossiping (every node starts with one item, a call between two adjacent nodes shares all items both know, calls of the same round are disjoint) can be completed in the minimum possible number of rounds, which is ceil(log_2(n)) for even n and ceil(log_2(n))+1 for odd n > 1 (Knoedel).
    %C A317185 Fertin and Labahn (1999 preprint) state that the values for n <= 16 were known except for n = 13. - _Your Name_, Dec 25 2026
    %C A317185 For k >= 2, a(2^k) = k*2^(k-1) (attained by the hypercube) and a(2^k-2) = (k-1)*(2^(k-1)-1) (see Labahn). - _Your Name_, Dec 25 2026
    %C A317185 The numbers of nonisomorphic minimum gossip graphs are 2, 1, 1, 2, 6, 4, 1, 12, 294, 1 (n = 5..14). - _Your Name_, Dec 25 2026
    %H A317185 Guillaume Fertin and Roger Labahn, <a href="https://www.math.uni-rostock.de/math/pub/preprints/preprint/1999/pre99_02.html">Compounding of Gossip Graphs</a>, Preprint, Universität Rostock, 1999.
    %H A317185 Roger Labahn, <a href="https://doi.org/10.1002/net.3230230416">Some minimum gossip graphs</a>, Networks 23 (1993), 333-341.
    %e A317185 For n = 13 take a cube (8 nodes, 12 edges) and hang one pendant node on 5 of its corners (5 edges). The pendant nodes call in rounds 1 and 5, the cube gossips along its three directions in rounds 2, 3, 4. So a(13) <= 17, and an exhaustive search shows that 16 edges are not enough.
    %E A317185 a(13)-a(16) from _Your Name_, Dec 25 2026

Notes for the submitter
- a(14) and a(16) are cases of the known formulas for 2^k-2 and 2^k; a(15) was determined by Fertin (2000). They were recomputed here.
- Please check the attribution of the two formulas in the original papers before submitting.
- a(13) was found by exhaustive computer search with two different programs, which also list the same 294 networks; see README.md.
- The network counts for n = 5..11, 13 and 14 were also found by both programs; the count for n = 12 by one program only.
- a(17) <= 20 is certain, and one program says a(17) = 20. Do not submit a(17) before a second, independent check is finished.
