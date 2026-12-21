#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++20 -O3 -march=native policy.cpp -o "$tmp/generate"
"$tmp/generate" > "$tmp/choices"
python3 verify.py < "$tmp/choices" | tee "$tmp/report"
diff -u results.txt "$tmp/report"
