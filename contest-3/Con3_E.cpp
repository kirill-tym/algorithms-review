#include <iostream>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::vector<int> a(n + 1);
  std::vector<int> l(n + 1, 0);
  std::vector<int> r(n + 1, 0);
  int m = 0;
  int k = 0;

  for (int i = 1; i <= n; ++i) {
    char c;
    std::cin >> c;

    if (c == '-') {
      int j = r[0];
      std::cout << a[j] << '\n';

      if (k % 2 == 0) {
        m = r[m];
      }

      r[0] = r[j];
      l[r[j]] = 0;
      --k;

      if (k == 0) {
        m = 0;
      }
    } else {
      std::cin >> a[i];
      int j = c == '+' ? l[0] : m;

      l[i] = j;
      r[i] = r[j];
      l[r[j]] = i;
      r[j] = i;

      if (k % 2 == 0) {
        m = r[m];
      }
      ++k;
    }
  }

  return 0;
}
