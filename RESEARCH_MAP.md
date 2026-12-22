# Where solving work can be reused

22 December 2026 · [Repository baseline](https://github.com/SCeevee-6/chess/tree/78536a57ed636f68c34bdec4623f5ab4ce1cf736) · [Earlier priority audit](PRIOR_WORK.md)

The target is the perfect-play value of the ordinary starting position. A weak solution suffices. A win needs one winning strategy. A draw needs a nonloss strategy for each color, which can choose different lines. This review covers papers, project documentation and available data. The proposed tests below have not been run. External implementations and data remain outside the verified code base.

## First decision — screen targets before searching openings

[Entry](entry/) gives us a cheap adversary. White can force the pawn count below 16 by move three, Black by move four. All existing walls need 16 pawns and at least 16 plies to form. The same policies exclude the saved perpetual graph. More examples with those requirements cannot bridge the gap.

1. Export the first pawn-loss leaves of each existing removal policy against **all** replies, retaining a legal move history per representative. Keep separate sets by remover. Record surviving pawn files, ranks, material, turn and special rights. These are opening positions, often far from any wall.
2. For each proposed target, test necessary conditions for reaching it from these leaves. Pawn count, direction, file changes paid for by captures, and surviving original pawns are cheap filters. Start with walls missing a flank pawn, allowing a guarded square to replace the missing obstruction. Also test a family allowing further captures. A single fixed pawn count remains vulnerable.
3. Use [Texel's proof-game kernel](https://github.com/peterosterlund2/texel/blob/master/doc/proofgame.md) as a model for relaxing the path between two boards. It preserves necessary features of every legal sequence. Adapting it to intermediate roots and target predicates needs a separate soundness check. A concrete proof game establishes cooperative reachability only.
4. Reject a family as a sole forced-entry plan against a fixed policy only if all its branches are excluded, including earlier entry. For a whole family, proving one representative impossible is insufficient. A surviving branch merely earns a deeper test. Keep independent terminals such as winning against a queen sacrifice in the full-game solver.

**First meaningful result** — a reachable live nonloss certificate outside the current union after pawn loss, with a legal path from one of those leaves. Stronger milestones are forcing entry against a specified policy and then covering arbitrary defenses. Report these separately. A failed template search says nothing about the starting value.

## The most reusable proof rule

For a chosen color, store a set S containing the root. A state records placement, side to move, castling rights and legal en passant availability. In this sufficient test we deliberately continue through claimable and automatic draws when legal moves remain. No proof step may rely on a clock or repetition claim.

* Check terminals first. Stalemate and mate of the opponent succeed. Mate of the chosen color fails. A separately certified dead position can stop immediately.
* On the chosen color's turn, exhibit one legal move back into S or to a successful terminal. On the opponent's turn, independently regenerate every legal move and check every successor. Unknown exits fail verification.
* Cycles are allowed. Induction excludes defeat on every finite prefix. Earlier draws are harmless. Captures and pawn moves are finite, so any otherwise infinite continuation eventually reaches an automatic draw under [FIDE articles 5 and 9](https://ukrchess.org.ua/arbiter/fide/FIDE_Laws_of_Chess_from_1_January_2023.pdf). Checkmate takes precedence on the last move.

This allows sharing a single nonloss proof across histories. Failure is inconclusive. A win needs progress, for example a decreasing natural number on every proof edge, and must handle intervening draw rights. For exact play track the halfmove clock, repetition context and claims by intended move. [Graph history interaction in depth-first proof-number search](https://www.sciencedirect.com/science/article/abs/pii/S0020025504002749) explains the danger of reusing path-dependent results. A repeated search node alone never proves a draw.

## How to discover useful sets

| Prior work | What to try here | What must be verified |
| --- | --- | --- |
| [Bleicher's Freezer](https://www.freezerchess.com/) and the [fortress benchmark's account of its boundary assumptions](https://www.safesystem2.org/chess-fortresses-a-benchmark-for-neural-network-probabilistic-reasoning) | Fix the pawn structure and constrain the defender's moves. Solve a small graph of mobile pieces. | Every possible opponent exit, including a pawn break or sacrifice, needs a proof or an independently solved successor. |
| [Solving Games Using Incremental Induction](https://es.cs.rptu.de/publications/datarsg/MoGS13.pdf) and [machine-checked king and rook strategy](https://arxiv.org/abs/1801.07528) | Start with the existing king shuffle. Ask a constraint solver for a placement and legal move violating closure. Refine the region or strategy from each counterexample. | Check that the predicate includes a reachable seed. Validate the move encoding independently. A timeout supplies no proof. |
| [Relevance-Zone Reduction](https://arxiv.org/abs/2510.00689), developed for other games | Try removing one piece-location constraint at a time from a proven pattern. | Recheck universal closure after each deletion. Distant checks, pins, knight jumps, promotions and special moves can defeat locality. Passing is illegal and zugzwang matters. |
| [Ambrona's unwinnability paper](https://chasolver.org/FUN22-full.pdf) and [CHA-Solver](https://github.com/miguel-ambrona/chasolver) | Ask whether the opponent can ever mate even with cooperation. If the opponent cannot mate, the chosen color cannot lose over the board. Test both directions for deadness. | A helpmate refutes impossibility in one direction. It leaves strategic defense open. The [live wall](fortress/) is a positive control for that distinction. |
| [Hurd's HOL4 and BDD endgames](https://www.gilith.com/papers/chess.pdf) | Compare symbolic and explicit sets on a tiny pawnless ending before implementing a large symbolic engine. | Four-piece success gives no size guarantee for crowded boards. Measure peak memory and verification time. |

## Reuse data before generating it

* [Syzygy probing](https://python-chess.readthedocs.io/en/stable/syzygy.html) covers up to seven pieces without castling rights. Start with fresh positions just after captures or pawn moves. Keep all five outcome codes, including cursed wins and blessed losses. Distance to zeroing can be rounded and differs from distance to mate. Keep draw-rule-dependent leaves separate from the history-independent proof above.
* [Lichess Op1](https://lichess.org/@/Lichess/blog/op1-partial-8-piece-tablebase-available/1ptPBDpC) adds selected eight-piece endings with a white pawn below a black pawn on the same file, even with a gap. Some imbalanced material is excluded. Probe the API before considering a 63 TiB download. Preserve uncertainty about the 50-move rule. A missing table means unknown. Practical game frequencies cannot predict coverage against adversarial play.
* For either source, record board, clock, side, rule assumptions, probe version, result and source. Distinguish trusted tablebase leaves from self-contained proofs. Never use ordinary WDL to decide a custom objective like avoiding checks.
* [Matetrack](https://github.com/vondele/matetrack) supplies 6,554 mate problems and a classic 280 suite. [matetb](https://github.com/robertnurnberg/matetb) builds specialized databases. Use them to test tactical search. Restricting attacking choices can establish an upper bound on mate length if every defense is covered. Shortest mate needs the complementary lower bound.
* [Fortress benchmark](https://www.safesystem2.org/chess-fortresses-a-benchmark-for-neural-network-probabilistic-reasoning) and [Martan EPD positions](https://github.com/ChrisWhittington/Chess-EPDs/blob/master/Fortresses%20-%20Peter%20Martan.epd) give external candidates for testing entry. Treat suggested moves as hypotheses and verify the resulting defense.

## Proof infrastructure before distributed search

[Checkers Is Solved](https://doi.org/10.1126/science.1144079) is a precedent for coordinating opening proof obligations, search workers and solved endings. [Gardner's minichess](https://arxiv.org/abs/1307.7118) illustrates two drawing strategies on a smaller board. [Sayle's Los Alamos result](https://doi.org/10.3233/ICG-240247) starts from a particular handicap opening. None transfers an outcome or a compute estimate to ordinary chess.

Use one independent edge checker with different objective and terminal rules. [Penumbra's format](https://github.com/srikantlose/Penumbra/blob/master/docs/CERTIFICATE_FORMAT.md) describes complete opponent coverage. The [0.1.0 verifier documentation](https://docs.rs/crate/penumbra-verify/0.1.0) describes line replay. Require an explicit branching test before relying on a release.

1. Replay [quiet](quiet/) with all defenses. Delete a nonprincipal opponent edge while retaining a legal mating line and refreshing any integrity metadata. The checker must reject it.
2. Replay [perpetual](perpetual/) with its extra check and no-mate obligations. Permit a closed cycle there and reject it as evidence of forced mate. Remove an escape from the graph to test incomplete coverage.
3. Replay [fortress](fortress/) symbolically. Compare with explicit legal move enumeration on small instances. Include a deliberately opened file with a witnessed breach and reject the unchanged invariant.
4. Benchmark unique verified states, total edges, bytes, peak memory, search time and independent replay time on identical roots. Share solved subgraphs by complete state and objective, including remaining budgets where relevant. Use engine scores for scheduling only. Distribute work after measuring the reduction in repeated search.

The priority is to increase the number of opening branches with independently verified nonloss continuations. A larger geometric count, a deeper first-check bound, or a long engine draw does not establish that increase.
