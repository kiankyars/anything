#!/usr/bin/env python3
"""Runs the engine on all short cuts and compares with every published term (open 3..18 rows, closed 2..18 rows).
usage: selftest.py ./engine        about 20 seconds of computing"""
import re, subprocess, sys
OPEN = [1, 7, 42, 234, 1264, 6776, 36094, 190560, 997774, 5199588, 27025854, 140092710, 723510594, 3720320512, 19044051770,
        97051434120, 492383872912, 2486705768206]                                                          # OEIS A324945
CLOSED = [1, 7, 18, 50, 120, 418, 2114, 10140, 41544, 164022, 730136, 3770982, 20541820, 110476618, 580834748, 3013771544,
          15539996378, 79715421726]                                                                        # OEIS A324944
def run(*a): return subprocess.run([sys.argv[1], *a], capture_output=True, text=True, check=True).stdout.splitlines()
def pairs(line): return [(int(a) + int(b), a + "+" + b, int(v)) for a, b, v in re.findall(r"(\d+)\+(\d+)=(\d+)", line)]
bad, good = [], set()
for lens in ("1,2,3", "3,4,5", "5,6,7", "7,8,9"):
    for n, cut, v in pairs([l for l in run("path", lens, "0", "63") if l.startswith("TOTAL")][0]):      # n changes = n+1 rows
        if n < 18: (good.add(("open", n + 1)) if v == OPEN[n] else bad.append(("open", n + 1, cut)))
    total = {}
    for l in run("loops", lens, "0", "44"):
        for n, cut, v in pairs(l): total[n, cut] = total.get((n, cut), 0) + int(l.split()[2]) * v
    for (n, cut), v in total.items(): (good.add(("closed", n)) if v == CLOSED[n - 1] else bad.append(("closed", n, cut)))
for kind in ("open", "closed"): print("PASS" if not bad else "FAIL", kind, sorted(n for k, n in good if k == kind))
sys.exit(bool(bad))
