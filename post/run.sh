#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++20 -O3 ../entry/policy.cpp -o "$tmp/gen"
g++ -std=c++20 -O3 safe.cpp -o "$tmp/safe"
"$tmp/gen" | python3 scan.py
python3 verify.py
"$tmp/safe" | python3 check.py
