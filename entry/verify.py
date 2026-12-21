"""Verify four strategies with python-chess, without trusting the generator."""
import json
import sys
from collections import Counter
from pathlib import Path
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

# Stored checking positions always retain both queenside pawn banks.
targets = json.loads(Path("../perpetual/strategy.json").read_text())
assert len(targets) == 131
for pos in targets:
    b = chess.Board(pos + " 0 1")
    for sq in [8, 9, 10, 11, 48, 49, 50, 51]:
        assert b.piece_at(sq) == chess.Board().piece_at(sq)
    assert b.piece_at(chess.E7) != chess.Piece(chess.PAWN, chess.BLACK)

strategies = {(player, upper): {} for player in range(2) for upper in range(2)}
for line in sys.stdin:
    p, u, path, move = line.split()
    table = strategies[int(p), int(u)]
    assert path not in table
    table[path] = chess.Move.from_uci(move)


def forced_checks(b, h):
    """Can side to move force h successive checks or mate sooner?"""
    if h == 0:
        return True
    for m in list(b.legal_moves):
        if not b.gives_check(m):
            continue
        b.push(m)
        # No legal reply means checkmate, accepted here.
        works = True
        for r in list(b.legal_moves):
            b.push(r)
            works = forced_checks(b, h-1)
            b.pop()
            if not works:
                break
        b.pop()
        if works:
            return True
    return False


def verify(player, upper, policy):
    b = chess.Board()
    budget = 2 + player + upper
    leaves = Counter()
    escapes = Counter()
    home = [8 + 40 * player + i for i in range(4)]

    def visit(left, path):
        if upper and left < budget:
            assert not all(b.piece_at(sq) == chess.Piece(chess.PAWN, not player)
                           for sq in home)
        if b.pawns.bit_count() < 16 or left == 0:
            assert (b.pawns.bit_count() < 16) == bool(upper), path
            assert any(b.legal_moves), path
            leaves[len(b.move_stack)] += 1
            return
        acting = b.turn == (not player)
        if upper and not acting:
            for h in range(1, 4):
                if not forced_checks(b, h):
                    escapes[h] += 1
                    break
            else:
                raise AssertionError(path)
        if acting == bool(upper):
            if upper and left == 1:
                # Last move must remove a pawn. An en passant capture also counts.
                m = next((m for m in b.generate_legal_captures()
                          if b.piece_type_at(m.to_square) == chess.PAWN
                          or b.is_en_passant(m)), None)
                assert m is not None, path
            else:
                m = policy.pop(path or "-")
                assert b.is_legal(m), (path, m)
            moves = [m]
        else:
            moves = list(b.legal_moves)
            assert moves, path
        for m in moves:
            b.push(m)
            visit(left - acting, path + m.uci())
            b.pop()

    visit(budget, "")
    assert not policy
    if upper:
        print("First failed check horizon and history count", sorted(escapes.items()))
    print(["White", "Black"][player], ["retain", "remove"][upper], budget,
          "moves, leaves by ply", sorted(leaves.items()))


for (p, u), strategy in strategies.items():
    verify(p, u, strategy)
