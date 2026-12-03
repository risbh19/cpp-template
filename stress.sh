#!/bin/bash
set -e
# stress.sh (Linux / macOS / WSL). Run: bash stress.sh
g++ -std=c++17 -O2 -o sol sol.cpp   || exit 1
g++ -std=c++17 -O2 -o brute brute.cpp || exit 1
g++ -std=c++17 -O2 -o gen gen.cpp   || exit 1
for ((i = 1; ; i++)); do
    ./gen $i > in.txt
    ./sol < in.txt > out_sol.txt
    ./brute < in.txt > out_brute.txt
    if ! diff -q -b out_sol.txt out_brute.txt > /dev/null; then
        echo "DIFF on seed $i"; cat in.txt; exit 1
    fi
    if (( i % 100 == 0 )); then echo "ok $i"; fi
done
