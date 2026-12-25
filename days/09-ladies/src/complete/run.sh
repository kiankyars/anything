#!/bin/bash
# Reruns everything that the proof in complete.md uses: one core, about 3 minutes. The programs are compiled into a temporary folder.
cd "$(dirname "$0")"; B=$(mktemp -d)
for f in shallow deep open_case; do g++ -O2 -std=c++17 -o "$B/$f" $f.cpp || exit 1; done
"$B/shallow" 2 && "$B/deep" && "$B/open_case"; code=$?
rm -r "$B"; exit $code
