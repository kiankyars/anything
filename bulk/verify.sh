#!/bin/bash
# Re-proves the formulas of one counting family from scratch and has a sample re-proved by a second program.
#   bulk/verify.sh avoid_hv_1 [seconds per sequence, default 60] [parallel jobs, default 2] [size of the sample, default 12]
# Needs g++ 13 or newer and python3. The program reads the names and claims in bulk/claims/, builds one automaton per
# sequence, compares it with every published term and checks each formula exactly for all n (see tm.hpp).
set -e
cd "$(dirname "$0")"; f=$1; lim=${2:-60}; jobs=${3:-2}; k=${4:-12}
[ -f "families/$f.cpp" ] || { echo "families:"; ls families/*.cpp | sed 's#families/##; s#\.cpp##' | tr '\n' ' '; echo; exit 2; }
c=$f; [ -f "claims/$c.txt" ] || c=${f}_1                       # equal_neighbours is split into _1 and _2
modes=-; case $f in n_by_n_alphabet) modes="A B";; nondecreasing_1) modes="unimodal cells misc modcells stepcells other";; esac   # two programs hold several models
w=$(mktemp -d); trap 'rm -rf "$w"' EXIT; mkdir "$w/aut"
g++ -O2 -std=c++20 -o "$w/prog" "families/$f.cpp" 2> "$w/err" || { cat "$w/err"; exit 1; }
for m in $modes; do [ "$m" = - ] && m=; "$w/prog" $m "claims/$c.txt" "claims/$c.names" "$w/out.jsonl" "$lim" "$jobs" >> "$w/log" 2>&1 || true; done
python3 - "$w/out.jsonl" "results/$c.jsonl" "$k" "$w/ids" <<'PY'
import json,random,sys
def proved(p):
    s=set()
    for l in open(p,encoding='utf-8'):
        d=json.loads(l)
        if d.get('status')=='PROVED': s.add(d['id'])
    return s
new,old=proved(sys.argv[1]),proved(sys.argv[2]); miss=sorted(old-new)
print(f'proved again: {len(new&old)} of {len(old)} recorded; not reproduced in this run (time limit?): {len(miss)} {miss[:8]}; proved now but not recorded: {len(new-old)}')
random.seed(1); open(sys.argv[4],'w').write(' '.join(random.sample(sorted(new),min(int(sys.argv[3]),len(new)))))
PY
for m in $modes; do [ "$m" = - ] && m=; TM_DUMP="$w/aut" "$w/prog" $m "claims/$c.txt" "claims/$c.names" "$w/out2.jsonl" "$lim" "$jobs" $(cat "$w/ids") > /dev/null 2>&1 || true; done
python3 -I recheck.py "claims/$c.txt" "$w/aut" | tail -1      # plain integer arithmetic, shares no code with tm.hpp
