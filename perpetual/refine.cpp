// Continue the finite-horizon test only on survivors without a cyclic proof.
#define REFINE
#include "screen.cpp"
#undef main
int main() {
  init();
  string line;
  while (getline(cin, line)) {
    Board b;
    istringstream in(line);
    string s;
    int c = 0, ply = 0;
    while (in >> s) {
      Move a[512];
      int n = b.gen(c, a), i = 0;
      while (i < n && uci(a[i]) != s)
        i++;
      if (i == n)
        return 2;
      b = b.play(c, a[i]);
      if (b.check(c))
        return 2;
      c = !c;
      ply++;
    }
    if (ply != 5)
      return 2;
    int h = 10;
    while (h <= 16 && can_check(b, c, h))
      h++;
    cout << line << " " << h << endl;
    if (h > 16)
      return 1;
  }
}
