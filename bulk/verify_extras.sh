#!/bin/bash
# Proves again the sequences that need more than the plain run of a counting program (verify.sh): other modes of the same program, or a helper script in families/helpers/.
# usage: bulk/verify_extras.sh [limit_seconds]        needs g++ 13, Python 3 and numpy; takes a few minutes
# The entries in families/helpers/entries are copies from the OEIS (CC BY-SA 4.0).
cd "$(dirname "$0")" || exit 1; B=$PWD; lim=${1:-60}; W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
mkdir -p "$W"/{tm/slices,tm/fam,out/mass,bin,p}; cp claims/* "$W/tm/slices/"; cp -r families/helpers/* "$W/tm/fam/"
grep -rl /workdir "$W/tm/fam" | xargs -r sed -i "s#/workdir#$W#g"; printf '#!/bin/bash\ncat "%s/families/helpers/entries/$1.txt"\n' "$B" > "$W/bin/oeis"; chmod +x "$W/bin/oeis"
ids() { python3 - "$1" "$2" <<'PY'
import json,sys                                        # recorded sequences of a family whose method or family name contains the given text
print(' '.join(sorted({d['id'] for d in map(json.loads,open(f'results/{sys.argv[1]}.jsonl')) if d.get('status')=='PROVED' and sys.argv[2] in str(d.get('method',''))+str(d.get('family',''))})))
PY
}
L="$W/tm/slices"; O="$W/out/mass"
for f in nondecreasing_2 sub22_rest_1 sub22_rest_2 sub22_sums rest_1 perm_moves links_tilings sub33_rest; do echo "g++ -O2 -w -std=c++20 -o $W/p/$f families/$f.cpp"; done | xargs -P 3 -I{} sh -c '{}'
g++ -O2 -w -std=c++20 -o "$W/tm/fam/nondecreasing_2/ehr" families/helpers/nondecreasing_2/ehr.cpp
{
  cat <<JOBS
cd $W/tm/fam/nondecreasing_1; python3 ehrhart.py write $(ids nondecreasing_1 'Ehrhart quasi-polynomial, see METHOD.md')
cd $W/tm/fam/nondecreasing_2; $W/p/nondecreasing_2 supp.txt $L/nondecreasing_2.names $O/nondecreasing_2.jsonl $lim 1 exact; $W/p/nondecreasing_2 $L/nondecreasing_2.txt $L/nondecreasing_2.names $O/nondecreasing_2.jsonl $lim 1 fixed; $W/p/nondecreasing_2 $L/nondecreasing_2.txt $L/nondecreasing_2.names $O/nondecreasing_2.jsonl $lim 1 ehrhart
$W/p/sub22_rest_2 $L/sub22_rest_2.txt $L/sub22_rest_2.names $O/sub22_rest_2.jsonl $lim 1 A253392 A253393 A253394 A253395 A253396; $W/p/sub22_rest_2 --special $L/sub22_rest_2.txt $L/sub22_rest_2.names $O/sub22_rest_2.jsonl; cd $W/tm/fam/sub22_rest_2; python3 diagonal.py; python3 residue.py
$W/p/sub22_sums --extra $L/sub22_sums.txt $O/sub22_sums.jsonl
$W/p/rest_1 $L/rest_1.txt $L/rest_1.names $O/rest_1.jsonl special; cd $W/tm/fam/rest_1; python3 extras.py $O/rest_1.jsonl
$W/p/perm_moves extras $L/perm_moves.txt $O/perm_moves.jsonl
$W/p/links_tilings --triangle-knights $L/links_tilings.txt $L/links_tilings.names $O/links_tilings.jsonl; $W/p/links_tilings --residue $L/links_tilings.txt $L/links_tilings.names $O/links_tilings.jsonl
$W/p/sub22_rest_1 -fast $L/sub22_rest_1.txt $L/sub22_rest_1.names $O/sub22_rest_1.jsonl $lim A205023 A205024; $W/p/sub22_rest_1 -tables $L/sub22_rest_1.txt $O/sub22_rest_1.jsonl
CELL=1 $W/p/sub33_rest $L/sub33_rest.txt $L/sub33_rest.names $O/sub33_rest.jsonl $lim 1 A204414 A204479
touch $O/sub22_edges.jsonl; cd $W/tm/fam/sub22_edges; python3 special.py write
JOBS
} | tr '\n' '\0' | xargs -0 -P 3 -I{} bash -c '( {} ) > /dev/null 2>> '"$W/err"
python3 - "$O" <<'PY'
import json,glob,os,sys
def load(p):
    s=set(); bad=set()
    for l in open(p,encoding='utf-8'):
        try: d=json.loads(l)
        except Exception: continue
        if d.get('status')=='PROVED': s.add(d['id'])
        elif d.get('status') in('FALSE','MODEL_MISMATCH'): bad.add(d['id'])
    return s,bad-s
for p in sorted(glob.glob(sys.argv[1]+'/*.jsonl')):
    f=os.path.basename(p); n,bad=load(p); o,_=load('results/'+f); print(f"{f[:-6]}: {len(n&o)} recorded sequences proved again by the extra steps; not proved now: {sorted(bad)}")
PY
[ -n "$KEEP" ] && cp "$O"/*.jsonl "$KEEP/" && cp "$W/err" "$KEEP/err.txt"; true
