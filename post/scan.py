"""Run with the output of entry/policy.cpp on stdin."""
import chess,sys
from collections import Counter

if not __debug__: raise RuntimeError("Enable assertions")
policy = {}
for line in sys.stdin:
    p,u,path,m=line.split()
    if u=='1':
        key=(int(p),path)
        assert key not in policy
        policy[key]=chess.Move.from_uci(m)

for p in (0,1):
    b=chess.Board()
    seen=set()
    hist=Counter()
    mates={}
    with open(['white.tsv','black.tsv'][p],'w') as out:
        def visit(left,path):
            if b.pawns.bit_count()<16:
                hist[b.ply()]+=1
                fen=b.fen()
                key=' '.join(fen.split()[:4])
                if key in seen: return
                seen.add(key)
                print(path,fen,sep='\t',file=out)
                for move in b.legal_moves:
                    if b.gives_check(move):
                        b.push(move)
                        if b.is_checkmate(): mates[path]=move.uci()
                        b.pop()
                return
            acting=b.turn==(not p)
            assert left>0
            if not acting:
                moves=list(b.legal_moves)
            elif left==1:
                moves=[next(m for m in b.generate_legal_captures()
                            if b.is_en_passant(m) or b.piece_type_at(m.to_square)==chess.PAWN)]
            else:
                moves=[policy.pop((p,path or '-'))]
            assert moves
            for m in moves:
                assert b.is_legal(m)
                b.push(m)
                visit(left-acting,path+m.uci())
                b.pop()
        visit(3+p,'')
    print(p,sorted(hist.items()),len(seen),len(mates),list(mates.items())[:3])
assert not policy
