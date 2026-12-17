#include <iostream>
#include <string>
#include <vector>

using Ll = long long;

struct Heap {
  std::vector<int> h;
  std::vector<int> p;
  std::vector<Ll> a;

  explicit Heap(int n) : h(1), p(n + 1, 0), a(n + 1) {}

  bool Less(int i, int j) {
    if (a[i] == a[j]) {
      return i < j;
    }
    return a[i] < a[j];
  }

  void Up(int i) {
    int k = h[i];

    while (i > 1 && Less(k, h[i / 2])) {
      h[i] = h[i / 2];
      p[h[i]] = i;
      i /= 2;
    }

    h[i] = k;
    p[k] = i;
  }

  void Down(int i) {
    int k = h[i];
    int n = static_cast<int>(h.size()) - 1;

    while (2 * i <= n) {
      int j = 2 * i;
      if (j < n && Less(h[j + 1], h[j])) {
        ++j;
      }
      if (!Less(h[j], k)) {
        break;
      }

      h[i] = h[j];
      p[h[i]] = i;
      i = j;
    }

    h[i] = k;
    p[k] = i;
  }

  void Insert(int k, Ll x) {
    a[k] = x;
    h.push_back(k);
    Up(static_cast<int>(h.size()) - 1);
  }

  void Extract() {
    p[h[1]] = 0;
    h[1] = h.back();
    h.pop_back();

    if (h.size() > 1) {
      Down(1);
    }
  }

  void Decrease(int k, Ll x) {
    a[k] -= x;
    Up(p[k]);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  Heap h(q);

  for (int i = 1; i <= q; ++i) {
    std::string s;
    std::cin >> s;

    if (s == "getMin") {
      std::cout << h.a[h.h[1]] << '\n';
    } else if (s == "extractMin") {
      h.Extract();
    } else if (s == "insert") {
      Ll x;
      std::cin >> x;
      h.Insert(i, x);
    } else {
      int k;
      Ll x;
      std::cin >> k >> x;
      h.Decrease(k, x);
    }
  }

  return 0;
}
