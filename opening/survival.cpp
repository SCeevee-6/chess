#include <bits/stdc++.h>
using namespace std;
using U = uint64_t;
U bit(int s) { return 1ULL << s; }
int pop(U &a) {
  int s = __builtin_ctzll(a);
  a &= a - 1;
  return s;
}
enum { P, N, B, R, Q, K };
U rays[8][64], jump[2][64], pawn[2][64];
int dir[] = {1, 8, 9, 7, -1, -8, -9, -7};
bool step(int x, int y) { return y >= 0 && y < 64 && abs(x % 8 - y % 8) <= 1; }
void init() {
  for (int i = 0; i < 64; i++) {
    for (int d = 0; d < 8; d++)
      for (int j = i; step(j, j + dir[d]);) {
        j += dir[d];
        rays[d][i] |= bit(j);
      }
    for (int j = 0; j < 64; j++) {
      int x = abs(j % 8 - i % 8), y = abs(j / 8 - i / 8);
      if (x * y == 2)
        jump[0][i] |= bit(j);
      if (max(x, y) == 1)
        jump[1][i] |= bit(j);
      if (x * y == 1)
        pawn[j < i][i] |= bit(j);
    }
  }
}
U ray(int s, int d, U occ) {
  U a = rays[d][s], b = a & occ;
  if (!b)
    return a;
  return a ^ rays[d][d < 4 ? __builtin_ctzll(b) : 63 - __builtin_clzll(b)];
}
U slide(int s, int t, U o) {
  return ray(s, t, o) | ray(s, t + 1, o) | ray(s, t + 4, o) | ray(s, t + 5, o);
}
struct Move {
  int a, b, p, r;
};
string uci(Move m) {
  string s;
  for (int i : {m.a, m.b})
    s += char(97 + i % 8), s += char(49 + i / 8);
  if (m.p != m.r)
    s += " pnbrqk"[m.r + 1];
  return s;
}
struct Board {
  U side[2] = {65535, 65535ULL << 48}, piece[6] = {0xff00, 66, 36, 129, 8, 16};
  int rights = 15, ep = -1;
  Board() {
    for (U &u : piece)
      u |= __builtin_bswap64(u);
  }
  U occ() const { return side[0] | side[1]; }
  int king(int c) const { return __builtin_ctzll(side[c] & piece[K]); }
  bool attacked(int s, int c) const {
    U f = side[c];
    return (pawn[!c][s] & piece[P] & f) || (jump[0][s] & piece[N] & f) ||
           (jump[1][s] & piece[K] & f) ||
           (slide(s, 0, occ()) & (piece[R] | piece[Q]) & f) ||
           (slide(s, 2, occ()) & (piece[B] | piece[Q]) & f);
  }
  bool check(int c) const { return attacked(king(c), !c); }
  Board play(int c, Move m) const {
    Board z = *this;
    U a = bit(m.a), b = bit(m.b), cap = b & side[!c];
    int f = c ? -8 : 8;
    if (m.p == P && m.b == ep)
      cap = bit(ep - f);
    z.ep = (m.p == P && m.b - m.a == 2 * f) ? m.a + f : -1;
    z.side[c] ^= a | b;
    z.side[!c] ^= cap;
    if (cap)
      for (auto &u : z.piece)
        u &= ~cap;
    z.piece[m.p] ^= a;
    z.piece[m.r] |= b;
    if (m.p == K) {
      z.rights &= ~(3 << (2 * c));
      if (abs(m.b - m.a) == 2) {
        U rook = m.b > m.a ? bit(m.a + 3) | bit(m.a + 1)
                           : bit(m.a - 4) | bit(m.a - 1);
        z.side[c] ^= rook;
        z.piece[R] ^= rook;
      }
    }
    if ((a | b) & bit(0))
      z.rights &= ~1;
    if ((a | b) & bit(7))
      z.rights &= ~2;
    if ((a | b) & bit(56))
      z.rights &= ~4;
    if ((a | b) & bit(63))
      z.rights &= ~8;
    return z;
  }
  // When only checks matter, retain every potential discovered or direct check.
  int gen(int c, Move *out, bool checks = false) const {
    int n = 0, f = c ? -8 : 8, k = king(!c);
    U o = occ(), mask[6], lines = 0;
    if (checks) {
      mask[P] = pawn[!c][k];
      mask[N] = jump[0][k];
      mask[K] = jump[1][k];
      mask[R] = slide(k, 0, 0);
      mask[B] = slide(k, 2, 0);
      lines = mask[Q] = mask[R] | mask[B];
    }
    for (int p = 0; p < 6; p++) {
      U men = piece[p] & side[c];
      while (men) {
        int a = pop(men);
        U t = 0;
        if (p == P) {
          t = pawn[c][a] & (side[!c] | (ep < 0 ? 0 : bit(ep)));
          if (!(o & bit(a + f))) {
            t |= bit(a + f);
            if (a / 8 == (c ? 6 : 1) && !(o & bit(a + 2 * f)))
              t |= bit(a + 2 * f);
          }
        }
        if (p == N || p == K)
          t = jump[p == K][a];
        if (p == B || p == Q)
          t |= slide(a, 2, o);
        if (p == R || p == Q)
          t |= slide(a, 0, o);
        t &= ~side[c];
        if (checks && !(lines & bit(a)) &&
            !(p == P && (ep >= 0 || a / 8 == (c ? 1 : 6))))
          t &= mask[p];
        while (t) {
          int b = pop(t);
          if (p == P && (b < 8 || b >= 56))
            for (int r = N; r <= Q; r++)
              out[n++] = {a, b, p, r};
          else
            out[n++] = {a, b, p, p};
        }
        if (p == K && ((rights >> (2 * c)) & 3) && !check(c)) {
          if ((rights & (1 << (2 * c))) && !(o & (14ULL << (56 * c))) &&
              !attacked(a - 1, !c))
            out[n++] = {a, a - 2, K, K};
          if ((rights & (2 << (2 * c))) && !(o & (96ULL << (56 * c))) &&
              !attacked(a + 1, !c))
            out[n++] = {a, a + 2, K, K};
        }
      }
    }
    return n;
  }
  bool operator==(const Board &) const = default;
};
U perft(Board b, int c, int d) {
  if (!d)
    return 1;
  Move m[512];
  int n = b.gen(c, m);
  U count = 0;
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (!z.check(c))
      count += perft(z, !c, d - 1);
  }
  return count;
}
struct Entry {
  Board b;
  int depth = 0;
};
constexpr int sizeTT = 1 << 23;
vector<Entry> cache;
U nodes[20], hits[20], fails[20];
int priority(Board const &b, int c, Move m) {
  int a = m.a ^ (c * 56), t = m.b ^ (c * 56);
  if (b.side[!c] & bit(m.b))
    return 100 - m.p;
  if (a == 6 && t == 21)
    return 90;
  if (a == 1 && t == 18)
    return 89;
  if (a == 12 && t == 20)
    return 88;
  if (a == 5 && t == 12)
    return 87;
  if (a == 4 && t == 6)
    return 86;
  if (a == 11 && t == 19)
    return 85;
  return m.p == N ? 20 : m.p == K ? 0 : 10;
}
bool defend(Board const &, int, int);
bool attack(Board const &b, int c, int d) {
  U h = b.side[0] * 123456789123ULL + b.side[1];
  for (U u : b.piece)
    h = (h ^ u) * 0x9e3779b97f4a7c15ULL;
  Entry &e = cache[h >> (64 - 23)];
  if (e.depth >= d && e.b == b) {
    hits[d]++;
    return true;
  }
  nodes[d]++;
  Move m[512];
  int n = b.gen(c, m, d == 1);
  for (int i = 0; i < n; i++) {
    Board z = b.play(c, m[i]);
    if (d == 1 && !z.check(!c))
      continue;
    if (z.check(c))
      continue;
    if (!defend(z, !c, d - 1)) {
      fails[d]++;
      return false;
    }
  }
  e = {b, d};
  return true;
}
bool defend(Board const &b, int c, int d) {
  Move m[512];
  int n = b.gen(c, m);
  bool legal = false;
  for (int i = 0; i < n; i++) {
    if (d) {
      int best = i;
      for (int j = i + 1; j < n; j++)
        if (priority(b, c, m[j]) > priority(b, c, m[best]))
          best = j;
      swap(m[i], m[best]);
    }
    Board z = b.play(c, m[i]);
    if (z.check(c))
      continue;
    legal = true;
    if (!d || attack(z, !c, d))
      return true;
  }
  return !legal && !b.check(c);
}
int main(int argc, char **argv) {
  init();
  Board b;
  if (argc == 1) {
    for (int d = 1; d <= 5; d++)
      cout << d << " " << perft(b, 0, d) << endl;
    return 0;
  }
  if (argc != 3 || (string(argv[1]) != "0" && string(argv[1]) != "1") ||
      atoi(argv[2]) < 1 || atoi(argv[2]) > 7)
    return 2;
  int c = atoi(argv[1]), d = atoi(argv[2]);
  cache.resize(sizeTT);
  bool ok = c ? defend(b, 0, d) : attack(b, 0, d);
  cout << "attacker " << (c ? "Black" : "White") << " moves " << d
       << " survived " << ok << endl;
  for (int i = d; i; i--)
    cout << i << " expanded " << nodes[i] << " reused " << hits[i] << " failed "
         << fails[i] << endl;
  return 0;
}
