// Small test positions for the one-check defense.
#define ONE_LIBRARY
#include "one.cpp"

Board position(initializer_list<string> line) {
  Board b;
  int c = 0;
  for (const auto &u : line) {
    Move a[512];
    int n = b.gen(c, a), i = 0;
    while (i < n && uci(a[i]) != u)
      i++;
    assert(i < n);
    b = b.play(c, a[i]);
    assert(!b.check(c));
    c = !c;
  }
  return b;
}

int main() {
  init();
  stopped.resize(1 << 22);
  // The first white check can mate, so it breaks even the two-check test.
  Board mate = position({"e2e4", "f7f6", "b1c3", "g7g5"});
  assert(tryWhite(mate, 0, 2));
  assert(allBlack(position({"e2e4", "f7f6", "b1c3", "g7g5", "d1h5"}), 0, 1));

  // Immediate check is insufficient, but an allowance of one non-check
  // makes 4.Qh5 available. Test both cache directions as well.
  Board quiet = position({"e2e3", "e7e5", "f1c4", "e8e7", "f2f4", "e7f6"});
  assert(!tryWhite(quiet, 0, 2));
  assert(tryWhite(quiet, 0, 1));
  assert(tryWhite(quiet, 1, 2));
  assert(!tryWhite(Board(), 1, 1));
  assert(!tryWhite(Board(), 0, 1));
  cout << "Two-check controls passed\n";
}
