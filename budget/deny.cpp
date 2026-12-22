// Preserve a position without a check by the designated attacker.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Proof {
  Board b;
  int q = -1;
  bool ok;
};
vector<Proof> table;
int preferred[10]{}, threat[10]{};
U visited[10], reuses[10];
int code(Move m) { return m.a * 64 + m.b; }

bool stopAllChecks(const Board &, int, int);
bool chooseDefense(const Board &b, int c, int q) {
  Move m[512];
  int n = b.gen(c, m);
  for (int i = 1; i < n; i++)
    if (code(m[i]) == preferred[q]) {
      swap(m[i], m[0]);
      break;
    }
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (z.check(c))
      continue;
    if (stopAllChecks(z, !c, q)) {
      preferred[q] = code(m[i]);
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
  if (q && e.q == q && e.b == b) {
    reuses[q]++;
    return e.ok;
  }
  visited[q]++;
  Move m[512];
  // On the final Black move only checks matter.
  int n = b.gen(c, m, !q);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (z.check(!c) && !z.check(c))
      return false;
  }
  if (q) {
    // Move ordering only. A positive answer covers every legal move.
    pair<int, int> ord[512];
    for (int i = 0; i < n; i++) {
      int p = m[i].p, t = m[i].b ^ 56;
      int rank = p == Q                 ? 12
                 : p == N               ? 6
                 : p == B               ? 8
                 : p == P && t % 8 == 4 ? 7
                                        : 0;
      if (b.side[0] & bit(m[i].b))
        rank += 10;
      if (p == Q || p == N || p == B)
        rank += t / 8;
      if (code(m[i]) == threat[q])
        rank += 80;
      if (q >= 5 && t == 28 && p == P)
        rank += 200;
      ord[i] = {-rank, i};
    }
    sort(ord, ord + n);
    for (int j = 0; j < n; j++) {
      int i = ord[j].second;

      Board z = b.play(c, m[i]);
      if (z.check(c))
        continue;
      if (!chooseDefense(z, !c, q - 1)) {
        threat[q] = code(m[i]);
        e = {b, q, false};
        return false;
      }
    }
  }
  if (q)
    e = {b, q, true};
  return true;
}

#ifndef DENY_LIBRARY
int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  init();
  Board b;
  Move a[512];
  int n = b.gen(0, a), i = 0;
  while (i < n && uci(a[i]) != argv[1])
    i++;
  if (i == n)
    return 2;
  table.resize(1 << 22);
  int d = atoi(argv[2]);
  if (d < 1 || d > 7)
    return 2;
  if (!stopAllChecks(b.play(0, a[i]), 1, d - 1))
    return 1;
  cout << argv[1] << " no Black check through move " << d << endl;
  for (int j = d - 1; j >= 0; j--)
    cout << j << " " << visited[j] << " " << reuses[j] << "\n";
}
#endif
