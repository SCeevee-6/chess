# Earliest perpetual checking from the standard array

**The minimum setup length is five plies.** Here the players cooperate during setup. From that point on, the player to move has to give a non-mating check every turn against every legal reply. The first check can be Black's third move. This is a computational result about a specific strategy class. No claim of historical priority is intended.

The test uses ordinary move legality with play continued past draw adjudication for analysis. A mating move is excluded so a forced win by immediate mate cannot count as perpetual checking. A closed checking strategy guarantees at least a draw under ordinary repetition rules. It need not be the best move, and does not show that the opponent can draw.

## A witness with forced replies

After **1.e4 e5 2.f3 Bc5 3.g4**, follow **3...Qh4+ 4.Ke2 Qf2+ 5.Kd3 Qd4+ 6.Ke2 Qf2+ 7.Kd3**. Every White response is unique. The position after 7.Kd3 equals the one after 5.Kd3, including turn, castling rights and en passant availability. Repeat from there. This example uses a weak White opening and makes no recommendation about best play.

## Why an earlier start is impossible

Let C(0) contain every position. A position belongs to C(h+1) if some legal checking move has a nonempty set of legal replies and **every** reply returns to C(h). The checker is the same player after each check and reply. Induction shows that an endless checking strategy requires membership in every C(h). Failure at one finite h proves impossibility.

[screen.cpp](screen.cpp) enumerates legal setup histories and applies this recurrence. The table counts histories, including transpositions. Each row of [counts](counts) records the setup length followed by C(0) through C(9).

| Setup plies | Histories | C(1) | C(4) | C(8) | C(9) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 0 | 1 | 0 | 0 | 0 | 0 |
| 1 | 20 | 0 | 0 | 0 | 0 |
| 2 | 400 | 12 | 0 | 0 | 0 |
| 3 | 8,902 | 435 | 22 | 0 | 0 |
| 4 | 197,281 | 22,448 | 1,065 | 9 | 0 |
| 5 | 4,865,609 | 649,756 | 28,584 | 163 | 76 |

Thus even nine consecutive non-mating checks cannot be guaranteed from any setup shorter than five plies. Together with the cyclic witness this settles the minimum. This lower bound depends on the C++ move generator and the exhaustive run.

## The 76 survivors at five plies

* [histories.txt](histories.txt) contains 52 histories reaching 12 distinct roots, each with all 32 pieces. [strategy.json](strategy.json) maps each of 67 Black-to-move positions to a legal check. [verify.py](verify.py) uses python-chess to check every root, every chosen move, and all 77 reply edges. Eight states have multiple replies. Every successor is in the same finite set. This closure proves unlimited checking without a horizon assumption. The keys omit move counters and normalize unusable en passant targets.
* [short.txt](short.txt) gives 23 more histories and the first failed check count for each. [refine.cpp](refine.cpp) verifies these failures at 10 through 12 checks.
* [remaining.txt](remaining.txt) contains **1.g4 e6 2.g5 Bc5 3.g6**. [long.cpp](long.cpp) verifies at least 20 checks using a table of proven lower and upper bounds, with full board comparisons on lookup. Its finite result leaves perpetual checking unresolved. Therefore the total is 52 or 53 histories. The similar line with 1...e5 is among the certified positives.

## Reproduction

Run from this directory with GCC supporting C++20, Bash, Python 3.12 and `chess==2.0.0`.

- `python3 verify.py` checks the positive certificate alone. It requires no C++ build.
- `bash run.sh` also repeats the exhaustive search, checks the partition of the survivors and verifies the deeper results. Allow roughly 1 GiB of RAM.
- `python3 build.py` optionally regenerates a strategy from the positive histories by testing for cycles on the current path. Run the verifier afterwards. Move ordering can affect the policy.
- To test another horizon for the remaining setup, compile `g++ -std=c++20 -O3 -march=native long.cpp -o /tmp/checks` and run `/tmp/checks 21`. Cost grows quickly.

The C++ experiments reuse [the opening move generator](../opening/survival.cpp). Only the positive certificates have a separate Python proof checker. Increasing the horizon cannot certify an infinite strategy on its own.
