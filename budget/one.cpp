// Can White force mate or two checks while spending at most six non-checks?
// Return true on either objective. A false result certifies Black's defense.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Rejected {
  Board b;
  int q = -1, need = 0;
};
int refute[10][3], strike[10][3];
int id(Move m) { return 64 * m.a + m.b + ((m.r == m.p ? 0 : m.r) << 12); }
vector<Rejected> stopped;
U seenNodes;
bool tryWhite(const Board &b, int q, int need);
bool allBlack(const Board &b, int q, int need) {
  Move a[512];
  int n = b.gen(1, a);
  for (int i = 1; i < n; i++)
    if (id(a[i]) == refute[q][need]) {
      swap(a[0], a[i]);
      break;
    }
  bool legal = false;
  for (int i = 0; i < n; i++) {
    Board z = b.play(1, a[i]);
    if (z.check(1))
      continue;
    legal = true;
    if (!tryWhite(z, q, need)) {
      refute[q][need] = id(a[i]);
      return false;
    }
  }
  return legal || b.check(1);
}
bool tryWhite(const Board &b, int q, int need) {
  seenNodes++;
  U k = b.side[0] * 123456789123ULL + b.side[1];
  for (U v : b.piece)
    k = (k ^ v) * 0x9e3779b97f4a7c15ULL;
  auto &entry = stopped[k >> 42];
  if (q > 0 && entry.q >= q && entry.need == need && entry.b == b)
    return false;
  Move a[512];
#ifdef FULL_MOVES
  int n = b.gen(0, a);
#else
  int n = b.gen(0, a, !q);
#endif
  pair<int, int> ord[512];
  int count = 0;
  for (int i = 0; i < n; i++) {
    Board z = b.play(0, a[i]);
    if (z.check(0))
      continue;
    bool check = z.check(1);
    if (check && need == 1) {
      return true;
    }
    if (!check && !q)
      continue;
    int p = a[i].p, t = a[i].b;
    int rank = p == Q                 ? 12
               : p == N               ? 6
               : p == B               ? 8
               : p == P && t % 8 == 4 ? 7
                                      : 0;
    if (b.side[1] & bit(t))
      rank += 10;
    if (p == Q || p == N || p == B)
      rank += t / 8;
    if (id(a[i]) == strike[q][need])
      rank += 80;
    if (check)
      rank += 110;
    ord[count++] = {-rank, i};
  }
  sort(ord, ord + count);
  for (int j = 0; j < count; j++) {
    int i = ord[j].second;
    Board z = b.play(0, a[i]);
    bool check = z.check(1);
    if (allBlack(z, q - !check, need - check)) {
      strike[q][need] = id(a[i]);
      return true;
    }
  }
  if (q > 0)
    entry = {b, q, need};
  return false;
}
#ifndef ONE_LIBRARY
int main(int argc, char **argv) {
  if (argc > 2)
    return 2;
  bool handled = false;
  init();
  stopped.resize(1 << 22);
  Board root;
  Move w[512];
  int n = root.gen(0, w);
  assert(n == 20);
  for (int i = 0; i < n; i++) {
    if (argc == 2 && uci(w[i]) != argv[1])
      continue;
    handled = true;
    Board b = root.play(0, w[i]);
    assert(!b.check(0) && !b.check(1));
    Move a[512];
    int m = b.gen(1, a);
    bool safe = false;
    U start = seenNodes;
    for (int j = 0; j < m; j++) {
      Board z = b.play(1, a[j]);
      if (z.check(1))
        continue;
      if (!tryWhite(z, 5, 2)) {
        cout << uci(w[i]) << " " << uci(a[j]) << " " << seenNodes - start
             << endl;
        safe = true;
        break;
      }
    }
    if (!safe)
      return 1;
  }
  if (!handled)
    return 2;
  if (argc == 1)
    cout << "White held to one check without mate, calls " << seenNodes << endl;
}
#endif
