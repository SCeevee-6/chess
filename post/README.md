# First pawn loss and a live 15-pawn defense

Run `bash post/run.sh` with g++ and chess==2.0.0. The scan regenerates white.tsv and black.tsv in this directory. Each row gives one UCI history and its FEN. The first four FEN fields define the key. The original final capture depends on python-chess move order.

| Original removal policy | Histories | Distinct first-loss boards with turn and rights | Boards with mate in one for side to move |
|---|---:|---:|---:|
| White | 366 | 241 | 0 |
| Black | 9,107 | 5,580 | 14 |

## A sharp deadline with an extra condition

White can punish one Black branch by 1.d3 d5 2.e3 Qd6 3.Qg4 Qxh2 4.Qxc8#. This is consistent with the [original objective](../entry/), which ends on pawn loss.

Black can still force the first pawn loss by Black's fourth move while **never offering White mate in one** up to and including the resulting position. The old three-move lower bound still applies. The modified generator records even the last capture. The independent checker enumerates all White moves, tests every legal White check for mate at every White node including leaves, and consumes all choices. Leaf counts at plies 3 through 8 are 5, 180, 46, 5759, 39 and 2940. This test provides no protection against longer forced mates or material loss. It does not recheck the original separate perpetual exclusion.

## A closed defense after 1.c4 Nc6 2.Qa4 a6 3.Qxa6

The verifier checks membership of this history in the White export. The remaining cooperative [setup](setup.txt) reaches the following 24-piece position after 21.h4.

~~~
2b5/3k4/2p1p1p1/PpPpPpPp/1P1P1P1P/8/8/RNB1KBNR b KQ - 0 21
~~~

White guarantees at least a draw by alternating Ke1 and Kd1. Black has all legal choices. Exhaustive closure gives 583 states and 2,048 edges. Every node has a move, White is never checked on turn and no edge captures or moves a pawn. Castling rights are retained in the key until lost. Ignoring early draws is safe here because no continuation can mate White and the automatic move limit eventually applies.

The [cooperative continuation](mate.txt) ends in Black mate by 29...Qxd2#. White offers a knight on e4 to release the d-pawn. Thus even the materially weaker side can mate with help.

This is one-sided nonloss from a materially favorable position. The setup needs cooperation after pawn loss. It proves neither a draw value nor forced entry from the opening. The former 16-pawn count obstruction alone cannot exclude this path.
