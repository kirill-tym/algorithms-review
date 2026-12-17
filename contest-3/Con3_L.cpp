#include <iostream>
#include <vector>

struct Heap {
  std::vector<int> a;
  std::vector<int> id;
  bool rev;

  explicit Heap(bool r) : a(1), id(1), rev(r) {}

  bool Less(int i, int j) {
    if (rev) {
      return a[i] > a[j];
    }
    return a[i] < a[j];
  }

  void Swap(int i, int j) {
    int x = a[i];
    a[i] = a[j];
    a[j] = x;

    x = id[i];
    id[i] = id[j];
    id[j] = x;
  }

  void Up(int i) {
    while (i > 1 && Less(i, i / 2)) {
      Swap(i, i / 2);
      i /= 2;
    }
  }

  void Down(int i) {
    int n = static_cast<int>(a.size()) - 1;

    while (2 * i <= n) {
      int j = 2 * i;
      if (j < n && Less(j + 1, j)) {
        ++j;
      }
      if (!Less(j, i)) {
        break;
      }
      Swap(i, j);
      i = j;
    }
  }

  void Insert(int x, int k) {
    a.push_back(x);
    id.push_back(k);
    Up(static_cast<int>(a.size()) - 1);
  }

  void Extract() {
    Swap(1, static_cast<int>(a.size()) - 1);
    a.pop_back();
    id.pop_back();
    Down(1);
  }

  void Clean(std::vector<bool>& used) {
    while (a.size() > 1 && used[id[1]]) {
      Extract();
    }
  }

  void Clear() {
    a.resize(1);
    id.resize(1);
  }
};

int main() {
  constexpr int c_clear = 6;
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;

  Heap l(false);
  Heap r(true);
  std::vector<bool> used(q + 1, false);
  int n = 0;

  for (int i = 1; i <= q; ++i) {
    int t;
    std::cin >> t;

    if (t == 0) {
      int x;
      std::cin >> x;
      l.Insert(x, i);
      r.Insert(x, i);
      ++n;
      std::cout << "ok\n";
    } else if (t == 5) {
      std::cout << n << '\n';
    } else if (t == c_clear) {
      l.Clear();
      r.Clear();
      n = 0;
      std::cout << "ok\n";
    } else if (n == 0) {
      std::cout << "error\n";
    } else {
      Heap& h = t <= 2 ? l : r;
      h.Clean(used);
      std::cout << h.a[1] << '\n';

      if (t == 1 || t == 3) {
        used[h.id[1]] = true;
        h.Extract();
        --n;
      }
    }
  }

  return 0;
}
