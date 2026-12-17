#include <iostream>
#include <vector>

using Ll = long long;

struct Node {
  int l = 0;
  int r = 0;
  int n = 1;
  unsigned p = 0;
  Ll x = 0;
  Ll s = 0;
  Ll d = 0;
};

struct Parts {
  int l;
  int r;
};

struct Tree {
  std::vector<Node> a;
  unsigned seed = 1;

  explicit Tree(int n) : a(n + 1) { a[0].n = 0; }

  unsigned Rand() {
    constexpr int c_a = 13;
    constexpr int c_b = 17;
    constexpr int c_c = 5;
    seed ^= seed << c_a;
    seed ^= seed >> c_b;
    seed ^= seed << c_c;
    return seed;
  }

  void Fix(int t) { a[t].n = 1 + a[a[t].l].n + a[a[t].r].n; }

  void Add(int t, Ll x) {
    if (t != 0) {
      a[t].s += x;
      a[t].d += x;
    }
  }

  void Push(int t) {
    Ll x = a[t].d;
    if (x != 0) {
      Add(a[t].l, x);
      Add(a[t].r, x);
      a[t].d = 0;
    }
  }

  bool Less(int t, Ll x, int i) const {
    return a[t].x < x || (a[t].x == x && t < i);
  }

  int Merge(int l, int r) {
    if (l == 0 || r == 0) {
      return l + r;
    }
    if (a[l].p > a[r].p) {
      Push(l);
      a[l].r = Merge(a[l].r, r);
      Fix(l);
      return l;
    }
    Push(r);
    a[r].l = Merge(l, a[r].l);
    Fix(r);
    return r;
  }

  Parts Split(int t, Ll x, int i) {
    if (t == 0) {
      return {0, 0};
    }
    Push(t);
    if (Less(t, x, i)) {
      Parts v = Split(a[t].r, x, i);
      a[t].r = v.l;
      Fix(t);
      return {t, v.r};
    }
    Parts v = Split(a[t].l, x, i);
    a[t].l = v.r;
    Fix(t);
    return {v.l, t};
  }

  int Erase(int t, int i) {
    Push(t);
    if (t == i) {
      int v = Merge(a[t].l, a[t].r);
      a[t].l = 0;
      a[t].r = 0;
      a[t].n = 1;
      return v;
    }
    if (Less(i, a[t].x, t)) {
      a[t].l = Erase(a[t].l, i);
    } else {
      a[t].r = Erase(a[t].r, i);
    }
    Fix(t);
    return t;
  }

  int Rank(int t, Ll x) const {
    int n = 0;
    while (t != 0) {
      if (a[t].x > x) {
        n += 1 + a[a[t].r].n;
        t = a[t].l;
      } else {
        t = a[t].r;
      }
    }
    return n;
  }

  int Move(int t, int i, Ll p) {
    if (p == 0) {
      return t;
    }
    Ll x = a[i].x;
    Ll y = x + p;
    t = Erase(t, i);

    int r1 = Rank(t, x);
    int r2 = Rank(t, y);
    a[i].s += r1 > r2 ? r1 - r2 : r2 - r1;

    Parts l = Split(t, x < y ? x : y, 0);
    Parts r = Split(l.r, x < y ? y : x, 0);
    Add(r.l, 1);
    t = Merge(l.l, Merge(r.l, r.r));

    a[i].x = y;
    Parts v = Split(t, y, i);
    return Merge(Merge(v.l, i), v.r);
  }

  void PushAll(int t) {
    if (t != 0) {
      Push(t);
      PushAll(a[t].l);
      PushAll(a[t].r);
    }
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  Tree a(n);
  int t = 0;
  for (int i = 1; i <= n; ++i) {
    a.a[i].p = a.Rand();
    t = a.Merge(t, i);
  }

  while (q-- > 0) {
    int i;
    Ll p;
    std::cin >> i >> p;
    t = a.Move(t, i, p);
  }

  a.PushAll(t);
  for (int i = 1; i <= n; ++i) {
    std::cout << a.a[i].s << '\n';
  }
}
