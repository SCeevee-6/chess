"""Replay the four winning openings or the complementary defenses."""
from collections import Counter
import sys
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

force = {"force": True, "refute": False}[sys.argv[1]]
winning = {"e2e3", "e2e4", "b1a3", "b1c3"}
# These disjoint sets need only be necessary, not sufficient.
required = {
    "e7e6": {"d1h5"},
    "g7g6": {"f1b5", "d1f3", "d1g4"},
    "g8f6": {"b1a3", "b1c3"},
}
assert len(set.union(*required.values())) == sum(map(len, required.values()))
choices = {}
for line in sys.stdin:
    h, u = line.split()
    assert h not in choices
    choices[h] = u
b = chess.Board()
leaves = Counter()


def visit(h):
    # White aims to give the game's first check by White's fifth move.
    ply = len(b.move_stack)
    assert ply < 9
    if b.turn == force:
        move = b.parse_uci(choices.pop(h))
        assert b.is_legal(move)
        if force and ply == 2 and h.startswith("e2e3"):
            queen = {"c7c6", "e7e5", "e7e6", "f7f5", "f7f6", "g7g5", "b8c6"}
            reply = h[4:]
            want = "b1c3" if reply == "g8f6" else "d1h5" if reply in queen else "f1b5"
            assert move.uci() == want
        moves = [move]
    else:
        if force and b.halfmove_clock >= 7:
            assert not b.can_claim_threefold_repetition()
        moves = list(b.legal_moves)
        assert moves
        if ply == 8:
            assert not force and not any(b.gives_check(m) for m in moves)
            leaves[9] += len(moves)
            return
    for m in moves:
        b.push(m)
        if b.is_check():
            assert b.turn != force, h
            leaves[ply + 1] += 1
        else:
            visit(h + m.uci())
        b.pop()


def measure(h):
    before = len(choices)
    visit(h)
    print(h, "choices", before - len(choices), "leaves by ply", sorted(leaves.items()))
    leaves.clear()


starts = {m.uci() for m in b.legal_moves}
assert winning <= starts and len(starts) == 20
for u in sorted(winning if force else starts - winning):
    b.push_uci(u)
    assert not b.is_check()
    measure(u)
    b.pop()

if not force:
    b.push_uci("e2e3")
    for reply, allowed in required.items():
        b.push_uci(reply)
        assert not b.is_check()
        before = len(choices)
        for m in list(b.legal_moves):
            if m.uci() not in allowed:
                b.push(m)
                assert not b.is_check()
                visit("e2e3" + reply + m.uci())
                b.pop()
        print("excluded after", reply, "choices", before - len(choices),
              "leaves by ply", sorted(leaves.items()))
        leaves.clear()
        b.pop()
assert not choices
