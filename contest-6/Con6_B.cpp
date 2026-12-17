#include <cstdio>
#include <vector>

struct Node {
  int x = -1;
  int cnt = 0;
};

struct Table {
  std::vector<Node> a;

  explicit Table(int n) : a(2 * n + 1) {}

  Node& Find(int x) {
    constexpr unsigned c_mul = 2654435769U;
    constexpr int c_shift = 16;
    unsigned h = x * c_mul;
    h ^= h >> c_shift;

    int n = static_cast<int>(a.size());
    int i = h % n;
    while (a[i].x != -1 && a[i].x != x) {
      i = (i + 1) % n;
    }
    return a[i];
  }
};

int main() {
  int n;
  std::scanf("%d", &n);
  Table t(n);
  for (int i = 0; i < n; ++i) {
    int x;
    std::scanf("%d", &x);
    Node& p = t.Find(x);
    p.x = x;
    ++p.cnt;
  }

  int m;
  std::scanf("%d", &m);
  std::vector<int> ans;
  ans.reserve(n < m ? n : m);
  for (int i = 0; i < m; ++i) {
    int x;
    std::scanf("%d", &x);
    Node& p = t.Find(x);
    if (p.cnt > 0) {
      ans.push_back(x);
      --p.cnt;
    }
  }

  std::printf("%zu\n", ans.size());
  for (int x : ans) {
    std::printf("%d ", x);
  }
  std::putchar('\n');
}
