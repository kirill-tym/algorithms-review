#include <iostream>
#include <string>
#include <vector>

struct Node {
  int x = 0;
  int l = 0;
  int r = 0;
  int n = 0;
  bool red = false;
};

struct Tree {
  std::vector<Node> a{Node{}};
  std::vector<int> free;
  int rt = 0;

  int New(int x) {
    Node v{x, 0, 0, 1, true};
    if (free.empty()) {
      int t = a.size();
      a.push_back(v);
      return t;
    }
    int t = free.back();
    free.pop_back();
    a[t] = v;
    return t;
  }

  bool Red(int t) const { return a[t].red; }

  void Pull(int t) { a[t].n = 1 + a[a[t].l].n + a[a[t].r].n; }

  int Left(int t) {
    int v = a[t].r;
    a[t].r = a[v].l;
    a[v].l = t;
    a[v].red = a[t].red;
    a[t].red = true;
    Pull(t);
    Pull(v);
    return v;
  }

  int Right(int t) {
    int v = a[t].l;
    a[t].l = a[v].r;
    a[v].r = t;
    a[v].red = a[t].red;
    a[t].red = true;
    Pull(t);
    Pull(v);
    return v;
  }

  void Flip(int t) {
    a[t].red = !a[t].red;
    int l = a[t].l;
    int r = a[t].r;
    a[l].red = !a[l].red;
    a[r].red = !a[r].red;
  }

  int Fix(int t) {
    if (Red(a[t].r) && !Red(a[t].l)) {
      t = Left(t);
    }
    if (Red(a[t].l) && Red(a[a[t].l].l)) {
      t = Right(t);
    }
    if (Red(a[t].l) && Red(a[t].r)) {
      Flip(t);
    }
    Pull(t);
    return t;
  }

  int MoveLeft(int t) {
    Flip(t);
    if (Red(a[a[t].r].l)) {
      a[t].r = Right(a[t].r);
      t = Left(t);
      Flip(t);
    }
    return t;
  }

  int MoveRight(int t) {
    Flip(t);
    if (Red(a[a[t].l].l)) {
      t = Right(t);
      Flip(t);
    }
    return t;
  }

  int Ins(int t, int x) {
    if (t == 0) {
      return New(x);
    }
    if (x < a[t].x) {
      a[t].l = Ins(a[t].l, x);
    } else if (x > a[t].x) {
      a[t].r = Ins(a[t].r, x);
    } else {
      return t;
    }
    return Fix(t);
  }

  int Min(int t) const {
    while (a[t].l != 0) {
      t = a[t].l;
    }
    return a[t].x;
  }

  int DelMin(int t) {
    int l = a[t].l;
    if (l == 0) {
      free.push_back(t);
      return 0;
    }
    if (!Red(l) && !Red(a[l].l)) {
      t = MoveLeft(t);
    }
    a[t].l = DelMin(a[t].l);
    return Fix(t);
  }

  int DelRight(int t, int x) {
    if (Red(a[t].l)) {
      t = Right(t);
    }
    int r = a[t].r;
    if (x == a[t].x && r == 0) {
      free.push_back(t);
      return 0;
    }
    if (!Red(r) && !Red(a[r].l)) {
      t = MoveRight(t);
    }
    if (x == a[t].x) {
      a[t].x = Min(a[t].r);
      a[t].r = DelMin(a[t].r);
    } else {
      a[t].r = Del(a[t].r, x);
    }
    return Fix(t);
  }

  int Del(int t, int x) {
    if (x >= a[t].x) {
      return DelRight(t, x);
    }
    int l = a[t].l;
    if (!Red(l) && !Red(a[l].l)) {
      t = MoveLeft(t);
    }
    a[t].l = Del(a[t].l, x);
    return Fix(t);
  }

  bool Has(int x) const {
    int t = rt;
    while (t != 0 && a[t].x != x) {
      t = x < a[t].x ? a[t].l : a[t].r;
    }
    return t != 0;
  }

  void Insert(int x) {
    rt = Ins(rt, x);
    a[rt].red = false;
  }

  void Erase(int x) {
    if (!Has(x)) {
      return;
    }
    if (!Red(a[rt].l) && !Red(a[rt].r)) {
      a[rt].red = true;
    }
    rt = Del(rt, x);
    a[rt].red = false;
  }

  int Bound(int x, bool next) const {
    int t = rt;
    int ans = 0;
    while (t != 0) {
      bool ok = next ? x < a[t].x : a[t].x < x;
      if (ok) {
        ans = t;
      }
      t = ok == next ? a[t].l : a[t].r;
    }
    return ans;
  }

  int Kth(int k) const {
    int t = rt;
    if (k < 0 || k >= a[t].n) {
      return 0;
    }
    while (t != 0) {
      int l = a[t].l;
      int n = a[l].n;
      if (k == n) {
        return t;
      }
      if (k < n) {
        t = l;
      } else {
        k -= n + 1;
        t = a[t].r;
      }
    }
    return 0;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Tree a;
  std::string s;
  int x;
  while (std::cin >> s >> x) {
    if (s == "insert") {
      a.Insert(x);
    } else if (s == "delete") {
      a.Erase(x);
    } else if (s == "exists") {
      std::cout << (a.Has(x) ? "true" : "false") << '\n';
    } else {
      int t = s == "kth" ? a.Kth(x) : a.Bound(x, s == "next");
      if (t == 0) {
        std::cout << "none\n";
      } else {
        std::cout << a.a[t].x << '\n';
      }
    }
  }
}
