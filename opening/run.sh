#!/bin/bash
set -eu
for name in survival control probe; do
  g++ -std=c++20 -O3 -march=native "$name.cpp" -o "$name"
done
./control
./survival
./survival 0 7 | diff -u white.log -
./survival 1 7 | diff -u black.log -
echo "Both survival logs reproduced"
python3 compare.py
