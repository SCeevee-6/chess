# Can a player force entry into the two certified families?

**No. Either player can permanently prevent entry into their union from the standard starting position.** The targets are the [24-piece walls](../fortress/) and the [131 Black-to-move positions](../perpetual/strategy.json) of the explicit perpetual-check policy. The result only concerns these targets. The avoidance strategy may sacrifice a queen and gives no guarantee about the result of the game.

## An exact opening problem

Pick one player whose objective is to reduce the total number of pawns below 16, regardless of whose pawn disappears. The opponent tries to keep all pawns. Count the designated player's turns. Both games start from the ordinary initial array with White to move.

| Designated player | Can force a missing pawn by | Opponent can retain 16 through |
| --- | --- | --- |
| White | White's third move | White's second move |
| Black | Black's fourth move | Black's third move |

Both guarantees are sharp. In the White upper-bound strategy, play **1.c4**. Capture immediately on b5 or d5 if Black played that pawn two squares. Against 1...d6 play 2.Qb3. Otherwise play 2.Qa4. If all pawns remain, White can then capture a pawn on move three. Black's upper-bound strategy varies with White's first move.

## Permanent exclusion

1. Each removal strategy starts by advancing one of the player's a- through d-pawns. The checker verifies that every saved perpetual position requires both players' original a- through d-pawns on their starting squares. A pawn cannot return or be replaced on its starting rank. Before Black's first turn, the e7 pawn is still at home, which separately excludes every saved checking position.
2. Each wall needs 16 pawns. In a file with White at rank h and Black at h+1, the two advances total (h−2)+(7−h−1) = 4 ranks. Summed over all files, the required advance is 32 ranks even if pawns have changed files. No move advances a pawn more than two ranks, so entry requires at least 16 plies. The removal strategies reach fewer than 16 pawns within five or eight plies. Pawn count can never increase.
3. In fact, before pawn loss the adversary cannot start **any forced perpetual check** on their own turn under these strategies. At every such node the verifier also tries to force three successive checks, accepting an earlier checking mate. Every attempt has an escape. The check test allows pawn loss during the hypothetical continuation. After the first pawn disappears, other perpetual-check strategies may become available.

This rules out a proof that relies on forcing the opponent into these two families. It leaves open strategies that win, draw by another mechanism, or force a different perpetual check.

## Replay and trust boundary

Run `bash run.sh` here with Bash, GCC supporting C++20, Python 3.12 and `chess==2.0.0`. The generated strategy stream is temporary. To inspect it, run the following.

```sh
g++ -O3 -std=c++20 policy.cpp -o /tmp/entry-policy
/tmp/entry-policy > /tmp/entries.txt
python3 verify.py < /tmp/entries.txt
```

[policy.cpp](policy.cpp) emits four strategies keyed by the designated player (0 White, 1 Black), bound (0 retention, 1 removal), concatenated UCI history (a dash at the root), and move. The generator uses the repository's C++ move generator. [verify.py](verify.py) independently replays each strategy using python-chess. It enumerates all legal alternatives at the opposing nodes, checks chosen moves and rejects missing or unused rows. At the final removal turn it finds a legal pawn capture itself. All leaves still have a legal move.

The two retention proofs cover 444 and 10,743 terminal histories of the search. The removal proofs cover 366 and 9,107. See [results.txt](results.txt) for the distribution by ply. In that file, the first failed check horizon is the smallest number of successive checks that the opponent cannot force, with checking mate accepted sooner.
