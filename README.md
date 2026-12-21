# Chess strategy certificates

The long-term question is whether White or Black can force a win from the standard starting position. **The initial position remains unsolved.** These experiments test ways to certify a strategy against all legal replies.

| Experiment | Result | Scope |
| --- | --- | --- |
| [Perpetual check](perpetual/) | Five setup plies are necessary and sufficient to begin a forced perpetual check. | Cooperative setup, then adversarial play. Checkmate is excluded from the objective. |
| [Pawn walls](fortress/) | A king shuffle guarantees a draw for either color in a family with 24 pieces. | One reachable example with a cooperative mating continuation. |
| [Opening survival](opening/) | Each player can avoid mate through the opponent's seventh move. | Starts at the initial array. Finite horizon only. |

For the quickest replay, install the tested Python dependency with `python3 -m pip install chess==2.0.0`, then run the following from the repository root.

```sh
(cd perpetual && python3 verify.py)
(cd fortress && python3 verify.py)
```

Full computational checks also require Bash and a C++20 compiler with GCC extensions.

```sh
(cd perpetual && bash run.sh)
(cd opening && bash run.sh)
```

The central missing step is to force entry into a certified safe set from the starting position. A cooperative line proves reachability only. For a fixed defending color, a backward search may add a defender position with one safe move or a nonterminal opponent position whose every legal move is safe. Drawn terminal positions and wins for the defender are also safe. The two colors need separate guarantees.
