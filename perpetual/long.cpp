// Historical finite-depth experiment. graph.cpp now proves the full cycle.
#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Record {
  Board board;
  int lo = 0, hi = 1000, first = -1;
};
constexpr int bits = 23;
vector<Record> memo(1 << bits);

Record &lookup(const Board &b) {
  U hash = b.side[0] * 123456789123ULL + b.side[1];
  for (U u : b.piece)
    hash = (hash ^ u) * 0x9e3779b97f4a7c15ULL;
  return memo[hash >> (64 - bits)];
}

bool force(const Board &b, int h) {
  if (!h)
    return true;
  auto &rec = lookup(b);
  int first = -1;
  if (rec.board == b) {
    if (h <= rec.lo)
      return true;
    if (h >= rec.hi)
      return false;
    first = rec.first;
  }
  Move a[512];
  int n = b.gen(1, a, true);
  // Try last successful check first. Each entry is compared in full.
  for (int i = 0; i < n; i++) {
    int idx = i == 0 && first >= 0 ? first : i == first ? 0 : i;
    Board z = b.play(1, a[idx]);
    if (!z.check(0) || z.check(1))
      continue;
    Move moves[512];
    int k = z.gen(0, moves);
    Board replies[64];
    int count = 0;
    for (int j = 0; j < k; j++) {
      Board w = z.play(0, moves[j]);
      if (w.check(0))
        continue;
      assert(count < 64);
      replies[count++] = w;
      if (z.side[1] != w.side[1])
        swap(replies[0], replies[count - 1]);
    }
    if (!count)
      continue;
    bool ok = true;
    // A short escape is enough. For a unique reply just recurse.
    for (int d = count > 1 ? 1 : h - 1; ok && d < h;
         d = min(h, d == h - 1 ? h : min(h - 1, 2 * d))) {
      for (int j = 0; j < count; j++)
        if (!force(replies[j], d)) {
          ok = false;
          break;
        }
    }
    if (ok) {
      if (!(rec.board == b))
        rec = Record{b};
      rec.first = idx;
      rec.lo = max(rec.lo, h);
      return true;
    }
  }
  if (!(rec.board == b))
    rec = Record{b};
  rec.hi = min(rec.hi, h);
  return false;
}

int main(int argc, char **argv) {
  if (argc != 2 || atoi(argv[1]) < 1 || atoi(argv[1]) > 40)
    return 2;
  init();
  Board b;
  int c = 0;
  for (string s : {"g2g4", "e7e6", "g4g5", "f8c5", "g5g6"}) {
    Move m[512];
    int n = b.gen(c, m), i = 0;
    while (i < n && uci(m[i]) != s)
      i++;
    if (i == n)
      return 2;
    b = b.play(c, m[i]);
    if (b.check(c))
      return 2;
    c = !c;
  }
  for (int h = 1; h <= atoi(argv[1]); h++) {
    bool ok = force(b, h);
    cout << h << " " << (ok ? "yes" : "no") << endl;
    if (!ok)
      break;
  }
}
