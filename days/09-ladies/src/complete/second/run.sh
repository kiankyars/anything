#!/bin/bash
# Repeats the two second programs from scratch, on one core. They are compiled into a temporary folder.
#   numbers.cpp  : every board from 3 x 3 to 110 x 110 with whole numbers, about 4 minutes, 1 GB of memory (another limit: bash run.sh 60, 15 seconds)
#   symbolic.cpp : the search with unknown numbers, about 4 minutes. It needs the Parma Polyhedra Library (Debian and Ubuntu: apt install libppl-dev).
cd "$(dirname "$0")"; B=$(mktemp -d)
g++ -O3 -march=native -std=c++17 -o "$B/numbers" numbers.cpp && LOOK=1 "$B/numbers" ${1:-110} 2>/dev/null
g++ -O2 -w -std=c++17 $FLAGS -o "$B/symbolic" symbolic.cpp -lppl -lgmpxx -lgmp && {
  for c in 9 7 15 0 3; do "$B/symbolic" $c 3 600 | grep -E 'corner set|FINISHED'; done      # corners: two opposite, three, four, none, two on one side
  "$B/symbolic" pieces 1 1000 0 0 1000000 600 0 0 | grep -E 'corner set|PIECES|closing'; }     # one corner, without the beginning K
rm -r "$B"
