# DRAFT for the OEIS. This has NOT been submitted.

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

`_Your Name_` stands for the contributor. "Not in the OEIS" below means: not found on 25 Dec 2026.

## A253927: more terms

```
%S A253927 1,1,2,4,11,37,136,540,2229,9505,41407,183463,824098,3743656,17170048,79398662,369786467,1733035607,8167138147,38679071045,183994625711,878757390760,4212167332608,20256983299991,97713424437691,472646872709981,2292069927178465,11141499035406174
%C A253927 Such a polyhex consists of a central hexagon and n orbits of 6 hexagons, so it is determined by one 60-degree sector. Gluing the two edges of the sector together gives a cone; the polyhexes correspond to the sets of n cells of this cone that are connected together with the tip and have a connected complement.
%F A253927 a(n) = (F(n) + P(n))/2, where F(n) counts these polyhexes with mirror images regarded as different (1, 1, 2, 6, 19, 69, 264, 1067, 4438, 18975, ...) and P(n) counts those that have all 12 symmetries of the hexagon (1, 1, 2, 2, 3, 5, 8, 13, 20, 35, ...).
%H A253927 _Your Name_, <a href="/A253927/b253927.txt">Table of n, a(n) for n = 0..40</a>
%E A253927 a(10)-a(27) from _Your Name_, Dec 25 2026
```

The keyword "more" could then be dropped. Terms were computed by at least two different programs each.

b-file (n = 0..40):

```
0 1
1 1
2 2
3 4
4 11
5 37
6 136
7 540
8 2229
9 9505
10 41407
11 183463
12 824098
13 3743656
14 17170048
15 79398662
16 369786467
17 1733035607
18 8167138147
19 38679071045
20 183994625711
21 878757390760
22 4212167332608
23 20256983299991
24 97713424437691
25 472646872709981
26 2292069927178465
27 11141499035406174
28 54276198644852748
29 264946673283486838
30 1295778573140065071
31 6348517629170785624
32 31155460401652963717
33 153134111334446373699
34 753781086427823621890
35 3715499193845900344789
36 18338085249191975915339
37 90620134277152885091624
38 448333109525439035395787
39 2220526929750558359586361
40 11009462519090087731434260
```

## Possible new sequence 1 (not in the OEIS): the mirror-symmetric ones

```
%S A000000 1,1,2,2,3,5,8,13,20,35,60,104,183,328,591,1085,1997,3727,6978,13233,25123,48266,92762,180149,349950,685965,1344953,2658114,5253975,10459969,20823152,41727714,83601615,168515571,339570930,688114517,1393853982,2838222361,5776536052,11814578224,24150739899
%N A000000 Number of polyhexes (without holes) of size 6*n+1 that have the full symmetry (order 12) of the regular hexagon.
%C A000000 The polyhexes counted by A253927 that also have mirror symmetry.
%Y A000000 Cf. A018190, A253927.
%K A000000 nonn
%O A000000 0,3
%A A000000 _Your Name_, Dec 25 2026
```

Terms up to n = 54 were computed by two different programs. They are in `data.json` under `perfect`.

## Possible new sequence 2 (not in the OEIS): holes allowed

```
%S A000000 1,1,2,4,12,41,151,600,2488,10644,46557,207134,934295,4261925,19627266,91130194,426134301,2005106518,9486945314,45108068158,215427965032,1032959432144,4970922256892,24000689232608,116230949899812,564448516171368,2748128412103114,13411463009917461
%N A000000 Number of polyhexes, possibly with holes, of size 6*n+1 with 6-fold rotational symmetry.
%C A000000 Polyhexes that differ by a rotation or reflection are counted once.
%H A000000 John Mason, <a href="/A000228/a000228_2.pdf">Counting polyhexes of size 36</a> (terms for n = 0..5 are the sums of the columns R60 and ALL).
%Y A000000 Cf. A000228, A253927.
%K A000000 nonn
%O A000000 0,3
%A A000000 _Your Name_, Dec 25 2026
```
