"""Independent replay of the winning strategy and the final seven exclusions."""
from collections import Counter
from functools import lru_cache
from pathlib import Path
from sys import argv
import chess
import chess.pgn

if not __debug__:
    raise RuntimeError("Run with assertions enabled")

SETUP = "e3 e5 Bc4 Ke7 f4 Kf6".split()


def key(b):
    # Ignore clocks as in the extended checking game.
    return " ".join(b.fen().split()[:4])


@lru_cache(None)
def escape(pos, h, require_mate=False):
    """Stop a checking run. In mate mode, surviving all h checks is enough."""
    if h == 0:
        return require_mate
    b = chess.Board(pos + " 0 1")
    for check in b.legal_moves:
        if not b.gives_check(check):
            continue
        b.push(check)
        for reply in b.legal_moves:
            b.push(reply)
            succeeds = escape(key(b), h - 1, require_mate)
            b.pop()
            if succeeds:
                break
        else:
            # Includes immediate checkmate.
            return False
        b.pop()
    return True


def exclusions():
    lines = Path("survivors.txt").read_text().splitlines()
    assert len(set(lines)) == len(lines) == 7
    positions = set()
    for line in lines:
        b = chess.Board()
        assert len(line.split()) == 6
        for u in line.split():
            m = b.parse_uci(u)
            quiet = not b.is_capture(m) and not b.gives_check(m) and not m.promotion
            b.push(m)
        assert quiet and b.turn == chess.WHITE
        positions.add(key(b))
        # The three distinct boards have the white king on e3 or f3.
        assert b.king(chess.WHITE) in [chess.E3, chess.F3]
        b.push_uci("f2f3" if b.king(chess.WHITE) == chess.E3 else "d2d3")
        assert escape(key(b), 7)
    assert len(positions) == 3
    print("Seven histories, three boards, all fail by check seven")


def witness():
    b = chess.Board()
    game = chess.pgn.Game()
    game.headers.update(Event="Quiet move followed by checks", White="Certified strategy",
                        Black="All legal replies after 4.Qh5", Result="1-0")
    node = game
    for san in SETUP:
        node = node.add_variation(b.push_san(san))

    # The only immediate check gives Black a way out.
    assert [b.san(m) for m in b.legal_moves if b.gives_check(m)] == ["fxe5+"]
    b.push_san("fxe5+")
    b.push_san("Ke7")
    assert not any(b.gives_check(m) for m in b.legal_moves)
    b.pop()
    b.pop()

    q = b.parse_san("Qh5")
    assert not b.is_capture(q) and not b.gives_check(q)
    b.push(q)
    node = node.add_variation(q)
    b.push_san("d5")
    assert escape(key(b), 6, require_mate=True)
    b.pop()
    choices = {}
    for line in Path("mate.txt").read_text().splitlines():
        path, u = line.split()
        assert path not in choices
        choices[path] = u
    size = len(choices)
    mates = Counter()

    def visit(node, path, h):
        assert not b.is_game_over(claim_draw=True)
        if b.turn == chess.WHITE:
            m = b.parse_uci(choices.pop(path))
            assert b.gives_check(m) and h < 7
            b.push(m)
            child = node.add_variation(m)
            if b.is_checkmate():
                mates[h+1] += 1
                length = h+1
            else:
                length = visit(child, path+m.uci(), h+1)
            b.pop()
            return length
        # Put the longest line first in the exported PGN.
        length = 0
        for m in list(b.legal_moves):
            b.push(m)
            child = node.add_variation(m)
            k = visit(child, path+m.uci(), h)
            if k > length:
                node.promote_to_main(child)
                length = k
            b.pop()
        return length

    assert visit(node, "", 0) == 7
    assert not choices and len(node.variations) == 25
    print(size, "choices, 25 initial replies, mate leaves by number of checks",
          sorted(mates.items()))
    pgn = game.accept(chess.pgn.StringExporter(columns=78))
    if "--export" in argv:
        Path("witness.pgn").write_text(pgn+"\n\n")
    else:
        assert Path("witness.pgn").read_text().strip() == pgn.strip()


if __name__ == "__main__":
    witness()
    exclusions()
