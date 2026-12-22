// Handle the exceptional reply 1...e6 by fixing 2.Qf3 and splitting on Black's
// next turn.
#define DENY_LIBRARY
#include "deny.cpp"
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  init();
  table.resize(1 << 22);
  Board b;
  int c = 0;
  for (string u : {"e2e3", "e7e6", "d1f3"}) {
    Move a[512];
    int n = b.gen(c, a), i = 0;
    while (i < n && uci(a[i]) != u)
      i++;
    assert(i < n);
    b = b.play(c, a[i]);
    assert(!b.check(c));
    c = !c;
  }
  Move m[512];
  int n = b.gen(1, m);
  for (int i = 0; i < n; i++)
    if (uci(m[i]) == argv[1]) {
      Board z = b.play(1, m[i]);
      assert(!z.check(1));
      // White needs one reply that avoids checks on Black moves three through
      // eight.
      bool ok = !z.check(0) && chooseDefense(z, 0, 5);
      cout << (ok ? "defend " : "failed ") << argv[1] << " " << visited[0]
           << endl;
      return !ok;
    }
  return 2;
}
