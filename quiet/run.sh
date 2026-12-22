#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
g++ -std=c++20 -O3 -march=native -fopenmp sweep.cpp -o "$tmp/sweep"
g++ -std=c++20 -O3 -march=native mate.cpp -o "$tmp/mate"
"$tmp/mate" > "$tmp/tree" 2> "$tmp/dist"
diff -u mate.txt "$tmp/tree"
for p in {0..5}; do
  "$tmp/sweep" "$p" 6 >> "$tmp/hits" 2>> "$tmp/counts"
done
diff -u counts.txt "$tmp/counts"
diff -u survivors.txt "$tmp/hits"
python3 verify.py
