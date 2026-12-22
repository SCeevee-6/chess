// White to give the first check of the game, by move five.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Rejected {
  Board b;
  int q = -1;
};
int refute[8];
int id(Move m) { return 64 * m.a + m.b; }
vector<Rejected> stopped;
vector<pair<string, string>> choices;
bool attackFirst(Board b, int c, int q, string &path);
bool defendFirst(Board b, int c, int q, string &path) {
  Move a[512];
  int n = b.gen(c, a);
  // Try a previous refutation first. Every legal response is still checked.
  for (int i = 1; i < n; i++)
    if (id(a[i]) == refute[q]) {
      swap(a[0], a[i]);
      break;
    }
  bool legal = false;
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, a[i]);
    if (z.check(c))
      continue;
    if (z.check(!c))
      return false;
    legal = true;
    int len = path.size();
    path += uci(a[i]);
    bool ok = attackFirst(z, !c, q, path);
    path.resize(len);
    if (!ok) {
      refute[q] = id(a[i]);
      return false;
    }
  }
  return legal;
}
bool attackFirst(Board b, int c, int q, string &path) {
  U k = b.side[0] * 123456789123ULL + b.side[1];
  for (U v : b.piece)
    k = (k ^ v) * 0x9e3779b97f4a7c15ULL;
  auto &entry = stopped[k >> 44];
  if (q > 0 && entry.q >= q && entry.b == b)
    return false;
  Move a[512];
  int n = b.gen(c, a, !q);
  // After 1.e3 constrain White to the three documented second moves.
  string plan;

  if (path.size() == 8 && path.substr(0, 4) == "e2e3") {
    string reply = path.substr(4);
    const set<string> queen = {"c7c6", "e7e5", "e7e6", "f7f5",
                               "f7f6", "g7g5", "b8c6"};
    plan = reply == "g8f6" ? "b1c3" : queen.count(reply) ? "d1h5" : "f1b5";
  }
  vector<int> ord;
  for (int i = 0; i < n; i++) {
    if (!plan.empty() && uci(a[i]) != plan)
      continue;
    Board z = b.play(c, a[i]);
    if (z.check(c))
      continue;
    if (z.check(!c)) {
      choices.push_back({path, uci(a[i])});
      return true;
    }
    if (!q)
      continue;
    ord.push_back(i);
  }
  for (int i : ord) {
    size_t mark = choices.size(), len = path.size();
    choices.push_back({path, uci(a[i])});
    path += uci(a[i]);
    bool ok = defendFirst(b.play(c, a[i]), !c, q - 1, path);
    path.resize(len);
    if (ok) {
      return true;
    }
    choices.resize(mark);
  }
  if (q > 0)
    entry = {b, q};
  return false;
}

int main() {
  init();

  Board b;
  Move m[512];
  int n = b.gen(0, m);
  for (int i = 0; i < n; i++) {
    string path = uci(m[i]);
    if (path != "e2e3" && path != "e2e4" && path != "b1a3" && path != "b1c3")
      continue;
    fill_n(refute, 8, -1);
    stopped.assign(1 << 20, Rejected{});
    choices.clear();
    if (!defendFirst(b.play(0, m[i]), 1, 3, path))
      return 1;
    for (const auto &[p, u] : choices)
      cout << p << " " << u << "\n";
  }
}
