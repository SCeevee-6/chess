// Generate Black's first-check strategy after a single White opening.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Rejected {
  Board b;
  int q = -1;
};
int refute[8], strike[8];
int id(Move m) { return 64 * m.a + m.b + ((m.r == m.p ? 0 : m.r) << 12); }
vector<Rejected> stopped;
// Preorder stream of move pairs, checked independently in check_black.py.
struct Record {
  uint16_t white, black;
};
vector<Record> choices;

bool attackFirst(const Board &b, int q, int prior);
bool defendFirst(const Board &b, int q) {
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
    if (!attackFirst(z, q, id(a[i]))) {
      refute[q] = id(a[i]);
      return false;
    }
  }
  return legal;
}
bool attackFirst(const Board &b, int q, int prior) {
  U k = b.side[0] * 123456789123ULL + b.side[1];
  for (U v : b.piece)
    k = (k ^ v) * 0x9e3779b97f4a7c15ULL;
  auto &entry = stopped[k >> 42];
  if (q > 0 && entry.q >= q && entry.b == b)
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
    if (defendFirst(b.play(1, a[i]), q - 1)) {
      strike[q] = id(a[i]);
      return true;
    }
    choices.resize(mark);
  }
  if (q > 0)
    entry = {b, q};
  return false;
}
int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  int d = atoi(argv[2]);
  if (d < 1 || d > 8)
    return 2;
  init();
  stopped.resize(1 << 22);
  Board b;
  Move m[512];
  int n = b.gen(0, m);
  for (int i = 0; i < n; i++)
    if (uci(m[i]) == argv[1]) {
      if (!attackFirst(b.play(0, m[i]), d - 1, id(m[i])))
        return 1;

      for (auto [w, a] : choices)
        cout << w << " " << a << "\n";
      return 0;
    }
  return 2;
}
