#include <algorithm>
#include <iostream>
#include <vector>

using Ll = long long;

struct Event {
  int x;
  int l;
  int r;
  int d;
};

struct Node {
  int n = 0;
  int s = 0;
};

struct Tree {
  const std::vector<int>& y;
  std::vector<Node> a;

  explicit Tree(const std::vector<int>& y) : y(y) {
    constexpr int c_mul = 4;
    a.resize(c_mul * y.size());
  }

  void Add(int v, int l, int r, int ql, int qr, int d) {
    if (ql <= l && r <= qr) {
      a[v].n += d;
    } else {
      int m = (l + r) / 2;
      if (ql < m) {
        Add(2 * v, l, m, ql, qr, d);
      }
      if (m < qr) {
        Add(2 * v + 1, m, r, ql, qr, d);
      }
    }
    if (a[v].n > 0) {
      a[v].s = y[r] - y[l];
    } else if (r - l == 1) {
      a[v].s = 0;
    } else {
      a[v].s = a[2 * v].s + a[2 * v + 1].s;
    }
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<Event> e;
  std::vector<int> y;
  e.reserve(2 * n);
  y.reserve(2 * n);
  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 < x2 && y1 < y2) {
      e.push_back({x1, y1, y2, 1});
      e.push_back({x2, y1, y2, -1});
      y.push_back(y1);
      y.push_back(y2);
    }
  }
  if (e.empty()) {
    std::cout << 0 << '\n';
    return 0;
  }

  std::sort(e.begin(), e.end(),
            [](const Event& a, const Event& b) { return a.x < b.x; });
  std::sort(y.begin(), y.end());
  y.erase(std::unique(y.begin(), y.end()), y.end());

  Tree t(y);
  int x = e[0].x;
  int m = static_cast<int>(y.size()) - 1;
  Ll ans = 0;
  for (const Event& v : e) {
    ans += static_cast<Ll>(v.x - x) * t.a[1].s;
    int l = std::lower_bound(y.begin(), y.end(), v.l) - y.begin();
    int r = std::lower_bound(y.begin(), y.end(), v.r) - y.begin();
    t.Add(1, 0, m, l, r, v.d);
    x = v.x;
  }
  std::cout << ans << '\n';
}
