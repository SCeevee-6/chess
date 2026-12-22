"""Recompute the 1...a5 defense with full White move generation, one opening per process."""
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
import chess

if not __debug__:
    raise RuntimeError("Enable assertions")


def verify(opening):
    b = chess.Board()
    b.push_uci(opening)
    b.push_uci("a7a5")
    result = subprocess.run([sys.argv[1], opening], check=True, capture_output=True, text=True)
    white, black, calls = result.stdout.split()
    assert (white, black) == (opening, "a7a5")
    return int(calls)


openings = sorted(m.uci() for m in chess.Board().legal_moves)
assert len(openings) == 20
with ThreadPoolExecutor(max_workers=int(os.environ.get("JOBS", 2))) as pool:
    print("Verified 1...a5 after all 20 first moves, calls", sum(pool.map(verify, openings)))
