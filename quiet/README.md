# Earliest quiet move followed by uninterrupted checks

**Six setup plies are necessary and sufficient.** Starting at the normal array, the players may cooperate during setup. Then the player to move must play a non-capturing, non-checking, non-promoting move that leaves a legal reply. After every reply, that player must give check on every turn until checkmate or indefinitely. The same minimum holds if we require the checks to end in mate.

A ply is one move by one player. A check that ends in mate succeeds immediately. For the indefinite option, test ordinary move legality with draw adjudication deferred. This lets the defense challenge the checking strategy even beyond a draw. The positive example actually mates before any draw rule applies.

## A position requiring a quiet move in this strategy class

Play **1.e3 e5 2.Bc4 Ke7 3.f4 Kf6**. White's only check is 4.fxe5+, after which 4...Ke7 leaves no further check. Instead **4.Qh5!** forces mate, with only checks by White from move five onward.

| Black's reply | Maximum further White checks in the certificate |
| --- | ---: |
| 4...d5 | 7 |
| 4...exf4 | 5 |
| Each of the other 23 replies | 1 |

One longest line is **4...d5 5.Qg5+ Ke6 6.Qxe5+ Kd7 7.Qxd5+ Ke7 8.Qxf7+ Kd6 9.Qd5+ Ke7 10.Qe5+ Kd7 11.Qe6#**. The [PGN](witness.pgn) includes every defense. Seven checks are necessary in the worst case after 4.Qh5 when restricted to checking continuations. After 4...d5, the verifier finds an escape from every attempt to mate in six checks. We make no claim about the fastest unrestricted mate.

The six setup plies are cooperative. The result gives White a forced win from the displayed position, with no implication that White can force that position from move one.

## Lower bound

Let F(0) be true. F(h) holds if the attacker has a legal check after which every legal reply gives F(h−1). With no reply, the check is mate and qualifies. For a quiet move to succeed, every legal reply must give F(h) for every finite h. The search uses this necessary condition. A finite pass alone never certifies perpetual checking.

The [screen](sweep.cpp) enumerates all histories including the candidate quiet move. Each number counts histories, including transpositions. Columns in [counts.txt](counts.txt) give setup length, quiet candidates, then survival through one to six checks.

| Setup plies | Quiet candidates | Through 3 | Through 5 | Through 6 |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 20 | 0 | 0 | 0 |
| 1 | 400 | 0 | 0 | 0 |
| 2 | 8,856 | 0 | 0 | 0 |
| 3 | 195,252 | 6 | 0 | 0 |
| 4 | 4,761,972 | 526 | 6 | 0 |
| 5 | 115,612,680 | 18,086 | 139 | 7 |

The seven [survivors](survivors.txt) from 120,579,180 candidates reach three boards. If the white king stands on e3, White plays f3. If it stands on f3, White plays d3. From each resulting position, White can break every Black attempt by the seventh check. This excludes both indefinite checking and forced checking mate after the candidate quiet move.

## Replay

With Python 3.12 and the package `chess==2.0.0`, run `python3 verify.py` from this directory. The Python verifier independently checks the seven exclusions, the immediate-check alternative, all 50 White choices in [mate.txt](mate.txt), every legal Black reply, draw availability in the mate tree and the lower bound after 4...d5. It also compares the exported PGN. The [results](results.txt) count 35 mating leaves.

For the complete enumeration run `bash run.sh` with GCC, C++20 and OpenMP. The default is four threads. The script regenerates the mate tree using [mate.cpp](mate.cpp), enumerates all six shorter setup lengths, compares counts and histories, then runs the Python verifier. The exhaustive lower bound relies on the C++ [move generator](../opening/survival.cpp). The Python verifier does not repeat the 120 million candidate screen.
