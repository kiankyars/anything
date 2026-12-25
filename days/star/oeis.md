# Draft for OEIS A200720 (NOT submitted)

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

This is only a draft. Nothing has been sent to the OEIS.

**DATA** (new terms at the end):

    0, 80, 72, 112, 3014, 10882, 53528, 396930, 2434692, 15278390, 120425006, 956536024, 7862579934

**COMMENTS** (new):

    a(n) is even for every n: replacing each number x by 2*n+1-x gives another magic star, and no magic star of type {n/2}
    is a rotation or reflection of the star obtained this way.
    Equivalently, a(n) counts, up to the 2*n rotations and reflections, the labelings of the edges of the circulant graph
    C_n(1,2) with the numbers 1..2*n, each used once, such that the sum of the labels is the same at every vertex.
    For n > 5 not divisible by 3, a(n) is also the number of normal magic stars of type {n/k} with k = floor((n+2)/3)
    (this follows from a pairing of star types noticed by J. Wharf, 2003, with a general rule by A. Howroyd, 2005, see links).

**LINKS** (new):

    Harvey Heinz, <a href="http://recmath.org/Magic%20Squares/howroyd.htm">Andrew Howroyd</a> (emails from 2005 on counting magic stars).
    Harvey Heinz, <a href="http://recmath.org/Magic%20Squares/wharf.htm">Jon Wharf</a> (emails from 2003 on counting magic stars).

**EXTENSIONS** (new):

    a(16)-a(17) from _Your Name_, Dec 25 2026

**KEYWORD**: nonn,more (unchanged)

How the terms were computed and checked: see README.md in this folder.
a(16): three separately written programs agree. a(17): two separately written programs agree; one of them ran twice, in two different
orders, the other cuts the star at a different tip.
