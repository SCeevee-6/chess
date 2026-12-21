import chess,random,subprocess
random.seed(15374)
p=subprocess.Popen(['./probe'],text=True,stdin=-1,stdout=-1)
count=0
def verify(s):
    global count
    print(s,file=p.stdin,flush=True)
    moves=list(b.legal_moves)
    for expected in (moves,[m for m in moves if b.gives_check(m)]):
        got=p.stdout.readline().split()
        assert sorted(got)==sorted(m.uci() for m in expected),(b.fen(),got,expected)
    count+=1
for game in range(150):
    b=chess.Board()
    verify('reset')
    for i in range(140):
        moves=list(b.legal_moves)
        if not moves:break
        m=random.choice([m for m in moves if b.is_castling(m) or b.is_en_passant(m) or m.promotion] or moves)
        b.push(m)
        verify(m.uci())
p.stdin.close()
assert p.wait()==0
print(count,'positions passed')
