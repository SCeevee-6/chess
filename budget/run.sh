#!/bin/bash
# Run all experiments or a named component. The generated strategies are temporary.
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
part=${1:-all}
case "$part" in
    white|black|deny|bounds|all) ;;
    *) echo "Choose white, black, deny, bounds or all" >&2; exit 2 ;;
esac
compile(){
    g++ -std=c++20 -O3 -march=native "$1.cpp" -o "$tmp/$1"
}
if [[ "$part" == white || "$part" == all ]]; then
    compile race_white
    compile prevent
    "$tmp/race_white" > "$tmp/trees"
    python3 check_race.py force < "$tmp/trees" > "$tmp/white"
    python3 export.py < "$tmp/trees" > "$tmp/first.pgn"
    diff -u first-check.pgn "$tmp/first.pgn"
    "$tmp/prevent" refute | python3 check_race.py refute >> "$tmp/white"
    "$tmp/prevent" 0 | python3 verify_first.py white >> "$tmp/white"
    "$tmp/prevent" 1 | python3 verify_first.py black >> "$tmp/white"
    diff -u first-checks.txt "$tmp/white"
    echo "White's first check and both short defenses verified"
fi
if [[ "$part" == black || "$part" == all ]]; then
    compile force_black
    while read -r m d; do
        [[ "$d" == ">="* ]] && continue
        "$tmp/force_black" "$m" "$d" | python3 check_black.py "$m" "$d" >> "$tmp/black"
    done < deadlines.txt
    diff -u black.txt "$tmp/black"
    echo "Black's checking strategies verified"
fi
if [[ "$part" == deny || "$part" == all ]]; then
    compile deny
    while read -r m d; do
        d=${d#>=}
        "$tmp/deny" "$m" "$((d-1))" >> "$tmp/deny.log"
    done < deadlines.txt
    diff -u denial.txt "$tmp/deny.log"
    echo "White's defenses verified"
fi
if [[ "$part" == bounds || "$part" == all ]]; then
    compile controls
    "$tmp/controls"
    compile limit
    for player in 0 1; do "$tmp/limit" "$player" 5 1 >> "$tmp/log"; done
    "$tmp/limit" 0 6 2 >> "$tmp/log"
    "$tmp/limit" 1 6 4 >> "$tmp/log"
    diff -u bounds.txt "$tmp/log"
    echo "Check bounds verified"
fi
