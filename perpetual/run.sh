#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in screen refine graph; do
    g++ -std=c++20 -O3 -march=native "$src.cpp" -o "$tmp/$src"
done
python3 verify.py
for ply in {0..5}; do
    "$tmp/screen" "$ply" 9 > "$tmp/roots$ply" 2>> "$tmp/counts"
done
diff -u counts "$tmp/counts"
# Check the partition, including multiplicities, without depending on move order.
cut -d' ' -f1-5 short.txt > "$tmp/short"
cat histories.txt "$tmp/short" | sort > "$tmp/all"
sort "$tmp/roots5" | diff -u "$tmp/all" -
"$tmp/refine" < "$tmp/short" > "$tmp/check"
diff -u short.txt "$tmp/check"
python3 build.py "$tmp/graph" > "$tmp/policy"
diff -u strategy.json "$tmp/policy"
echo "Classification, cyclic proof and regeneration verified."
