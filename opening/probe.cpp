#define main oldmain
#include "survival.cpp"
#undef main
int main() {
  init();
  string s;
  Board b;
  int c = 0;
  while (cin >> s) {
    Move m[512];
    int n = b.gen(c, m);
    if (s == "reset") {
      b = Board();
      c = 0;
    } else {
      int i = 0;
      while (i < n && uci(m[i]) != s)
        i++;
      if (i == n)
        return 1;
      b = b.play(c, m[i]);
      c = !c;
    }
    for (int filter = 0; filter < 2; filter++) {
      n = b.gen(c, m, filter);
      for (int i = 0; i < n; i++) {
        Board z = b.play(c, m[i]);
        if (!z.check(c) && (!filter || z.check(!c)))
          cout << uci(m[i]) << " ";
      }
      cout << endl;
    }
  }
}
