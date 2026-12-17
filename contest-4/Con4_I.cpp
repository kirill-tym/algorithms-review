#include <iostream>
#include <vector>

struct Query {
  int l;
  int r;
  int i;
  int s;
};

struct Tree {
  std::vector<int> a;

  explicit Tree(int n) : a(n + 1) {}

  void Add(int i) {
    int n = a.size();
    for (; i < n; i += i & -i) {
      ++a[i];
    }
  }

  int Sum(int i) const {
    int s = 0;
    for (; i > 0; i -= i & -i) {
      s += a[i];
    }
    return s;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<int> p(n + 1);
  for (int i = 1; i <= n; ++i) {
    int x;
    std::cin >> x;
    p[x] = i;
  }

  std::vector<std::vector<Query>> b(n + 1);
  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;
    b[x - 1].push_back({l, r, i, -1});
    b[y].push_back({l, r, i, 1});
  }

  Tree a(n);
  std::vector<int> ans(q);
  for (int x = 1; x <= n; ++x) {
    a.Add(p[x]);
    for (Query v : b[x]) {
      ans[v.i] += (a.Sum(v.r) - a.Sum(v.l - 1)) * v.s;
    }
  }
  for (int x : ans) {
    std::cout << x << '\n';
  }
}
