// Necessary condition for perpetual checking: the next h checks must
// each leave the opponent a reply, and survive every such reply.
#define main opening_main
#include "../opening/survival.cpp"
#undef main

Move prefix[5];
uint64_t counts[33];

bool can_check(const Board &b, int c, int h) {
  if (h == 0)
    return true;
  Move a[512];
  int n = b.gen(c, a, true);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, a[i]);
    if (!z.check(!c) || z.check(c))
      continue;
    Move r[512];
    int k = z.gen(!c, r);
    bool any = false, ok = true;
    for (int j = 0; j < k; j++) {
      Board w = z.play(!c, r[j]);
      if (w.check(!c))
        continue;
      any = true;
      if (!can_check(w, c, h - 1)) {
        ok = false;
        break;
      }
    }
    if (any && ok)
      return true;
  }
  return false;
}

void visit(const Board &b, int ply, int target, int limit) {
  int c = ply % 2;
  if (ply == target) {
    counts[0]++;
    for (int h = 1; h <= limit; h++) {
      if (!can_check(b, c, h))
        return;
      counts[h]++;
    }
    for (int i = 0; i < ply; i++)
      cout << (i ? " " : "") << uci(prefix[i]);
    cout << endl;
    return;
  }
  Move m[512];
  int n = b.gen(c, m);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (z.check(c))
      continue;
    prefix[ply] = m[i];
    visit(z, ply + 1, target, limit);
  }
}

#ifndef REFINE
int main(int argc, char **argv) {
  init();
  if (argc != 3)
    return 2;
  int d = atoi(argv[1]), h = atoi(argv[2]);
  if (d < 0 || d > 5 || h < 1 || h > 32)
    return 2;
  visit(Board(), 0, d, h);
  cerr << d;
  for (int i = 0; i <= h; i++)
    cerr << " " << counts[i];
  cerr << "\n";
  return 0;
}
#endif
