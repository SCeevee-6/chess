# Chess strategy certificates

[Prior work and claim audit](PRIOR_WORK.md) identifies historical results and distinguishes them from the narrower questions tested here.

[Research map](RESEARCH_MAP.md) connects existing solvers, tablebases and proof methods to the next experiments after pawn loss.

The long-term question is whether White or Black can force a win from the standard starting position. **The initial position remains unsolved.** These experiments test ways to certify a strategy against all legal replies.

| Experiment | Result | Scope |
| --- | --- | --- |
| [First pawn loss](post/) | Black can force pawn loss by move four without offering mate in one. A 15-pawn position permits a verified White defense. | Cooperative setup for the defense. |
| [Attack and defense](budget/#combining-attack-and-defense) | Only 1.e3 lets White guarantee a check by move five and prevent all Black checks through move five. | The same attacking deadline rules out guaranteed safety from check through move six. |
| [Checks from the opening](budget/) | Exactly four openings let White force the first check by move five. [Replay 1.e3](budget/first-check.pgn). A separate strategy after 1.e3 prevents check through Black's eighth move. | Adversarial from the start. See the [opening table](budget/#first-check-from-the-opening) for all 20 moves. |
| [Non-checking moves](budget/#how-many-non-checking-moves-must-a-mating-attack-use) | Any forced mate requires at least seven non-checking moves by White or eight by Black on some line, depending on who attacks. | 1...a5 works against every opening for the Black defense. Checks can occur anywhere in the sequence. |
| [Quiet move](quiet/) | Six setup plies suffice and are necessary for a quiet move followed by forced checks until mate or indefinitely. | Cooperative setup, then adversarial play. [Replay 4.Qh5!](quiet/witness.pgn) |
| [Perpetual check](perpetual/) | Exactly 53 five-ply histories permit forced perpetual check. No shorter setup suffices. | Cooperative setup, then adversarial play. Checkmate is excluded from the objective. |
| [Entry obstruction](entry/) | Either player can permanently avoid both the saved perpetual-check positions and the pawn walls. | Exact pawn-removal times of three White moves and four Black moves. |
| [Pawn walls](fortress/) | A king shuffle guarantees a draw for either color in a family with 24 pieces. | One reachable example with a cooperative mating continuation. |
| [Opening survival](opening/) | Each player can avoid mate through the opponent's seventh move. | Starts at the initial array. Finite horizon only. |

For the quickest replay, install the tested Python dependency with `python3 -m pip install chess==2.0.0`, then run the following from the repository root.

```sh
(cd quiet && python3 verify.py)
(cd perpetual && python3 verify.py)
(cd fortress && python3 verify.py)
```

Full computational checks also require Bash and a C++20 compiler with GCC extensions and OpenMP.

```sh
(cd budget && bash run.sh)
(cd quiet && bash run.sh)
(cd perpetual && bash run.sh)
(cd opening && bash run.sh)
(cd entry && bash run.sh)
```

The pawn walls and the saved perpetual-check positions cannot by themselves settle the opening via forced entry. A proof from the initial array would also need to cover opponents who prevent entry, even at substantial material cost. The checking graph gives one reusable test for future candidate positions. Every chosen move must survive every legal reply inside the certified set or reach a proved safe terminal outcome.
