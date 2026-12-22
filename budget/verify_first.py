"""Verify one strategy without access to the C++ engine."""
import sys
from collections import Counter
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

attacker = {"white": chess.WHITE, "black": chess.BLACK}[sys.argv[1]]
moves = 4 if attacker == chess.WHITE else 5
b = chess.Board()
leaves = Counter()
rows = 0
choices = {}
for line in sys.stdin:
    p, u = line.split()
    assert p not in choices
    choices[p] = u


def visit(path, left):
    global rows
    acting = b.turn == attacker
    if acting and left == 1:
        legal = list(b.legal_moves)
        assert legal and not any(b.gives_check(m) for m in legal), path
        leaves[len(b.move_stack)+1] += len(legal)
        return
    if not acting:
        u = choices.pop(path or "-")
        rows += 1
        options = [b.parse_uci(u)]
        assert b.is_legal(options[0])
    else:
        options = list(b.legal_moves)
        assert options, path
    for m in options:
        b.push(m)
        assert not (acting and b.is_check())
        assert left > acting
        visit(path + m.uci(), left - acting)
        b.pop()


visit("", moves)
assert not choices
print(sys.argv[1], "prevent", moves, "choices", rows,
      "leaves by ply", sorted(leaves.items()))
