# A live 24-piece drawing invariant

Replay `python3 verify.py` here with the Python package `chess==2.0.0`. The verifier enumerates 216 wall profiles. The count of 1,392,943,456 includes the turn and counts geometric placements under the conditions below. Reachability from the initial array is proved for one example only.

## Theorem

Choose eight ranks h from 2 through 6, one per file, with adjacent values differing by exactly one. Put White pawns at h and Black pawns at h+1. Call the squares strictly below the white pawn in each file White's region, and those strictly above the black pawn Black's region.

Each side has a king, two rooks and one bishop in its own region. The bishop has the same square color as its own pawns. No piece is attacked by an opposing pawn. Reserve c1 and d1 for the white king and c8 and d8 for the black king. Each king occupies one of its reserved squares and the other is empty. No castling or en passant rights remain.

With either side to move, each player can guarantee at least a draw by alternating their king between the two reserved squares.

## Proof

Fix the shuffling player. Their rooks and bishop never move. Allow the opponent to move their non-pawns anywhere they can legally reach, including onto squares attacked by the shuffling player's pawns.

1. Every pawn is blocked. Adjacent pawn ranks differ by one within each army, so opposing pawns never attack each other. The opponent has no pawn capture because the shuffling player's fixed pieces and both king squares avoid enemy pawn attacks.
2. An opposing rook cannot cross its own pawns. A horizontal step changes height relative to its pawn line by exactly one, and so does a vertical step. A bishop on the color of its pawn line has even relative height. Each diagonal step changes it by zero or two in absolute magnitude. Both pieces would have to land on a friendly pawn before crossing.
3. An opposing king can step diagonally across its own line only onto a pawn of the shuffling player. That pawn is guarded by the adjacent pawn on the king's departure file. The capture is illegal. Thus no opponent can invade, check the shuffling king, or occupy its destination. The same geometry rules out attacks on either back-rank square from across the wall.
4. The shuttle is always legal. Decline every offered capture. The wall and the fixed pieces persist, so the argument repeats until a draw. Apply this strategy separately for either color.

The verifier checks the movement argument on a board containing only the pawns plus one moving piece. Removing the other blockers only increases sliding reach. For each side with F safe squares outside its reserved pair and B of these on its bishop color, the placement factor is 2 B times binomial(F-1, 2). Multiply the two sides and the two turns, then sum over profiles.

## A reachable example

[setup.txt](setup.txt) reaches the position after 25.h5 with Black to move.

```
r1k4r/4b3/1p1p1p1p/pPpPpPpP/P1P1P1P1/3B4/8/R2K3R b - - 0 25
```

The position admits checkmate if the players cooperate. After 25...Ra6 White can break the wall with 26.bxa6. The verifier replays a continuation to 33.Qf7#. This is why the instruction to decline captures matters.

The setup itself requires cooperation. The argument gives no strategy to force entry from the initial array.
