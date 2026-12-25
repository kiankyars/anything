#!/usr/bin/env python3
"""Independent count of legal draws, with no formula and no inclusion-exclusion: only additions.

The households arrive one at a time.  When a household arrives, all arrows between it and the earlier ones are drawn,
so every rule can be checked on the spot.  All we remember about earlier households is which of their
"gives to ..." and "gets from ..." slots are still open.  (The function itself lives in ../verify.py.)

python3 insertion.py 1 11     compares couples-only counts with formula.py (11 couples: about 20 s; 15: about 15 min)
"""
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))


def load_insertion():
    """Take the function straight out of verify.py without running its checks."""
    text = open(os.path.join(HERE, "..", "verify.py")).read()
    start, end = text.index("def insertion("), text.index("# ---", text.index("def insertion("))
    space = {}
    exec("from collections import Counter, defaultdict\n" + text[start:end], space)
    return space["insertion"]


if __name__ == "__main__":
    from formula import table_three_rules, table_two_rules
    insertion = load_insertion()
    lo, hi = (int(x) for x in (sys.argv[1:3] if len(sys.argv) > 2 else (1, 9)))
    a, b = table_two_rules(hi), table_three_rules(hi)
    for n in range(lo, hi + 1):
        for mirror, want in ((False, a[n]), (True, b[n])):
            t = time.time()
            got = insertion(n, 0, mirror)
            print(n, "couples,", "rules i-iii:" if mirror else "rules i-ii: ", got,
                  "agrees" if got == want else "DISAGREES with %d" % want, "(%.1f s)" % (time.time() - t), flush=True)
