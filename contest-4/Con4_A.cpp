#include <iostream>
#include <vector>

struct Node {
  int x;
  int y;
};

int Min(const std::vector<int>& a, int x, int y) {
  return a[x] <= a[y] ? x : y;
}

Node Merge(const std::vector<int>& a, Node l, Node r) {
  if (l.x == r.x) {
    return {l.x, Min(a, l.y, r.y)};
  }
  if (Min(a, l.x, r.x) == l.x) {
    return {l.x, Min(a, l.y, r.x)};
  }
  return {r.x, Min(a, l.x, r.y)};
}

int main() {
  constexpr int c_inf = 1000000001;
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> a(n + 1);
  a[0] = c_inf;
  std::vector<int> lg(n + 1);
  for (int i = 2; i <= n; ++i) {
    lg[i] = lg[i / 2] + 1;
  }

  std::vector<std::vector<Node>> st(lg[n] + 1);
  st[0].resize(n + 1);
  for (int i = 1; i <= n; ++i) {
    std::cin >> a[i];
    st[0][i] = {i, 0};
  }

  for (int k = 1; k <= lg[n]; ++k) {
    int d = 1 << (k - 1);
    int m = n - 2 * d + 1;
    st[k].resize(m + 1);
    for (int i = 1; i <= m; ++i) {
      st[k][i] = Merge(a, st[k - 1][i], st[k - 1][i + d]);
    }
  }

  while (q-- > 0) {
    int l;
    int r;
    std::cin >> l >> r;
    int k = lg[r - l + 1];
    Node ans = Merge(a, st[k][l], st[k][r - (1 << k) + 1]);
    std::cout << a[ans.y] << '\n';
  }
}
