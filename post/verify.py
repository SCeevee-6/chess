"""Exhaustive closed strategy graph after a cooperative setup."""
import chess
from pathlib import Path
if not __debug__: raise RuntimeError("Enable assertions")
b=chess.Board()
for i,m in enumerate(Path('setup.txt').read_text().split(),1):
    b.push_san(m)
    assert not b.is_game_over()
    if i==5:
        row=''.join(t.uci() for t in b.move_stack)+'\t'+b.fen()
        assert row in Path('white.tsv').read_text().splitlines()
assert b.pawns.bit_count()==15 and len(b.piece_map())==24
c=b.copy()
for m in Path("mate.txt").read_text().split():
    assert not c.is_game_over()
    c.push_san(m)
assert c.is_checkmate() and c.turn
todo=[b.copy(stack=False)]
seen=set()
edges=0
while todo:
    b=todo.pop()
    key=' '.join(b.fen().split()[:4])
    if key in seen: continue
    seen.add(key)
    moves=list(b.legal_moves)
    assert moves
    if b.turn:
        assert not b.is_check()
        move=chess.Move.from_uci('e1d1' if b.king(True)==chess.E1 else 'd1e1')
        assert move in moves
        moves=[move]
    for m in moves:
        assert not b.is_capture(m) and not b.is_zeroing(m)
        c=b.copy(stack=False)
        c.push(m)
        todo.append(c)
        edges+=1
print(len(seen),'states',edges,'edges')
