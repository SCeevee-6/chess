"""Check Black's alternative policy including the last capture."""
import chess
import sys
from collections import Counter

if not __debug__: raise RuntimeError('Enable assertions')
policy = {}
for line in sys.stdin:
    path, move = line.split()
    assert path not in policy
    policy[path] = chess.Move.from_uci(move)

b = chess.Board()
leaves = Counter()

def visit(path):
    assert b.ply() <= 8 and any(b.legal_moves)
    if b.turn:
        for m in b.legal_moves:
            if b.gives_check(m):
                b.push(m)
                assert not b.is_checkmate(), path
                b.pop()
    if b.pawns.bit_count() < 16:
        leaves[b.ply()] += 1
        return
    moves = list(b.legal_moves) if b.turn else [policy.pop(path)]
    for m in moves:
        assert b.is_legal(m)
        b.push(m)
        visit(path + m.uci())
        b.pop()

visit('')
assert not policy
print('Black replacement', sorted(leaves.items()))
