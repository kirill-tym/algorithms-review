#include <cstdio>
#include <random>
#include <string>
#include <vector>

using Ll = long long;
using Ull = unsigned long long;
using Wide = __uint128_t;

struct Hash {
  Ull a = 1;
  Ull b = 0;

  static constexpr Ull Mod() {
    constexpr int c_bits = 61;
    return (1ULL << c_bits) - 1;
  }

  void Init(std::mt19937_64& gen) {
    a = gen() % (Mod() - 1) + 1;
    b = gen() % Mod();
  }

  int Get(Ll x, int n) const {
    constexpr Ll c_shift = 1000000000000000000LL;
    Ull y = x + c_shift;
    Ull h = (static_cast<Wide>(a) * y + b) % Mod();
    return h % n;
  }
};

struct Node {
  Hash h;
  int head = -1;
  int cnt = 0;
  int start = 0;
};

struct Table {
  Hash h;
  std::vector<Node> a;
  std::vector<int> pos;

  explicit Table(const std::vector<Ll>& x) {
    constexpr int c_limit = 4;
    int n = static_cast<int>(x.size());
    std::mt19937_64 gen(std::random_device{}());
    std::vector<int> next(n);

    Ll sum = 0;
    do {
      h.Init(gen);
      a.assign(n, Node{});
      sum = 0;
      for (int i = 0; i < n; ++i) {
        Node& p = a[h.Get(x[i], n)];
        next[i] = p.head;
        p.head = i;
        sum += 2 * p.cnt + 1;
        ++p.cnt;
      }
    } while (sum > c_limit * n);

    pos.assign(sum, -1);
    int l = 0;
    for (Node& p : a) {
      if (p.cnt == 0) {
        continue;
      }
      p.start = l;
      int m = p.cnt * p.cnt;
      if (m == 1) {
        pos[l] = p.head;
        ++l;
        continue;
      }

      while (true) {
        p.h.Init(gen);
        bool ok = true;
        for (int i = p.head; i != -1; i = next[i]) {
          int j = l + p.h.Get(x[i], m);
          if (pos[j] != -1) {
            ok = false;
            break;
          }
          pos[j] = i;
        }
        if (ok) {
          break;
        }
        for (int i = l; i < l + m; ++i) {
          pos[i] = -1;
        }
      }
      l += m;
    }
  }

  int Find(Ll x) const {
    int n = static_cast<int>(a.size());
    const Node& p = a[h.Get(x, n)];
    if (p.cnt == 0) {
      return -1;
    }
    return pos[p.start + p.h.Get(x, p.cnt * p.cnt)];
  }
};

int main() {
  int n;
  std::scanf("%d", &n);
  std::vector<Ll> a(n);
  for (int i = 0; i < n; ++i) {
    std::scanf("%lld", &a[i]);
  }

  Table t(a);
  std::vector<bool> used(n);
  int q;
  std::scanf("%d", &q);
  std::string ans;
  ans.reserve(q);
  while (q-- > 0) {
    char c;
    Ll x;
    std::scanf(" %c%lld", &c, &x);
    int i = t.Find(x);
    bool ok = i != -1 && a[i] == x;
    if (c == '?') {
      ans += ok && used[i] ? '1' : '0';
    } else if (ok) {
      used[i] = c == '+';
    }
  }
  std::puts(ans.c_str());
}
