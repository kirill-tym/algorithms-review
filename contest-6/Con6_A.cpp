#include <iostream>
#include <vector>

struct Node {
  int x = -1;
  bool used = false;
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
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  Table t(q);

  while (q-- > 0) {
    char c;
    int x;
    std::cin >> c >> x;

    Node& p = t.Find(x);
    if (c == '+') {
      p.x = x;
      p.used = true;
    } else if (c == '-') {
      p.used = false;
    } else {
      std::cout << (p.used ? "YES\n" : "NO\n");
    }
  }
}
