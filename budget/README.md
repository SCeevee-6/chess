# Checks from the starting position

The two sides play adversarially throughout. A check can involve sacrificing the queen, so success here says little about which opening gives the best game. The results concern legal move sequences. There is no engine evaluation.

## First check from the opening

**Only 1.e3, 1.e4, 1.Na3 and 1.Nc3 let White force the first check of the game by White's fifth move.** The deadline is sharp. Black can prevent any White check through White's fourth move. The forcing strategy examines every Black reply and fails immediately if Black can give check first. Against each of the other 16 openings Black can either check first or keep White from checking through move five.

### A minimal second-move repertoire after 1.e3

The [full PGN](first-check.pgn) covers 2,403 terminal histories. Follow this table on move two. Later moves depend on Black's replies.

| Black's answer to 1.e3 | White's second move |
| --- | --- |
| Nf6 | Nc3 |
| c6, e5, e6, f5, f6, g5, Nc6 | Queen to h5 |
| Everything else | Bishop to b5, capturing if necessary |

Three distinct moves, counted as origin and destination pairs, are necessary. After **1...e6**, the only possible second move meeting the objective is Qh5. After **1...g6**, White must choose from Bb5, Qf3 and Qg4. After **1...Nf6**, White must choose from Na3 and Nc3. The three sets are disjoint. The computer proof gives Black a refutation for every move outside the indicated set. It does not need every move inside a set to work.

### Black's first check

For Black we ask a different question. When can Black guarantee **a check of its own**, even if White checks first? The first five rows give the smallest such move number. The last gives a lower bound. White can prevent Black from checking through the preceding move. The opening move is fixed, and White plays adversarially from move two.

| White opens with | Earliest guaranteed Black check |
| --- | ---: |
| d3, f3 | 3 |
| f4 | 4 |
| a3, a4, b3, b4, Nf3, Nh3, h3, h4 | 5 |
| Na3, Nc3, c4, d4, e4, g4 | 6 |
| c3, g3 | 7 |
| e3 | At least 8 |

Only **1.e3** allows White to avoid check through Black's seventh move. The defense after 1.e3 and the White strategy that gives the first check of the game are separate. We have not proved that a single strategy achieves both.

### Which Black replies work against 1.e3?

The move **1...e6** remains under investigation. Against the other 19 replies, White has the following defense through Black's eighth turn. Each second move is followed by a strategy that depends on Black's later play.

| Black's first move | White's second move |
| --- | --- |
| Na6 or Nc6 | Bd3 |
| c5 | Be2 |
| e5 | Nf3 |
| The 15 remaining replies other than e6 | g3 |

The [eighth-move search](eighth.cpp) handles the replies separately. It tries candidate second moves in order. After fixing the first three plies it uses the same defense recurrence as [deny.cpp](deny.cpp) for Black's seven remaining turns. The [log](eighth.txt) gives Black's first move, White's successful reply and visits to the last level, including trials that failed. The sum is 8,260,556,298 visits, including transpositions. [check_eighth.py](check_eighth.py) confirms the opening coverage and move legality using python-chess, then recomputes the subtrees with C++.

### Verification

* [race_white.cpp](race_white.cpp) generates the four winning strategies. [prevent.cpp](prevent.cpp) generates Black's answers for the other 16 openings and the exclusions needed for the repertoire proof. [check_race.py](check_race.py) independently checks the 102,048 White choices and 287,286 Black choices with python-chess. It enforces the table after 1.e3. [export.py](export.py) turns that part into the PGN.
* The same defense generator also denies White a check for four moves and Black a check for five. The latter starts with 1.c3. [verify_first.py](verify_first.py) replays these shorter defenses. [First-check counts](first-checks.txt) give the terminal histories at each ply.
* [force_black.cpp](force_black.cpp) finds a Black strategy for each of the 19 exact entries in the [opening table](deadlines.txt). [check_black.py](check_black.py) reads White/Black move pairs in depth-first order. At each node it independently generates the set of legal White moves, removes each supplied move exactly once, checks Black's chosen reply and recurses until check. It rejects early termination, unread choices, and a missed deadline. The [Black results](black.txt) give terminal histories by Black move number. Both forcing verifiers check for an opponent's threefold repetition claim.
* [deny.cpp](deny.cpp) proves the other direction for each opening. On Black's turn a legal checking move refutes the node immediately. With more than one turn remaining, **every** legal Black move must admit some White reply that restores the invariant. If Black has no legal move the defense succeeds. The final Black turn uses the [check filter](../opening/README.md). The [defense log](denial.txt) gives the remaining non-check allowance, nodes expanded and cache hits. The cache checks the complete board including castling and en passant and the exact remaining depth.

The twenty lower bounds rely on C++ recomputation. The Python replay covers the positive checking strategies and all defenses in the first two bullets. The large strategy trees are regenerated locally.

## How many non-checking moves must a mating attack use?

Pick an attacker. Count **all** moves by that player that do not give check, including captures, castling, promotions and replies to a check. Defender moves cost nothing. A double check counts as one checking move.

| Allowed non-checking moves by the attacker | Checks Black can limit White to | Checks White can limit Black to |
| ---: | ---: | ---: |
| 5 | 1 | 0 |
| 6 | 1 | 0 |

Each cell also guarantees no mate within the allowance. These are separate defenses. The zeroes follow from the seven-move defense after 1.e3 above. Before Black's first check all its moves are non-checks. The one-check bound is sharp by White's forcing strategy. Both rows are exact.

Consequently, if either color has a forced mate from the initial position, **some branch requires at least seven non-checking moves by that color**. This also excludes strategies promising either mate or uninterrupted checking forever after at most six non-checks. Checks and non-checks may be interleaved arbitrarily. Draws without checking remain possible in principle.

### A common first reply for Black

**1...a5 works after all 20 White openings.** Black can then adapt to White, preventing mate and allowing at most one White check before White makes a seventh non-checking move. Since White can always check by move five, one is the best limit Black can guarantee. The move 1...a5 has no claimed optimality for ordinary chess.

[one.cpp](one.cpp) asks if White can force either mate or two checks within the allowance. At a White node, try every legal check, decreasing the number still needed, and every permitted non-check, decreasing the allowance. At a Black node the attack must work against every legal reply. With no reply, checkmate succeeds even on the first check and stalemate fails. Each White move strictly decreases the sum of the two counters. A cached failure covers a smaller non-check allowance with the same board and the same number of checks needed.

The [log](one.txt) records White's opening, Black's first successful defense and calls for that opening. The search made 238,800,275 calls including repeated positions. The [controls](one_controls.cpp) check immediate mate and a position where a quiet move is necessary. The [audit](audit_one.py) restarts the solver for each opening with the check filter disabled, expanding all candidate moves on the final turn. The [rerun](full-one.txt) made 315,792,806 calls. It uses the same underlying C++ generator. Python independently checks the set of opening moves and legality of 1...a5.

### General check bounds

For a fixed attacking color let an attack node have arguments (q, t). We ask the defense to prevent mate with at most q further non-checks by the attacker while conceding at most t further checks. The first non-check beyond the allowance is outside the claim. Even at q = 0 the search continues on every legal check.

* On a checking move, decrease t. If t was already zero, this defense fails.
* On a non-checking move, decrease q. Skip that move if q was already zero.
* At each defender turn, one legal reply proving the new bound suffices. Stalemate is safe. Checkmate is a failure.
* Combine all allowed attacker moves by taking the maximum number of checks, including the current move where applicable. If the attacker has no allowed move the defender is safe.

Each round consumes one unit of q + t, so induction proves the returned bound. An infinite sequence of checks would have to pass a forbidden next check. Ignoring draw adjudication only extends the attacker's opportunities.

[limit.cpp](limit.cpp) caches positive proofs only. Reuse requires a matching full board, a fixed attacker throughout the run, at least as many covered non-checks, and a proved bound no larger than t. Search work limits can abandon a defense. They cannot validate one. The [reported counts](bounds.txt) include repeated nodes and failed trials. This more general search gives weaker bounds than the dedicated solvers above, including a bound of two checks for White with six non-checks. [controls.cpp](controls.cpp) tests a one-check position, cache direction and Fool's mate. Verification of these mixed-move bounds requires rerunning the C++ search.

## Replay

From this directory, use Bash, GCC with C++20, Python 3.12 and `chess==2.0.0`. All C++ experiments use the [opening move generator](../opening/survival.cpp). With the default of two workers, allow about 1 GiB RAM and up to several hours for a full run. Most of the work is in the eighth-move defense.

* `bash run.sh white` replays the first-check race, the repertoire proof and the two shorter defenses.
* `bash run.sh black` generates and replays the Black checking strategies.
* `bash run.sh deny` checks the twenty lower bounds.
* `bash run.sh bounds` runs controls and the mixed-move searches.
* `bash run.sh one` checks the sharp one-check bound and the common first reply.
* `bash run.sh audit` rechecks 1...a5 using full move generation. Set `JOBS` to change the default of two parallel processes.
* `bash run.sh eighth` rechecks the 19 defenses after 1.e3. Use `JOBS=6 bash run.sh eighth` for six parallel processes with about 2 GiB of table memory. For the opening coverage alone, run `python3 check_eighth.py --list`.
* `bash run.sh` runs all parts.

To inspect the White forcing strategy separately, compile `g++ -std=c++20 -O3 race_white.cpp -o /tmp/white-check` and run `/tmp/white-check > /tmp/white.txt`. Each line gives the concatenated UCI history, followed by White's chosen UCI move. The first four characters select the opening. The Black strategy generator instead writes two integers per line. Each encodes 64 times the starting square plus the destination, with a1 numbered zero. Promotions add 4096 times the promotion code, from 1 for knight through 4 for queen.
