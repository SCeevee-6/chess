#!/bin/bash
# Run all experiments or a named component. The generated strategies are temporary.
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
part=${1:-all}
case "$part" in
    white|black|deny|bounds|one|audit|eighth|joint|all) ;;
    *) echo "Choose white, black, deny, bounds, one, audit, eighth, joint or all" >&2; exit 2 ;;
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
        # Reproduce the seven-move defense here. The next turn is checked by eighth.
        if [[ "$m" == e2e3 ]]; then d=8; fi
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

if [[ "$part" == one || "$part" == all ]]; then
    compile one_controls
    "$tmp/one_controls"
    compile one
    "$tmp/one" > "$tmp/one.log"
    diff -u one.txt "$tmp/one.log"
    echo "One-check bound verified"
fi
if [[ "$part" == audit || "$part" == all ]]; then
    g++ -std=c++20 -O3 -march=native -DFULL_MOVES one.cpp -o "$tmp/full"
    python3 audit_one.py "$tmp/full" > "$tmp/full.log"
    diff -u full-one.txt "$tmp/full.log"
    cat "$tmp/full.log"
fi

if [[ "$part" == eighth || "$part" == all ]]; then
    compile eighth
    compile qf3
    python3 check_eighth.py "$tmp/eighth" "$tmp/qf3"
fi

if [[ "$part" == joint || "$part" == all ]]; then
    compile joint
    for m in b1a3 b1c3 e2e4 e2e3; do
        "$tmp/joint" 5 "$m" | python3 check_joint.py 5 "$m" >> "$tmp/joint.log"
    done
    "$tmp/joint" 6 e2e3 | python3 check_joint.py 6 e2e3 >> "$tmp/joint.log"
    diff -u joint.txt "$tmp/joint.log"
    echo "Joint checking deadlines verified"
fi
