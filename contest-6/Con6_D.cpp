#include <iostream>
#include <vector>

using Ll = long long;

struct Point {
  Ll x;
  Ll y;
};

struct Node {
  Ll x = 0;
  int cnt = 0;
};

struct Table {
  std::vector<Node> a;

  explicit Table(int n) : a(2 * n + 1) {}

  int& Find(Ll x) {
    constexpr unsigned long long c_mul = 11400714819323198485ULL;
    constexpr int c_shift = 32;
    unsigned long long h = x * c_mul;
    h ^= h >> c_shift;

    int n = static_cast<int>(a.size());
    int i = h % n;
    while (a[i].x != 0 && a[i].x != x) {
      i = (i + 1) % n;
    }
    a[i].x = x;
    return a[i].cnt;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int t;
  std::cin >> n >> t;
  std::vector<Point> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i].x >> a[i].y;
  }

  if (t == 2) {
    std::cout << 0 << '\n';
    return 0;
  }

  Ll ans = 0;
  for (int i = 0; i < n; ++i) {
    Table h(n);
    for (int j = 0; j < n; ++j) {
      if (i == j) {
        continue;
      }
      Ll x = a[i].x - a[j].x;
      Ll y = a[i].y - a[j].y;
      int& cnt = h.Find(x * x + y * y);
      ans += cnt;
      ++cnt;
    }
  }
  std::cout << ans << '\n';
}
