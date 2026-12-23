#define main opening_main
#include "../opening/survival.cpp"
#undef main
// Specialize entry/policy.cpp to Black and record the last capture too.
struct Pick { string path, move; };
vector<Pick> policy;
constexpr int player = 1, budget = 4;
constexpr bool upper = true;

bool lost(const Board &b) { return popcount(b.piece[P]) < 16; }

bool allowsMate(const Board &b, int t) {
  Move a[512], r[512];
  int n = b.gen(t, a);
  for (int i = 0; i < n; i++) {
    Board c = b.play(t, a[i]);
    if (c.check(t) || !c.check(!t))
      continue;
    int k = c.gen(!t, r);
    bool escape = false;
    for (int j = 0; j < k; j++)
      if (!c.play(!t, r[j]).check(!t)) {
        escape = true;
        break;
      }
    if (!escape)
      return true;
  }
  return false;
}

bool safe_search(const Board &b, int turn, int left, string &path) {
  if(turn!=player && allowsMate(b,turn))return false;
  if (lost(b))
    return upper;
  if (!left)
    return !upper;
  bool choose = (turn == player) == upper;
  Move a[512];
  int n = b.gen(turn, a);
  vector<pair<int, int>> order;
  for (int i = 0; i < n; i++) {
    Move m = a[i];
    if (upper && choose && left == budget &&
        !(bit(m.a) & (15ULL << (turn ? 48 : 8))))
      continue;
    U enemy = b.piece[P] & b.side[!turn];
    U o = b.occ() ^ bit(m.a);
    U t = m.p == P   ? pawn[turn][m.b]
          : m.p == N ? jump[0][m.b]
          : m.p == K ? jump[1][m.b]
          : m.p == B ? slide(m.b, 2, o)
          : m.p == R ? slide(m.b, 0, o)
                     : slide(m.b, 0, o) | slide(m.b, 2, o);
    int priority = (enemy & bit(m.b) ? 100 : 0) + popcount(t & enemy) * 20 +
                   (m.p == Q ? 4 : 0) + (turn ? 7 - m.b / 8 : m.b / 8) -
                   abs(m.b % 8 - 3);
    order.emplace_back(choose && upper ? -priority : 0, i);
  }
  sort(order.begin(), order.end());
  bool any = false;
  size_t mark = policy.size();
  for (auto [score, i] : order) {
    Board w = b.play(turn, a[i]);
    if (w.check(turn))
      continue;
    any = true;
    string u = uci(a[i]);
    path += u;
    bool ok = safe_search(w, !turn, left - (turn == player), path);
    path.resize(path.size() - u.size());
    if (choose && ok) {
      if (upper)
        policy.push_back({path, u});
      return true;
    }
    if (!choose && !ok) {
      policy.resize(mark);
      return false;
    }
  }
  return any && !choose;
}

int main() {
  init();
  string path;
  if (!safe_search(Board(), 0, budget, path))
    return 1;
  for (auto &p : policy)
    cout << (p.path.empty() ? "-" : p.path) << " " << p.move << "\n";
}
