"""Verify the opening coverage after 1.e3, then replay the subtrees with C++."""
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

# Split 1...e6 one level further to keep the workers independent.
assert set(rows) == expected - {"e7e6"}
b.push_uci("e7e6")
assert not b.is_check()
b.push_uci("d1f3")
seconds = {m.uci() for m in b.legal_moves}
assert len(seconds) == 30
qf3 = {}
for line in Path("qf3.txt").read_text().splitlines():
    status, move, leaves = line.split()
    assert status == "defend" and move in seconds and move not in qf3
    b.push_uci(move)
    assert not b.is_check()
    b.pop()
    assert int(leaves) > 0
    qf3[move] = line
assert set(qf3) == seconds


def replay(task):
    executable, move, expected_line = task
    result = subprocess.run([executable, move], capture_output=True, text=True, check=True)
    if result.stdout.strip() != expected_line:
        raise ValueError((move, result.stdout, expected_line))
    print("verified", expected_line, flush=True)


if sys.argv[1] == "--list":
    print("All 20 replies and 30 continuations after 2.Qf3 covered. Deeper subtrees not replayed.")
else:
    tasks = [(sys.argv[1], m, line) for m, line in rows.items()]
    tasks += [(sys.argv[2], m, line) for m, line in qf3.items()]
    tasks.sort(key=lambda t: int(t[2].split()[-1]), reverse=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.environ.get("JOBS", 2))) as pool:
        list(pool.map(replay, tasks))
