"""Check the simultaneous requirements with an independent legal move generator."""
from collections import Counter
import sys
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

deadline = int(sys.argv[1])
opening = sys.argv[2]
assert deadline in {5, 6}
assert opening in {"e2e3", "e2e4", "b1a3", "b1c3"}
b = chess.Board()
stream = iter(sys.stdin.buffer)
leaves = Counter()
rows = 0


def decode(code):
    promotion, squares = divmod(code, 4096)
    assert 0 <= promotion <= 4
    return chess.Move(squares // 64, squares % 64, promotion + 1 if promotion else None)


def read_pair(moves):
    global rows
    left, right = map(int, next(stream).split())
    rows += 1
    m = decode(left)
    moves.remove(m)
    b.push(m)
    return right


def choice(code):
    assert code
    m = decode(code)
    assert b.is_legal(m)
    b.push(m)


def verify_white(n, checked):
    # Start just before Black move n. White must check by move five
    # and must deny Black any check through Black's fifth move.
    assert b.turn == chess.BLACK
    if not checked and b.halfmove_clock >= 7:
        assert not b.can_claim_threefold_repetition()
    moves = set(b.legal_moves)
    if n == 5:
        assert checked
        assert not any(b.gives_check(m) for m in moves)
        leaves["safe"] += len(moves) or 1
        return
    if not moves:
        assert checked
        leaves["safe"] += 1
    while moves:
        code = read_pair(moves)
        assert not b.is_check()
        choice(code)
        if n == 1 and b.move_stack[1].uci() == "e7e6":
            assert b.peek().uci() == "d1h5"
        verify_white(n + 1, checked or b.is_check())
        b.pop()
        b.pop()


def verify_black(n, checked):
    # Start before White move n. Black must give check by the specified
    # deadline or witness that White's fifth turn passes without a check.
    assert b.turn == chess.WHITE
    if b.halfmove_clock >= 7:
        assert not b.can_claim_threefold_repetition()
    moves = {b.parse_uci(opening)} if n == 1 else set(b.legal_moves)
    assert moves
    while moves:
        code = read_pair(moves)
        now = checked or b.is_check()
        if not code:
            assert n == 5 and not now
            leaves["missed"] += 1
        else:
            choice(code)
            if n == 1:
                expected = "e7e6" if opening.startswith("e") else "b8a6"
                assert b.peek().uci() == expected
            if b.is_check():
                leaves["Black check"] += 1
            else:
                assert n < deadline
                verify_black(n + 1, now)
            b.pop()
        b.pop()


if (deadline, opening) == (5, "e2e3"):
    b.push_uci(opening)
    verify_white(1, False)
else:
    verify_black(1, False)
assert next(stream, None) is None
print(opening, deadline, "pairs", rows, sorted(leaves.items()))
