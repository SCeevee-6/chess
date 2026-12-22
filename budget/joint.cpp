// Joint objective. Black succeeds if White misses the move-five deadline
// or if Black checks by the specified turn. The replay checks each branch.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
int deadline;
struct Rejected {
  bool whiteChecked = false;
  Board b;
  int q = -1;
};
int refute[8], strike[8];
int id(Move m) { return 64 * m.a + m.b + ((m.r == m.p ? 0 : m.r) << 12); }
vector<Rejected> stopped;
// Preorder stream of move pairs, checked independently in check_joint.py.
struct Record {
  uint16_t white, black;
};
vector<Record> choices;

bool attackFirst(const Board &b, int q, int prior, bool whiteChecked);
bool defendFirst(const Board &b, int q, bool whiteChecked) {
  Move a[512];
  int n = b.gen(0, a);
  for (int i = 1; i < n; i++)
    if (id(a[i]) == refute[q]) {
      swap(a[0], a[i]);
      break;
    }
  bool legal = false;
  for (int i = 0; i < n; i++) {
    Board z = b.play(0, a[i]);
    if (z.check(0))
      continue;
    legal = true;
    if (!attackFirst(z, q, id(a[i]), whiteChecked || z.check(1))) {
      refute[q] = id(a[i]);
      return false;
    }
  }
  return legal;
}
bool attackFirst(const Board &b, int q, int prior, bool whiteChecked) {
  if (!whiteChecked && deadline - q >= 5) {
    choices.push_back({(uint16_t)prior, 0});
    return true;
  }
  U k = b.side[0] * 123456789123ULL + b.side[1];
  for (U v : b.piece)
    k = (k ^ v) * 0x9e3779b97f4a7c15ULL;
  auto &entry = stopped[k >> 42];
  if (q > 0 && entry.q == q && entry.whiteChecked == whiteChecked &&
      entry.b == b)
    return false;
  Move a[512];
  int n = b.gen(1, a, !q);
  pair<int, int> ord[512];
  int count = 0;
  for (int i = 0; i < n; i++) {
    Board z = b.play(1, a[i]);
    if (z.check(1))
      continue;
    if (z.check(0)) {
      choices.push_back({(uint16_t)prior, (uint16_t)id(a[i])});
      return true;
    }
    if (!q)
      continue;
    int p = a[i].p, t = a[i].b ^ 56;
    int rank = p == Q                 ? 12
               : p == N               ? 6
               : p == B               ? 8
               : p == P && t % 8 == 4 ? 7
                                      : 0;
    if (b.side[0] & bit(a[i].b))
      rank += 10;
    if (p == Q || p == N || p == B)
      rank += t / 8;
    if (id(a[i]) == strike[q])
      rank += 80;
    if (q >= 5 && t == 28 && p == P)
      rank += 200;
    ord[count++] = {-rank, i};
  }
  sort(ord, ord + count);
  for (int j = 0; j < count; j++) {
    int i = ord[j].second;

    size_t mark = choices.size();
    choices.push_back({(uint16_t)prior, (uint16_t)id(a[i])});
    if (defendFirst(b.play(1, a[i]), q - 1, whiteChecked)) {
      strike[q] = id(a[i]);
      return true;
    }
    choices.resize(mark);
  }
  if (q > 0)
    entry = {whiteChecked, b, q};
  return false;
}


// On a failed Black attack, output one White move per legal Black move.
// The verifier enumerates the last Black move itself.
void emitWhite(const Board &b, int q, bool whiteChecked) {
  if (!q)
    return;
  Move a[512];
  int n = b.gen(1, a);
  for (int i = 0; i < n; i++) {
    Board z = b.play(1, a[i]);
    if (z.check(1))
      continue;
    assert(!z.check(0));
    Move r[512];
    int nr = z.gen(0, r);
    bool ok = false;
    for (int j = 0; j < nr; j++) {
      Board y = z.play(0, r[j]);
      if (y.check(0))
        continue;
      bool got = whiteChecked || y.check(1);
      choices.clear();
      if (attackFirst(y, q - 1, id(r[j]), got))
        continue;
      cout << id(a[i]) << " " << id(r[j]) << "\n";
      emitWhite(y, q - 1, got);
      ok = true;
      break;
    }
    if (!ok)
      abort();
  }
}
int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  deadline = atoi(argv[1]);
  if (deadline < 5 || deadline > 6)
    return 2;
  init();
  stopped.resize(1 << 22);
  Board b;
  Move m[512];
  int n = b.gen(0, m);
  for (int i = 0; i < n; i++)
    if (uci(m[i]) == argv[2]) {
      Board start = b.play(0, m[i]);
      bool attack = attackFirst(start, deadline - 1, id(m[i]), false);
      if (deadline == 5 && string(argv[2]) == "e2e3") {
        if (attack)
          return 1;
        emitWhite(start, 4, false);
      } else {
        if (!attack)
          return 1;
        for (auto [w, a] : choices)
          cout << w << " " << a << "\n";
      }
      return 0;
    }
  return 2;
}
