#define main oldmain
#include "survival.cpp"
#undef main
int main() {
  init();
  cache.resize(sizeTT);
  Board b;
  int c = 0;
  for (string s : {"f2f3", "e7e5", "g2g4", "d8h4"}) {
    Move m[512];
    int n = b.gen(c, m), i = 0;
    while (i < n && uci(m[i]) != s)
      i++;
    assert(i < n);
    b = b.play(c, m[i]);
    assert(!b.check(c));
    c = !c;
    if (s == "g2g4")
      assert(!attack(b, 1, 1));
  }
  assert(b.check(0) && !defend(b, 0, 0));
  cout << "Fool's mate detected in advance and at terminal position" << endl;
}
