#include <iostream>
#include <map>
#include <vector>

using Ll = long long;

struct Segment {
  Ll l;
  Ll r;
  bool free = true;
};

struct Memory {
  std::vector<Segment> a;
  std::vector<int> h;
  std::map<Ll, int> s;

  explicit Memory(Ll n) : h(1) { Add(1, n + 1); }

  bool Less(int i, int j) {
    Ll x = a[i].r - a[i].l;
    Ll y = a[j].r - a[j].l;

    if (x == y) {
      return a[i].l < a[j].l;
    }
    return x > y;
  }

  void Up(int i) {
    int k = h[i];

    while (i > 1 && Less(k, h[i / 2])) {
      h[i] = h[i / 2];
      i /= 2;
    }
    h[i] = k;
  }

  void Extract() {
    int k = h.back();
    h.pop_back();
    int n = static_cast<int>(h.size()) - 1;
    int i = 1;

    if (n == 0) {
      return;
    }

    while (2 * i <= n) {
      int j = 2 * i;
      if (j < n && Less(h[j + 1], h[j])) {
        ++j;
      }
      if (!Less(h[j], k)) {
        break;
      }
      h[i] = h[j];
      i = j;
    }
    h[i] = k;
  }

  void Add(Ll l, Ll r) {
    int k = static_cast<int>(a.size());
    a.push_back({l, r});
    s[l] = k;
    h.push_back(k);
    Up(static_cast<int>(h.size()) - 1);
  }

  Ll Allocate(Ll x) {
    while (h.size() > 1 && !a[h[1]].free) {
      Extract();
    }
    if (h.size() == 1) {
      return -1;
    }

    int k = h[1];
    Ll l = a[k].l;
    Ll r = a[k].r;

    if (r - l < x) {
      return -1;
    }

    Extract();
    a[k].free = false;
    s.erase(l);

    if (l + x < r) {
      Add(l + x, r);
    }

    return l;
  }

  void Free(Ll l, Ll r) {
    auto it = s.lower_bound(l);

    if (it != s.end() && it->first == r) {
      int k = it->second;
      r = a[k].r;
      a[k].free = false;
      it = s.erase(it);
    }

    if (it != s.begin()) {
      --it;
      int k = it->second;

      if (a[k].r == l) {
        l = a[k].l;
        a[k].free = false;
        s.erase(it);
      }
    }

    Add(l, r);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Ll n;
  int q;
  std::cin >> n >> q;

  Memory m(n);
  std::vector<Ll> l(q + 1, -1);
  std::vector<Ll> r(q + 1);

  for (int i = 1; i <= q; ++i) {
    Ll x;
    std::cin >> x;

    if (x > 0) {
      l[i] = m.Allocate(x);
      r[i] = l[i] + x;
      std::cout << l[i] << '\n';
    } else {
      int j = static_cast<int>(-x);

      if (l[j] != -1) {
        m.Free(l[j], r[j]);
        l[j] = -1;
      }
    }
  }

  return 0;
}
