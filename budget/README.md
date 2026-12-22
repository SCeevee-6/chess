# Checks from the starting position

The five-move first-check result and all four openings appear in earlier sources. See [prior work](../PRIOR_WORK.md) for the historical record and the scope of our verification.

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

### Combining attack and defense

**White can guarantee a check by move five and simultaneously prevent Black from checking through Black's fifth move. Only 1.e3 works. Extending the defensive guarantee to Black's sixth move is impossible under the same attacking deadline.**

1. Either joint guarantee would win the first-check race, so the four-opening classification above eliminates 16 possible starts.
2. After 1.Na3 or 1.Nc3 Black plays 1...Na6. After 1.e4 Black plays 1...e6. In each case, Black can either check by move five or leave White without any check through White's fifth turn.
3. After 1.e3 the White strategy covers every Black reply through move five. In particular, after 1...e6 it plays 2.Qh5.
4. To defeat the stronger guarantee after 1.e3, Black plays 1...e6. The Black strategy then either checks by move six or prevents White from checking through White's fifth turn. Thus no single strategy gives White both the five-move attack and the eight-move defense described below.

[joint.cpp](joint.cpp) generates these strategies. [check_joint.py](check_joint.py) verifies the move streams with python-chess, tracks whether White has checked, and expands every opposing move. For the White strategy, the stream starts after 1.e3 and pairs each Black move with White's response. The checker generates the final Black turn. For the Black strategies, pairs are in White-Black order. A zero instead of a Black move is accepted only after White's fifth turn passes without a White check. The [replay log](joint.txt) covers 215,920 pairs in the White strategy and 173,339 in the four Black strategies. The earlier PGN addresses the first-check race alone.

### Black's first check

For Black we ask a different question. When can Black guarantee **a check of its own**, even if White checks first? The first five rows give the smallest such move number. The last gives a lower bound. White can prevent Black from checking through the preceding move. The opening move is fixed, and White plays adversarially from move two.

| White opens with | Earliest guaranteed Black check |
| --- | ---: |
| d3, f3 | 3 |
| f4 | 4 |
| a3, a4, b3, b4, Nf3, Nh3, h3, h4 | 5 |
| Na3, Nc3, c4, d4, e4, g4 | 6 |
| c3, g3 | 7 |
| e3 | At least 9 |

**1.e3 is the unique opening that lets White prevent check through Black's seventh move. It also works through Black's eighth.** Thus Black needs at least nine moves to guarantee a check against arbitrary play. Whether nine suffice is open here.

### White's defense through move eight

After 1.e3, use the following table. Each second move is followed by a strategy that depends on Black's later play.

| Black's first move | White's second move |
| --- | --- |
| Na6 or Nc6 | Bd3 |
| c5 | Be2 |
| e5 | Nf3 |
| e6 | Qf3 |
| All other replies | g3 |

The [eighth-move search](eighth.cpp) handles 19 replies separately. It tries candidate second moves in order. After fixing the first three plies it uses the same defense recurrence as [deny.cpp](deny.cpp) for Black's seven remaining turns. The [log](eighth.txt) gives Black's first move, White's successful reply and visits to the last level, including trials that failed. The sum is 8,260,556,298 visits, including transpositions.

After **1.e3 e6 2.Qf3**, [qf3.cpp](qf3.cpp) splits the search again. For each of [30 Black replies](qf3.txt), it rejects an immediate check and finds a White response that prevents checks on Black moves three through eight. The 30 independent searches made 1,059,601,839 last-level visits. The two stages together made **9,320,158,137 last-level visits**. Transpositions and failed trials can count more than once.

[check_eighth.py](check_eighth.py) uses python-chess to check coverage of all 20 first replies, White's listed responses and the 30 second replies after 2.Qf3. It then runs C++ to recompute the 49 subtrees. Python does not independently replay those deeper subtrees.

As a cross-check, a single search from 1.e3 e6 also selected 2.Qf3 without being given this move. It made [2,471,411,400 last-level visits](direct.txt) with one shared cache, including earlier trials. To repeat just this cross-check, compile `g++ -O3 -std=c++20 -march=native eighth.cpp -o /tmp/eighth` and run `/tmp/eighth e7e6 | diff -u direct.txt -`. This is the same C++ recurrence with a different division of the work.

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
| 0 to 3 | 0 | 0 |
| 4 to 6 | 1 | 0 |

These bounds are exact and each defense also prevents mate. Until a player's first check, every move by that player is a non-check. Black can deny White a check through move four. White can force a check by move five and Black can prevent a second through six non-checks. In the reverse direction, the eight-move defense after 1.e3 gives a bound of zero even for **seven** non-checks by Black.

Consequently, any White mating strategy from the initial position must use **at least seven White non-checks on some branch**. Any Black mating strategy must use **at least eight Black non-checks on some branch**. These obstructions also apply to strategies promising either mate or uninterrupted checking forever. Checks and non-checks may be interleaved arbitrarily. Draws without checking remain possible in principle.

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

* `bash run.sh joint` verifies the joint result using the four-opening classification.
* `bash run.sh white` replays the first-check race, the repertoire proof and the two shorter defenses.
* `bash run.sh black` generates and replays the Black checking strategies.
* `bash run.sh deny` checks the twenty original lower bounds, including seven moves after 1.e3.
* `bash run.sh bounds` runs controls and the mixed-move searches.
* `bash run.sh one` checks the sharp one-check bound and the common first reply.
* `bash run.sh audit` rechecks 1...a5 using full move generation. Set `JOBS` to change the default of two parallel processes.
* `bash run.sh eighth` rechecks all 49 subtrees for the eighth-move result. Use `JOBS=6 bash run.sh eighth` for six parallel processes with about 2 GiB of table memory. For the opening coverage alone, run `python3 check_eighth.py --list`.
* `bash run.sh` runs all parts.

To inspect the White forcing strategy separately, compile `g++ -std=c++20 -O3 race_white.cpp -o /tmp/white-check` and run `/tmp/white-check > /tmp/white.txt`. Each line gives the concatenated UCI history, followed by White's chosen UCI move. The first four characters select the opening. The Black strategy generator instead writes two integers per line. Each encodes 64 times the starting square plus the destination, with a1 numbered zero. Promotions add 4096 times the promotion code, from 1 for knight through 4 for queen.
