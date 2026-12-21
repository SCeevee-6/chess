"""Check all wall profiles by overapproximating each mobile piece separately."""
from itertools import product
from math import comb
from pathlib import Path
import chess


def profiles():
    for start in range(2, 7):
        for steps in product([-1, 1], repeat=7):
            h = [start]
            for step in steps:
                h.append(h[-1]+step)
            if min(h) >= 2 and max(h) <= 6:
                yield h


def mask(squares):
    return chess.SquareSet(squares)


def side_count(h, side):
    # 1-based ranks. Only pawn blockers are installed. Other pieces
    # may remove destinations but cannot open a new ray.
    b = chess.Board(None)
    for color in chess.COLORS:
        for i, height in enumerate(h):
            b.set_piece_at(chess.square(i, height-int(color)), chess.Piece(chess.PAWN, color))
    own = b.pieces(chess.PAWN, side)
    other = b.pieces(chess.PAWN, not side)
    defended = mask(t for s in other for t in b.attacks(s))
    region = mask(s for s in chess.SQUARES
                  if (chess.square_rank(s) < h[chess.square_file(s)]-1 if side
                      else chess.square_rank(s) > h[chess.square_file(s)]))
    same = mask(s for s in chess.SQUARES
                if (chess.square_file(s)+chess.square_rank(s)-int(not side)-h[0]+1)%2 == 0)
    assert not (own - same) and not own & defended
    assert all(s+(8 if side else -8) in other for s in own)
    for piece in [chess.KING, chess.ROOK, chess.BISHOP]:
        for s in (region & same if piece == chess.BISHOP else region):
            b.set_piece_at(s, chess.Piece(piece, side))
            moves = b.attacks(s) - own
            b.remove_piece_at(s)
            if piece == chess.KING:
                moves -= defended
            assert not (moves - region)
    # Two squares reserved for the shuttling king, one bishop, two identical rooks.
    pair = mask([chess.C1, chess.D1] if side else [chess.C8, chess.D8])
    safe = region - defended
    assert not (pair - safe)
    free = safe - pair
    return 2 * len(free & same) * comb(len(free)-1, 2)


def example():
    b = chess.Board()
    for san in Path('setup.txt').read_text().split():
        assert not b.is_game_over()
        b.push_san(san)
    assert b.fen() == "r1k4r/4b3/1p1p1p1p/pPpPpPpP/P1P1P1P1/3B4/8/R2K3R b - - 0 25"
    print(b.fen())
    for san in "Ra6 bxa6 Kb8 a7+ Kc8 a8=Q+ Kd7 Qb7+ Ke8 Qc8+ Kf7 Qe8+ Kg7 Qf8+ Kh7 Qf7#".split():
        assert not b.is_game_over()
        b.push_san(san)
    assert b.is_checkmate()
    print("Cooperative mate verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    walls = list(profiles())
    total = sum(2*side_count(h, True)*side_count(h, False) for h in walls)
    print(len(walls), "profiles,", total, "geometric placements including turn")
    example()
