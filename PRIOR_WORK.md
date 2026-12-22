# Prior work and claim audit

Reviewed 22 December 2026 against [92c6a87](https://github.com/SCeevee-6/chess/tree/92c6a87c49d4f551952f54fac3dcbede1618a4ae). Treat this as a search of accessible sources. An unmatched result has no priority claim.

## Single-check chess

The first player to give check wins. The game ends on that check, so a strategy need not survive a reply.

* [Martin Gardner, Scientific American, April 1969](https://www.wkbpic.com/wkbx/SA/1969/1969-04-01.pdf#page=126) traces Frank Hopkins's variant to the June 1916 British Chess Magazine and recounts Frank Marshall's knight win. The historical report gives no move count. Gardner credits William H. Mills with a five-move knight strategy. The 1916 account is cited here through Gardner.
* Gardner, *The Colossal Book of Short Puzzles and Problems*, [problem 12.14](https://rexresearch1.com/GardnerMath/ColossalBookShortPuzzlesProblemsGardner.pdf#page=369) and [solution, printed p. 361](https://rexresearch1.com/GardnerMath/ColossalBookShortPuzzlesProblemsGardner.pdf#page=382), gives all four starts in descriptive notation. N-QB3, N-QR3, P-K3 and P-K4 translate to Nc3, Na3, e3 and e4. Gardner dates Mills's Na3 finding to 1969 and credits Mills and Soules for the pawn alternatives.
* A [February 2021 engine report](https://chess.stackexchange.com/questions/33946/what-is-the-solution-to-single-check-chess) gives the four starts and claims the others lose. A [contemporary Onecheck.exe discussion](https://www.chess.com/forum/view/chess-variants/competitive-one-check-chess) includes 1.e3 e6 2.Qh5 and 1.e3 Nf6 2.Na3. [Hauke Reddmann, September 2024](https://chess.stackexchange.com/questions/46205/variant-1st-check-wins) reports the same four with Popeye.
* A [December 2023 solution and comment thread](https://puzzling.stackexchange.com/questions/123471/a-check-is-a-win) gives a knight line and explicitly asks the separate question of how soon Black can force check when White checks are allowed.

**Disposition.** Treat the five-move value and four starts as established prior reports. The [race replay](budget/check_race.py) supplies independently checkable strategies and deadline exclusions. Its negative result for the other 16 starts only rules out White forcing the first check by move five. A slower win is compatible with such a refutation.

## Related questions with different objectives

| Repository claim | Comparison |
| --- | --- |
| [Three second moves suffice and are necessary after 1.e3](budget/#a-minimal-second-move-repertoire-after-1e3) | Individual continuations were published by 2021. No matching minimum repertoire proof located. |
| [Joint deadlines](budget/#combining-attack-and-defense) | Play continues after White checks. No matching proof of the unique 1.e3 solution through turn five and impossibility through turn six located. |
| [Black's own check](budget/#blacks-first-check) | The asymmetric question predates this project. No matching 20-opening table or defense through Black's eighth turn located. Nine is a lower bound. |
| [Non-check allowance](budget/#a-common-first-reply-for-black) | No match located for 1...a5 against every opening with a cap of one White check and no mate before White's seventh non-check. Two-check chess normally gives both sides an independent winning objective. |
| [Opening survival](opening/) | [TalkChess, April 2015](https://talkchess.com/viewtopic.php?t=56103) discusses precisely this search problem. The author qualifies a 19-ply result because of null-move pruning and reports 11 plies without it. Neither establishes the best known rigorous bound. Do not advertise a depth record. |
| [Perpetual check](perpetual/) | [Gardner, Scientific American, May 1972](https://www.wkbpic.com/wkbx/SA/1972/1972-05-01.pdf#page=114) attributes the shortest construction to Sam Loyd in 1866. [Texas Knights, May–June 2003, p. 6](https://texaschess.org/archive/2003/Texas-Knights-May-June-2003.pdf#page=6) gives the line in algebraic notation. The prefix 1.f4 e5 2.Kf2 Qf6 3.Kg3 occurs in [our list](perpetual/histories.txt). The timing is historical. No matching enumeration of 53 histories and 13 boards located. |
| [Quiet move](quiet/) | No matching six-ply minimum located for cooperative setup followed by one quiet move and adversarial checking continuations. A short helpmate would not prove this. |
| [Pawn walls](fortress/) and [entry](entry/) | Fortress detection has a substantial literature, including [Guid and Bratko, 2012](https://dlib.si/stream/URN%3ANBN%3ASI%3ADOC-YA2YK98W/84c705e8-8d04-4abc-9cee-0371304ea667/PDF). No exact match located for the specific family, its count, or the target-dependent entry obstruction. The count concerns placements, with reachability shown for one example. |

## Starting point for further work

Use the historical one-check result as a regression test. For ordinary chess, the relevant target is a strategy preserving at least a draw against every legal continuation. A bound on checks alone cannot establish this. Study [proof-number search](https://www.sciencedirect.com/science/article/abs/pii/0004370294900043), [transpositions](https://journals.sagepub.com/doi/10.3233/ICG-1994-17203) and [graph history interaction](https://cdn.aaai.org/AAAI/2004/AAAI04-102.pdf) before extending the solver to repetition-dependent outcomes. A board-only cache can conflate different draw rights. Preserve the distinction between full replay and rerunning the same solver.

Search terms included single check, one check wins, presto chess, first check wins, Black-only checks, check avoidance, non-checking moves, shortest perpetual, mate lower bounds, pawn capture, locked walls and fortresses. Searches covered indexed books and periodicals, academic papers, chess-problem discussions, engine forums and public code. Historical attributions use accessible secondary accounts. Unindexed problem columns, private engine runs and non-English archives remain gaps.
