#define main opening_main
#include "../opening/survival.cpp"
#undef main
struct Hash {
  size_t operator()(Board const &b) const {
    U h = b.side[0] * 123456789123ULL + b.side[1];
    for (U u : b.piece)
      h = (h ^ u) * 0x9e3779b97f4a7c15ULL;
    return h ^ (h >> 27);
  }
};
struct State {
  Board b;
  vector<pair<Move, vector<int>>> arcs;
  bool alive = true;
};
unordered_map<Board, int, Hash> ids;
deque<State> states;
int add(Board const &b) {
  auto [it, fresh] = ids.try_emplace(b, states.size());
  if (fresh)
    states.push_back({b});
  return it->second;
}

// Reject checks with short escapes before inserting their successors.
bool viable(const Board &b, int h) {
  if (!h)
    return true;
  Move a[512];
  int n = b.gen(1, a, true);
  for (int i = 0; i < n; i++) {
    Board z = b.play(1, a[i]);
    if (!z.check(0) || z.check(1))
      continue;
    Move m[512];
    int k = z.gen(0, m);
    bool any = false, ok = true;
    for (int j = 0; j < k; j++) {
      Board w = z.play(0, m[j]);
      if (w.check(0))
        continue;
      any = true;
      if (!viable(w, h - 1)) {
        ok = false;
        break;
      }
    }
    if (ok && any)
      return true;
  }
  return false;
}
void expand(State &s, int h) {
  auto &b = s.b;
  Move a[512];
  int n = b.gen(1, a, true);
  for (int i = 0; i < n; i++) {
    Board z = b.play(1, a[i]);
    if (!z.check(0) || z.check(1))
      continue;
    Move m[512];
    int k = z.gen(0, m);
    vector<Board> children;
    for (int j = 0; j < k; j++) {
      Board w = z.play(0, m[j]);
      if (w.check(0))
        continue;
      children.push_back(w);
    }
    if (children.empty())
      continue;
    bool ok = true;
    for (int d = 1; d <= h && ok; d++)
      for (auto &w : children)
        if (!viable(w, d)) {
          ok = false;
          break;
        }
    if (ok) {
      auto &arc = s.arcs.emplace_back(a[i], vector<int>{});
      for (auto &w : children)
        arc.second.push_back(add(w));
    }
  }
}
bool works(const vector<int> &v, int N) {
  for (int x : v)
    if (x >= N || !states[x].alive)
      return false;
  return true;
}
// Greatest fixed point on the expanded states only. A reply crossing the
// frontier invalidates that check, so a surviving policy needs no assumptions.
void check(int N) {
  for (int i = 0; i < N; i++)
    states[i].alive = true;
  int change = 1, it = 0;
  while (change) {
    change = 0;
    it++;
    for (int i = N - 1; i >= 0; i--) {
      auto &s = states[i];
      if (!s.alive)
        continue;
      bool ok = false;
      for (auto &[m, v] : s.arcs)
        if (works(v, N)) {
          ok = true;
          break;
        }
      if (!ok) {
        change++;
        s.alive = false;
      }
    }
  }
  cerr << "expanded " << N << " total " << states.size() << " rounds " << it
       << " root " << states[0].alive << endl;
  if (!states[0].alive)
    return;
  set<int> done, todo = {0};
  while (!todo.empty()) {
    int id = *todo.begin();
    todo.erase(id);
    if (!done.insert(id).second)
      continue;
    auto &s = states[id];
    for (auto &[m, v] : s.arcs)
      if (works(v, N)) {
        for (int i = 0; i < 64; i++) {
          char sym = '.';
          for (int j = 0; j < 6; j++)
            if (s.b.piece[j] & bit(i))
              sym = (s.b.side[0] & bit(i) ? "PNBRQK" : "pnbrqk")[j];
          cout << sym;
        }
        cout << " " << s.b.rights << " " << s.b.ep << " " << uci(m);
        for (auto x : v) {
          todo.insert(x);
        }
        cout << '\n';
        break;
      }
  }
  exit(0);
}
int main() {
  init();
  int h = 3;
  Board b;
  int c = 0;
  string s;
  while (cin >> s) {
    Move a[512];
    int n = b.gen(c, a), i = 0;
    while (i < n && uci(a[i]) != s)
      i++;
    if (i == n)
      return 1;
    b = b.play(c, a[i]);
    if (b.check(c))
      return 2;
    c = !c;
  }
  if (c != 1)
    return 2;
  add(b);
  int layer = 1;
  for (int i = 0; i < states.size() && i < 300000; i++) {
    expand(states[i], h);
    if (i + 1 == layer || (i + 1) % 50000 == 0) {
      check(i + 1);
      layer = states.size();
    }
  }
  return 1;
}
