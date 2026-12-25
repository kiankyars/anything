# How many evenly spaced consecutive triples should we expect?  A rough model, not a proof:
# shuffle the gaps between consecutive Poulet numbers inside windows of W gaps, and count how often two
# neighbouring gaps would then be equal.        usage: python3 heuristic.py b001567.txt
import sys, math
from collections import Counter, defaultdict
a = [int(x.split()[-1]) for x in open(sys.argv[1]) if x.strip() and not x.startswith("#")]
g = [a[i + 1] - a[i] for i in range(len(a) - 1)]
print("observed evenly spaced consecutive triples:", sum(1 for i in range(len(g) - 1) if g[i] == g[i + 1]))
for W in (200, 1000, 5000):
    E, per = 0.0, defaultdict(float)
    for s in range(0, len(g), W):
        w = g[s:s + W]; n = len(w)
        if n < 3: continue
        same = sum(v * (v - 1) for v in Counter(w).values())     # ordered pairs of equal gaps in the window
        e = (n - 1) * same / (n * (n - 1)); E += e; per[int(math.log10(a[s]))] += e
    print(f"window {W}: expected {E:.2f}; by decade of the window start", {k: round(v, 3) for k, v in sorted(per.items())})
