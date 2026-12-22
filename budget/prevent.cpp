// Preserve a position without a check by the designated attacker.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
bool race = false;
struct Proof {
  Board b;
  int q = -1;
  bool ok;
};
vector<Proof> table;
bool stopAllChecks(const Board &, int, int);
bool chooseDefense(const Board &b, int c, int q, Move &choice) {
  Move m[512];
  int n = b.gen(c, m);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (z.check(c))
      continue;
    if ((race && z.check(!c)) || stopAllChecks(z, !c, q)) {
      choice = m[i];
      return true;
    }
  }
  return false;
}
bool stopAllChecks(const Board &b, int c, int q) {
  U k = b.side[0] * 123456789123ULL + b.side[1];
  for (U v : b.piece)
    k = (k ^ v) * 0x9e3779b97f4a7c15ULL;
  auto &e = table[k >> 42];
  if (e.q == q && e.b == b)
    return e.ok;
  Move m[512];
  int n = b.gen(c, m, !q);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (z.check(!c) && !z.check(c))
      return false;
  }
  if (q) {
    for (int i = 0; i < n; i++) {
      Board z = b.play(c, m[i]);
      if (z.check(c))
        continue;
      Move choice;
      if (!chooseDefense(z, !c, q - 1, choice)) {
        e = {b, q, false};
        return false;
      }
    }
  }
  e = {b, q, true};
  return true;
}
void emit(const Board &b, int c, int q, bool pick, string path) {
  if (pick) {
    Move m;
    if (!chooseDefense(b, c, q, m))
      abort();
    cout << (path.empty() ? "-" : path) << " " << uci(m) << "\n";
    if (!race || !b.play(c, m).check(!c))
      emit(b.play(c, m), !c, q, false, path + uci(m));
  } else if (q) {
    Move m[512];
    int n = b.gen(c, m);
    for (int i = 0; i < n; i++) {
      Board z = b.play(c, m[i]);
      if (z.check(c))
        continue;
      emit(z, !c, q - 1, true, path + uci(m[i]));
    }
  }
}

// Every White first move outside the winning set admits a Black refutation.
void refutations() {
  Board root;
  Move m[512];
  int n = root.gen(0, m);
  for (int i = 0; i < n; i++) {
    string u = uci(m[i]);
    Board b = root.play(0, m[i]);
    if (u != "e2e3" && u != "e2e4" && u != "b1a3" && u != "b1c3")
      emit(b, 1, 3, true, u);
    if (u != "e2e3")
      continue;
    // Disjoint necessary moves on White's second turn.
    const map<string, set<string>> allow{{"e7e6", {"d1h5"}},
                                         {"g7g6", {"f1b5", "d1f3", "d1g4"}},
                                         {"g8f6", {"b1a3", "b1c3"}}};
    Move r[512];
    int nr = b.gen(1, r);
    for (int j = 0; j < nr; j++) {
      string v = uci(r[j]);
      if (!allow.count(v))
        continue;
      Board z = b.play(1, r[j]);
      Move t[512];
      int nt = z.gen(0, t);
      for (int k = 0; k < nt; k++) {
        string w = uci(t[k]);
        if (allow.at(v).count(w))
          continue;
        Board y = z.play(0, t[k]);
        if (y.check(0))
          continue;
        assert(!y.check(1));
        emit(y, 1, 2, true, u + v + w);
      }
    }
  }
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  int c = atoi(argv[1]);
  if (c < 0 || c > 1)
    return 2;
  init();
  table.resize(1 << 22);
  if (string(argv[1]) == "refute") {
    race = true;
    refutations();
    return 0;
  }
  Board b;
  if (!c && !stopAllChecks(b, 0, 3))
    return 1;
  emit(b, 0, 3 + c, c, "");
}
