# Proofs behind the models that are not a plain row-by-row automaton (slice min_max_images)

General. Every sequence here counts the distinct images y = F(x) of a local map. A nondeterministic automaton reads x and writes y.
The automaton used for the count has as states the SETS of its states compatible with the part of y written so far. Two different y
follow different paths, and a y is an image iff its path ends in a set with an accepting element, so the number of paths is exactly
the number of images.

## Fixed length L, alphabet 0..n: medians of three adjacent elements (A228744, A229013-A229017)

x in {0..n}^L, y_i = median(x_i, x_(i+1), x_(i+2)), i = 1..L-2. Let v_1 < ... < v_m be the different values of y (m <= L-2), and let
the gaps be g_0 = v_1, g_i = v_(i+1) - v_i - 1, g_m = n - v_m (numbers of values of 0..n that y does not use).

(a) No condition on x. Let f be the monotone map 0..n -> {v_1..v_m} that fixes every v_i and sends a value in a gap to the next larger
v_i (to v_m above v_m). The median commutes with monotone maps, so f(x) has the medians f(y) = y. Hence y is an image iff it is one
with x using only the values of y: this depends only on the order type of y. The number of y with m values and a given order type is
C(n+1, m). So a(n) = sum_m f_m C(n+1, m) for all n >= 0, f_m = number of words of length L-2 that use exactly the letters 1..m and are
medians of a word over 1..m. This is a polynomial in n of degree <= L-2 for all n >= 0.

(b) No adjacent equal elements in x. y_i is one of the v's, so the condition median(..) = y_i only compares the x's with the v's. An
x_j that lies in a gap can be moved inside its gap without changing any median. Two adjacent x's are different if they lie in different
gaps, or one is a v and the other is not. If a gap has at least two values, give the x's in this gap alternately the two smallest
values of the gap along each run of consecutive positions in the gap: the result has no adjacent equal elements. So whether y is an
image depends only on the order type and on min(g_i, 2).

Automaton: read the values 0, 1, ..., n; each is "used by y" or "in a gap". State = (min(g_0,T), ..., min(g_j,T)) with T = 0 in (a) and
T = 2 in (b); weight at the end = number of words of length L-2 with exactly m = j letters that are images for these gaps (found by
running through all words with the set of possible last two elements of x). a(n) = paths of length n+1 = start M^(n+1) fin, so n0 = -1,
and the general exact test of tm.hpp applies.

## Hilltop maps

y(c) = 1 iff x(c) is not exceeded by any neighbour. y is a hilltop map of some x with values 0..q iff every cell has distance <= q in the
neighbour graph to a cell with y = 1. (=>) from a cell with y = 0 step to a larger neighbour; the value rises by at least 1 each time, so
after at most q steps a cell with y = 1 is reached. (<=) x(c) = q - dist(c, {y=1}).
Distance functions l of nonempty zero sets (in each component) with l <= q are exactly the arrays 0..q with: l(c) > 0 implies
min over the neighbours of c = l(c) - 1. (Such an l has a descending path of length l(c) to a zero, so dist <= l(c); and l(c) <= l(c')+1 for
all neighbours c', so l(c) <= dist.) The automaton counts these l, one for each y.

## Square root (A221313)

With horizontal and vertical moves every element moves to a cell of the other colour of the chessboard. The occupancy on the odd cells
depends only on the moves of the elements in even cells and vice versa, so the number of occupancy arrays is a product of two numbers.
The width 4 is even, so the reflection of the rows exchanges the colours, and the two numbers are equal. The square root is the number
of occupancy patterns made by the elements in the even cells.

## Colour symmetry

For the maps that only ask whether values are equal (unmatched, unchanging, equals one, equals two, majority) every reachable set of
states is invariant under permutations of the values 0..q (the start set is, and reading a value commutes with a permutation of all values
in the state), so one representative of each orbit is kept.
