#include <iostream>
#include <vector>

struct Node {
  int x = 0;
  int l = 0;
  int r = 0;
  int h = 0;
};

struct Tree {
  std::vector<Node> a{Node{}};

  void Fix(int t) {
    int l = a[a[t].l].h;
    int r = a[a[t].r].h;
    a[t].h = 1 + (l > r ? l : r);
  }

  int Diff(int t) const { return a[a[t].l].h - a[a[t].r].h; }

  int Left(int t) {
    int v = a[t].r;
    a[t].r = a[v].l;
    a[v].l = t;
    Fix(t);
    Fix(v);
    return v;
  }

  int Right(int t) {
    int v = a[t].l;
    a[t].l = a[v].r;
    a[v].r = t;
    Fix(t);
    Fix(v);
    return v;
  }

  int Balance(int t) {
    Fix(t);
    if (Diff(t) > 1) {
      if (Diff(a[t].l) < 0) {
        a[t].l = Left(a[t].l);
      }
      return Right(t);
    }
    if (Diff(t) < -1) {
      if (Diff(a[t].r) > 0) {
        a[t].r = Right(a[t].r);
      }
      return Left(t);
    }
    return t;
  }

  int Insert(int t, int x) {
    if (t == 0) {
      int i = a.size();
      a.push_back({x, 0, 0, 1});
      return i;
    }
    if (x < a[t].x) {
      a[t].l = Insert(a[t].l, x);
    } else if (x > a[t].x) {
      a[t].r = Insert(a[t].r, x);
    } else {
      return t;
    }
    return Balance(t);
  }

  int Bound(int t, int x) const {
    int ans = -1;
    while (t != 0) {
      if (a[t].x < x) {
        t = a[t].r;
      } else {
        ans = a[t].x;
        t = a[t].l;
      }
    }
    return ans;
  }
};

int main() {
  constexpr int c_mod = 1000000000;
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  Tree a;
  a.a.reserve(q + 1);
  int t = 0;
  int y = 0;
  char prev = '+';
  while (q-- > 0) {
    char c;
    int x;
    std::cin >> c >> x;
    if (c == '+') {
      if (prev == '?') {
        x = (x + y) % c_mod;
      }
      t = a.Insert(t, x);
    } else {
      y = a.Bound(t, x);
      std::cout << y << '\n';
    }
    prev = c;
  }
}
