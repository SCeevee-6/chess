# Chess strategy certificates

The long-term question is whether White or Black can force a win from the standard starting position. **The initial position remains unsolved.** These experiments test ways to certify a strategy against all legal replies.

| Experiment | Result | Scope |
| --- | --- | --- |
| [Perpetual check](perpetual/) | Exactly 53 five-ply histories permit forced perpetual check. No shorter setup suffices. | Cooperative setup, then adversarial play. Checkmate is excluded from the objective. |
| [Entry obstruction](entry/) | Either player can permanently avoid both saved families. | Exact pawn-removal times of three White moves and four Black moves. |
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
(cd entry && bash run.sh)
```

The two certified families cannot by themselves settle the opening via forced entry. Either player can make both unreachable, even at substantial material cost. A proof from the initial array would have to cover the resulting play as well. The checking graph gives one reusable test for future candidate positions. Every chosen move must survive every legal reply inside the certified set or reach a proved safe terminal outcome.
