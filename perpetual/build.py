"""Turn solver output into a position-indexed policy. The verifier checks closure."""
import chess
import json
import subprocess
import sys
from pathlib import Path
from verify import key


def generate(exe):
    policy = {}
    roots = set()
    for line in Path('histories.txt').read_text().splitlines():
        b = chess.Board()
        for move in line.split():
            b.push_uci(move)
        if key(b) in roots:
            continue
        roots.add(key(b))
        data = subprocess.check_output([exe], input=line, text=True)
        for row in data.splitlines():
            squares, rights, ep, move = row.split()
            z = chess.Board(None)
            z.turn = chess.BLACK
            for i, sym in enumerate(squares):
                if sym != '.':
                    z.set_piece_at(i, chess.Piece.from_symbol(sym))
            for j, sq in enumerate([0, 7, 56, 63]):
                if int(rights) & (1 << j):
                    z.castling_rights |= 1 << sq
            z.ep_square = None if ep == '-1' else int(ep)
            policy[key(z)] = move
    # A policy shared by several roots can drop states made redundant by merging.
    out = {}
    todo = list(roots)
    while todo:
        k = todo.pop()
        if k in out:
            continue
        out[k] = policy[k]
        b = chess.Board(k + " 0 1")
        b.push_uci(out[k])
        for r in list(b.legal_moves):
            b.push(r)
            todo.append(key(b))
            b.pop()
    return out


if __name__ == '__main__':
    print(json.dumps(generate(sys.argv[1]), sort_keys=True, indent=2))
