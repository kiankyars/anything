#!/bin/bash
# reproduce.sh FOLDER [T] : rebuild the whole table in an empty folder. T limits the box size (width + length <= T).
# T = 18 -> 21 lakes (a minute), 24 -> 39 lakes, 30 -> 64 lakes (long). Needs g++ and Python 3 with the python-sat package.
set -e
F=${1:?give an empty folder}; T=${2:-24}; H=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$F/src"; cp "$H"/*.cpp "$H"/*.py "$F/src/"; cd "$F"
for p in swan_dp swan_dual swan_gen swan_sym shape_check euler_dp hex_dp; do g++ -O3 -march=native -w -o $p src/$p.cpp; done
E=$(( T < 14 ? T : 14 )); N=$(python3 -c "print({14:11,16:15,18:21,20:26,22:32,24:39,26:47,28:55,30:64}.get($T - $T % 2, 5))")
echo "== main count: sizes and placements, all boxes (follows the land)"; python3 src/table.py 6 $T
echo "== second method: the same boxes, following the water";             python3 src/dual_check.py $T
echo "== third method: every shape, by Euler's formula (small boxes)";    python3 src/euler_check.py $E
echo "== every island listed and flood-filled (where few enough)";        python3 src/free.py 1 $N 20000
echo "== numbers of different islands (Burnside)";                        python3 src/burnside.py $T
echo "== symmetric counts again with a SAT solver";                       python3 src/sat_check.py table 1 $N
echo "== hexagon tiles, up to 5 lakes";                                   python3 src/hex_table.py 5; python3 src/hex_free.py 5
