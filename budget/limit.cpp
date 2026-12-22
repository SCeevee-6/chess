// Following a fixed attacker's turns, certify that before the next
// non-check beyond the allowance, mate and long checking runs are impossible.
#define main opening_main
#include "../opening/survival.cpp"
#undef main

constexpr int bits = 23;
struct Proof {
  Board board;
  int allowance = -1, checkBound = -1;
};
vector<Proof> table;
uint64_t work = 0, limit = UINT64_MAX;
uint64_t expanded[16], shared[16];
constexpr int fail = 10000;
int defendTurn(const Board &, int, int, int);

// Return a proved upper bound on the number of checks, or fail.
// Failure (including a search cutoff) is never used to certify a position.
int attackTurn(const Board &b, int c, int q, int t) {
  U key = b.side[0] * 123456789123ULL + b.side[1];
  for (U u : b.piece)
    key = (key ^ u) * 0x9e3779b97f4a7c15ULL;
  Proof &e = table[key >> (64 - bits)];
  // More non-checks for the attacker and fewer checks conceded is stronger.
  if (e.allowance >= q && e.checkBound <= t && e.board == b) {
    shared[q]++;
    return e.checkBound;
  }
  if (++work >= limit)
    return fail;
  expanded[q]++;
  Move a[512];
  int n = b.gen(c, a, q == 0);
  int worst = 0;
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, a[i]);
    int check = z.check(!c);
    if (!check && !q)
      continue;
    if (z.check(c))
      continue;
    if (check && !t)
      return fail;
    int v = defendTurn(z, !c, q - (1 - check), t - check);
    if (v == fail)
      return fail;
    worst = max(worst, v + check);
  }
  e = {b, q, worst};
  return worst;
}

int defendTurn(const Board &b, int c, int q, int t) {
  Move a[512];
  int n = b.gen(c, a);
  bool legal = false;
  int rank[512];
  for (int i = 0; i < n; i++)
    rank[i] = priority(b, c, a[i]);
  for (int i = 0; i < n; i++) {
    int best = i;
    for (int j = i + 1; j < n; j++)
      if (rank[j] > rank[best])
        best = j;
    swap(a[best], a[i]);
    swap(rank[best], rank[i]);
    Board z = b.play(c, a[i]);
    if (z.check(c))
      continue;
    legal = true;
    uint64_t old = limit;
    // Try a different defence when a line becomes too expensive.
    constexpr uint64_t caps[] = {9, 200, 5000, 85000, 2100000};
    if (q < 5)
      limit = min(old, work + caps[q]);
    int v = attackTurn(z, !c, q, t);
    limit = old;
    if (v != fail)
      return v;
    if (work >= limit)
      return fail;
  }
  // Stalemate is safe, checkmate and failed searches are not.
  return !legal && !b.check(c) ? 0 : fail;
}
#ifndef CONTROL
int main(int argc, char **argv) {
  if (argc != 4)
    return 2;
  init();
  Board b;
  int c = atoi(argv[1]), q = atoi(argv[2]), t = atoi(argv[3]);
  if (c < 0 || c > 1 || q < 0 || q > 10 || t < 0 || t > 12)
    return 2;
  table.resize(1 << bits);
  int v = c ? defendTurn(b, 0, q, t) : attackTurn(b, 0, q, t);
  if (v == fail) {
    cerr << "inconclusive\n";
    return 1;
  }
  assert(v <= t);
  cout << "attacker " << (c ? "Black" : "White") << " nonchecks " << q
       << " check bound " << v << endl;
  cout << "remaining expanded reused\n";
  for (int i = q; i >= 0; i--)
    cout << i << " " << expanded[i] << " " << shared[i] << "\n";
}
#endif
