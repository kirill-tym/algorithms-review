#include <iostream>
#include <string>
#include <vector>

void Change(std::string& s) {
  constexpr int c_size = 26;
  int a[c_size] = {};
  int k = 0;
  for (char& c : s) {
    int i = c - 'a';
    if (a[i] == 0) {
      ++k;
      a[i] = k;
    }
    c = static_cast<char>('a' + a[i] - 1);
  }
}

struct Table {
  std::vector<std::string> a;

  explicit Table(int n) : a(2 * n + 1) {}

  std::string& Find(const std::string& s) {
    constexpr unsigned long long c_base = 239017;
    unsigned long long h = 0;
    for (char c : s) {
      h = h * c_base + c;
    }

    int n = static_cast<int>(a.size());
    int i = h % n;
    while (!a[i].empty() && a[i] != s) {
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
    std::string s;
    std::cin >> c >> s;
    Change(s);
    std::string& p = t.Find(s);
    if (c == '+') {
      p = s;
    } else {
      std::cout << (p.empty() ? "NO\n" : "YES\n");
    }
  }
}
