// Produce a forcing mate tree for the six-ply witness.
// The verifier replays every edge from the initial position.
#define main opening_main
#include "../opening/survival.cpp"
#undef main

vector<pair<string, string>> policy;

bool win(const Board &b, int remaining, string &path) {
  if (!remaining)
    return false;
  Move a[512];
  int n = b.gen(0, a, true);
  for (int i = 0; i < n; i++) {
    Board z = b.play(0, a[i]);
    if (z.check(0) || !z.check(1))
      continue;
    size_t before = policy.size();
    policy.push_back({path, uci(a[i])});
    Move r[512];
    int k = z.gen(1, r);
    bool ok = true;
    for (int j = 0; j < k; j++) {
      Board w = z.play(1, r[j]);
      if (w.check(1))
        continue;
      size_t len = path.size();
      path += uci(a[i]) + uci(r[j]);
      ok = win(w, remaining - 1, path);
      path.resize(len);
      if (!ok)
        break;
    }
    if (ok)
      return true;
    policy.resize(before);
  }
  return false;
}

int main() {
  init();
  Board b;
  int c = 0;
  for (string s : {"e2e3", "e7e5", "f1c4", "e8e7", "f2f4", "e7f6", "d1h5"}) {
    Move a[512];
    int n = b.gen(c, a), i = 0;
    while (i < n && uci(a[i]) != s)
      i++;
    if (i == n)
      return 2;
    b = b.play(c, a[i]);
    if (b.check(c))
      return 2;
    c = !c;
  }
  Move r[512];
  int n = b.gen(1, r);
  for (int j = 0; j < n; j++) {
    Board w = b.play(1, r[j]);
    if (w.check(1))
      continue;
    string path = uci(r[j]);
    int h = 1;
    while (h <= 7 && !win(w, h, path))
      h++;
    if (h > 7)
      return 1;
    cerr << path << " " << h << "\n";
  }
  for (auto &[path, move] : policy)
    cout << path << " " << move << "\n";
}
