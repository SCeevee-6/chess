"""Verify the top two plies after 1.e3, then replay each defense with C++."""
import concurrent.futures
import os
from pathlib import Path
import subprocess
import sys
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")

b = chess.Board()
b.push_san("e3")
expected = {m.uci() for m in b.legal_moves}
assert len(expected) == 20
rows = {}
for line in Path("eighth.txt").read_text().splitlines():
    reply, second, leaves = line.split()
    assert reply in expected and reply not in rows
    b.push_uci(reply)
    assert not b.is_check()
    b.push_uci(second)
    b.pop()
    b.pop()
    assert int(leaves) > 0
    rows[reply] = line

assert set(rows) == expected - {"e7e6"}


def replay(reply):
    result = subprocess.run([sys.argv[1], reply], capture_output=True, text=True, check=True)
    if result.stdout.strip() != rows[reply]:
        raise ValueError((reply, result.stdout, rows[reply]))
    print("verified", rows[reply], flush=True)


if sys.argv[1] == "--list":
    print("Legal first replies and second moves verified. Deeper subtrees not replayed.")
else:
    with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get("JOBS", 2))) as pool:
        list(pool.map(replay, sorted(rows)))
