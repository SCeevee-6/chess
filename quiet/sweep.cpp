#define main opening_main
#include "../opening/survival.cpp"
#undef main
#include <omp.h>

// Necessary finite test. A checkmate counts as success even on the first check.
// A non-mate requires every legal reply to leave the remaining checks forcible.
bool force(const Board &b, int c, int h) {
  if (!h)
    return true;
  Move a[512];
  int n = b.gen(c, a, true);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, a[i]);
    if (!z.check(!c) || z.check(c))
      continue;
    if (h == 1)
      return true;
    Move r[512];
    int k = z.gen(!c, r);
    bool ok = true;
    for (int j = 0; j < k; j++) {
      Board w = z.play(!c, r[j]);
      if (w.check(!c))
        continue;
      if (!force(w, c, h - 1)) {
        ok = false;
        break;
      }
    }
    if (ok)
      return true;
  }
  return false;
}
int test(const Board &z, int c, int limit) {
  Move a[512];
  int n = z.gen(!c, a);
  // Keep the minimum horizon over replies, then stop testing longer horizons.
  int h = limit;
  bool any = false;
  for (int i = 0; i < n; i++) {
    Board w = z.play(!c, a[i]);
    if (w.check(!c))
      continue;
    any = true;
    for (int d = 1; d <= h; d++) {
      if (!force(w, c, d)) {
        if (d == 1)
          return 0;
        h = d - 1;
        break;
      }
    }
  }
  return any ? h : 0;
}
struct Batch {
  Move prefix[8];
  U counts[10]{};
  vector<string> hits;
  void search(const Board &b, int ply, int target, int limit, int start) {
    int c = ply % 2;
    Move m[512];
    int n = b.gen(c, m);
    for (int i = 0; i < n; i++) {
      if (!ply && i != start)
        continue;
      Board z = b.play(c, m[i]);
      if (z.check(c))
        continue;
      prefix[ply] = m[i];
      if (ply < target) {
        search(z, ply + 1, target, limit, start);
        continue;
      }
      if (z.check(!c) || b.side[!c] != z.side[!c])
        continue;
      int h = test(z, c, limit);
      for (int j = 0; j <= h; j++)
        counts[j]++;
      if (h == limit) {
        string line = uci(prefix[0]);
        for (int j = 1; j <= ply; j++)
          line += " " + uci(prefix[j]);
        hits.push_back(line);
      }
    }
  }
};
int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  int d = atoi(argv[1]), h = atoi(argv[2]);
  if (d < 0 || d > 5 || h < 1 || h > 9)
    return 2;
  init();
  Board b;
  Move moves[512];
  int n = b.gen(0, moves);
  assert(n == 20);
  vector<Batch> parts(n);
#pragma omp parallel for schedule(dynamic)
  for (int i = 0; i < n; i++) {
    parts[i].search(b, 0, d, h, i);
  }
  for (auto &p : parts)
    for (auto &s : p.hits)
      cout << s << "\n";
  cerr << d;
  for (int j = 0; j <= h; j++) {
    U t = 0;
    for (auto &p : parts)
      t += p.counts[j];
    cerr << " " << t;
  }
  cerr << endl;
}
