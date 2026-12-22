"""Turn the 1.e3 strategy into an annotated PGN with all Black replies."""
import sys
import chess
import chess.pgn

game = chess.pgn.Game()
game.headers.update(Event="First check by White's fifth move", White="White strategy",
                    Black="All legal replies", Result="*")
game.comment = "The objective ends at the first check. No game result is asserted."
moves = {}
for line in sys.stdin:
    h, u = line.split()
    if h.startswith("e2e3"):
        assert h not in moves
        moves[h] = u
b = chess.Board()


def walk(node, path):
    if b.is_check():
        assert b.turn == chess.BLACK and b.ply() <= 9
        return
    if b.turn == chess.WHITE:
        options = [b.parse_uci(moves.pop(path))]
    else:
        options = list(b.legal_moves)
    assert options
    for m in options:
        b.push(m)
        walk(node.add_variation(m), path + m.uci())
        b.pop()


first = b.push_san("e3")
walk(game.add_variation(first), "e2e3")
assert not moves
print(game.accept(chess.pgn.StringExporter(columns=90)))
