#!/usr/bin/env python3
"""Check every present: runs all days/*/verify.py (Python 3 standard library only) and prints one summary.

    python3 verify_all.py            everything, a few at a time
    python3 verify_all.py ladies     only the folders whose name contains "ladies"
"""
import concurrent.futures as cf, os, pathlib, subprocess, sys, time

ROOT = pathlib.Path(__file__).resolve().parent
want = sys.argv[1:]
jobs = [p for p in sorted((ROOT / 'days').glob('*/verify.py')) if not want or any(w in p.parent.name for w in want)]


def run(p):
    t = time.time()
    r = subprocess.run([sys.executable, str(p)], capture_output=True, text=True, cwd=p.parent)
    return p, r, time.time() - t


bad = 0
with cf.ThreadPoolExecutor(max(1, min(4, os.cpu_count() or 1))) as pool:
    for p, r, sec in pool.map(run, jobs):
        lines = r.stdout.splitlines()
        ok, no = sum(l.startswith('PASS') for l in lines), sum(l.startswith('FAIL') for l in lines)
        less = sum(l.startswith('(skipping') for l in lines)
        good = r.returncode == 0 and ok > 0 and no == 0
        bad += not good
        print(f"{'ok ' if good else 'BAD'}  {p.parent.name:<14} {ok:3d} checks passed, {no} failed, {sec:5.1f} s{f'   (slow machine: {less} long parts left out)' if less else ''}")
        if not good:
            print('\n'.join('       ' + l for l in (lines + r.stderr.splitlines())[-12:]))
print(f"\n{len(jobs) - bad} of {len(jobs)} presents check out." if jobs else 'nothing to check')
sys.exit(1 if bad or not jobs else 0)
