#define CONTROL
#include "limit.cpp"
int main() {
  init();
  table.resize(1 << bits);
  // White can give a check from here, but Black has a reply.
  Board b;
  auto advance = [&](int c, string u) {
    Move m[512];
    int n = b.gen(c, m);
    for (int i = 0; i < n; i++)
      if (uci(m[i]) == u) {
        b = b.play(c, m[i]);
        assert(!b.check(c));
        return;
      }
    abort();
  };
  advance(0, "e2e3");
  advance(1, "e7e5");
  advance(0, "f1c4");
  advance(1, "e8e7");
  advance(0, "f2f4");
  advance(1, "e7f6");
  assert(attackTurn(b, 0, 0, 1) == 1);
  // A proof allowing one check cannot license a zero-check bound.
  assert(attackTurn(b, 0, 0, 0) == fail);
  assert(attackTurn(b, 0, 0, 2) == 1);
  fill(table.begin(), table.end(), Proof{});
  b = Board();
  advance(0, "f2f3");
  advance(1, "e7e5");
  advance(0, "g2g4");
  assert(attackTurn(b, 1, 0, 8) == fail);
  advance(1, "d8h4");
  assert(defendTurn(b, 0, 0, 7) == fail);
  cout << "Controls passed\n";
}
