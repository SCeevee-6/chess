"""Reconstruct a small cyclic strategy using only python-chess."""
import json
from pathlib import Path
import chess


def key(b):
    return " ".join(b.fen().split()[:4])


def solve(b, path, remaining):
    pos = key(b)
    if pos in path:
        return {}
    if remaining == 0:
        return None
    for m in list(b.legal_moves):
        if not b.gives_check(m):
            continue
        b.push(m)
        replies = list(b.legal_moves)
        tree = {pos: m.uci()}
        for r in replies:
            b.push(r)
            branch = solve(b, path | {pos}, remaining - 1)
            b.pop()
            if branch is None:
                break
            tree.update(branch)
        else:
            if replies:
                b.pop()
                return tree
        b.pop()
    return None


def build():
    strategy = {}
    for line in Path("histories.txt").read_text().splitlines():
        b = chess.Board()
        for u in line.split():
            b.push_uci(u)
        if key(b) in strategy:
            continue
        for depth in range(1, 15):
            tree = solve(b, set(), depth)
            if tree:
                strategy.update(tree)
                print(line, depth, len(tree), flush=True)
                break
        else:
            raise ValueError(line)
    Path("strategy.json").write_text(json.dumps(strategy, indent=2, sort_keys=True)+"\n")


if __name__ == "__main__":
    build()
