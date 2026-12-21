"""Check closure of an explicit strategy without the C++ search."""
import json
from pathlib import Path
import chess


def key(board):
    # python-chess includes an en passant target only if capture is legal.
    return " ".join(board.fen().split()[:4])


def verify():
    if not __debug__:
        raise RuntimeError("Run with assertions enabled")
    policy = json.loads(Path("strategy.json").read_text())
    histories = Path("histories.txt").read_text().splitlines()
    assert len(set(histories)) == len(histories)
    roots = set()
    for line in histories:
        board = chess.Board()
        assert len(line.split()) == 5
        for move in line.split():
            board.push_uci(move)
        assert board.turn == chess.BLACK and len(board.piece_map()) == 32
        roots.add(key(board))
    seen = set()
    pending = list(roots)
    edges = branches = 0
    while pending:
        pos = pending.pop()
        if pos in seen:
            continue
        seen.add(pos)
        b = chess.Board(pos + " 0 1")
        assert b.is_valid() and b.turn == chess.BLACK
        b.push_uci(policy[pos])
        assert b.is_check()
        replies = list(b.legal_moves)
        assert replies
        edges += len(replies)
        branches += len(replies) > 1
        for reply in replies:
            b.push(reply)
            pending.append(key(b))
            b.pop()
    assert seen == set(policy)
    print(len(histories), "histories,", len(roots), "distinct roots,",
          len(seen), "strategy states,", edges, "reply edges,",
          branches, "states with multiple replies")


if __name__ == "__main__":
    verify()
