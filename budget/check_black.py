"""Check a preorder stream of White and Black move pairs against python-chess."""
import sys
from collections import Counter
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

b = chess.Board()
leaves = Counter()
opening = b.parse_uci(sys.argv[1])
deadline = int(sys.argv[2])
assert 1 <= deadline <= 8
source = iter(sys.stdin.buffer)
rows = 0


def decode(value):
    assert 0 <= value < 6 * 4096
    promo, squares = divmod(value, 4096)
    assert promo <= 4
    return chess.Move(squares // 64, squares % 64, promo + 1 if promo else None)


def visit(number):
    global rows
    if b.halfmove_clock >= 7:
        assert not b.can_claim_threefold_repetition()
    replies = {opening} if number == 1 else set(b.legal_moves)
    assert replies
    while replies:
        w, a = map(int, next(source).split())
        rows += 1
        white = decode(w)
        replies.remove(white)
        b.push(white)
        black = decode(a)
        assert b.is_legal(black)
        b.push(black)
        if b.is_check():
            leaves[number] += 1
        else:
            assert number < deadline
            visit(number + 1)
        b.pop()
        b.pop()


visit(1)
assert next(source, None) is None
assert max(leaves) == deadline
print(opening, "choices", rows, "checks by move", sorted(leaves.items()))
