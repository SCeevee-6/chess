# Earliest perpetual checking from the standard array

Sam Loyd’s historical construction reaches the same deadline. See [prior work](../PRIOR_WORK.md) for the source and its match in the enumeration.

**The minimum setup length is five plies. Exactly 53 of the 4,865,609 legal five-ply histories qualify, reaching 13 distinct positions.** Here the players cooperate during setup. From that point on, the player to move has to give a non-mating check every turn against every legal reply. The first check can be Black's third move. This is a computational result about a specific strategy class. No claim of historical priority is intended.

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

## Complete classification at five plies

Of the 76 histories surviving nine rounds, 16 fail at ten checks, six at eleven and one at twelve. The replay checks each failure in [short.txt](short.txt). It also compares the full multiset of 76 histories against the union of those 23 and the 53 in [histories.txt](histories.txt).

All 13 positive roots still have 32 pieces. [strategy.json](strategy.json) maps 131 Black-to-move boards to legal checks. [verify.py](verify.py) uses python-chess to verify the openings and every edge of the policy. There are 228 reply edges and 54 states with multiple replies. Every chosen check has at least one legal reply. Every reply leads to another board in the policy. This proves indefinite checking by induction. The keys include turn, castling rights and usable en passant targets.

### The last case

After **1.g4 e6 2.g5 Bc5 3.g6**, play begins **3...Bxf2+ 4.Kxf2 Qh4+**. Black must cover 5.Ke3, 5.Kf3 and 5.Kg2. The policy for this opening alone reaches 59 positions with 141 possible reply edges. The earlier bounded search in [long.cpp](long.cpp) and its input [remaining.txt](remaining.txt) are retained for comparison. The cyclic proof settles this case.

[graph.cpp](graph.cpp) expands checking positions in breadth-first order. Each check links to the whole set of positions after White's legal replies. Short escape tests discard unpromising checks. After each layer, start with all expanded positions and repeatedly remove any position without a check whose entire nonempty reply set remains inside. A reply outside the expanded graph invalidates that check for this iteration. If the root survives, take one such check per reachable position. If it fails, expand further. Failure within the graph alone gives no negative conclusion.

For the last case the root survives after expanding 4,332 positions. [build.py](build.py) merges the resulting policies and removes unreachable rows. The separate checker validates the merged policy directly.

## Reproduction

Run from this directory with GCC supporting C++20, Bash, Python 3.12 and `chess==2.0.0`.

- `python3 verify.py` checks the positive certificate without a C++ build.
- `bash run.sh` also repeats the exhaustive screen, checks the partition and the negative results, then regenerates and compares the entire policy.

The C++ searches use [the opening move generator](../opening/survival.cpp). The counts through nine checks were also reproduced with the checking-move filter disabled by changing `b.gen(c, a, true)` in screen.cpp to `b.gen(c, a, false)`. This cross-check shares the underlying move generator. Only the positive certificates have a separate Python proof checker.
