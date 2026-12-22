// Split 1.e3 by Black's first move. Each worker has its own table.
#define DENY_LIBRARY
#include "deny.cpp"

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  init();
  table.resize(1 << 22);
  Board b;
  auto play = [&](int c, const string &u) {
    Move a[512];
    int n = b.gen(c, a);
    for (int i = 0; i < n; i++) {
      if (uci(a[i]) != u)
        continue;
      Board z = b.play(c, a[i]);
      if (z.check(c))
        return false;
      b = z;
      return true;
    }
    return false;
  };
  if (!play(0, "e2e3") || !play(1, argv[1]) || b.check(0))
    return 2;

  Move a[512];
  int n = b.gen(0, a);
  vector<string> order = {"g2g3", "f1e2", "c2c3", "g1e2",
                          "b1c3", "g1f3", "d2d3", "e3e4"};
  for (int i = 0; i < n; i++)
    order.push_back(uci(a[i]));
  set<string> tried;
  for (const string &m : order) {
    if (!tried.insert(m).second)
      continue;
    Board orig = b;
    if (!play(0, m))
      continue;
    // Black has moves 2 through 8. The argument counts turns before the last.
    if (stopAllChecks(b, 1, 6)) {
      cout << argv[1] << " " << m << " " << visited[0] << endl;
      return 0;
    }
    b = orig;
  }
  return 1;
}
