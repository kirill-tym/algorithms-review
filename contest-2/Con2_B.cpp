#include <iostream>
#include <vector>

using namespace std;

void G(vector<int>& a, int l, int r) {
  for (int i = l + 1; i < r; ++i) {
    int x = a[i];
    int j = i;
    while (j > l && a[j - 1] > x) {
      a[j] = a[j - 1];
      --j;
    }
    a[j] = x;
  }
}

int F(vector<int>& a, int l, int r, int k) {
  constexpr int c_group = 5;
  constexpr int c_small = 32;

  while (r - l > c_small) {
    int p = l;
    for (int i = l; i < r; i += c_group) {
      int end = i + c_group;
      if (end > r) {
        end = r;
      }
      G(a, i, end);
      swap(a[p], a[i + (end - i) / 2]);
      ++p;
    }

    int x = F(a, l, p, l + (p - l) / 2);
    int i = l;
    int j = l;
    int t = r;

    while (j < t) {
      if (a[j] < x) {
        swap(a[i], a[j]);
        ++i;
        ++j;
      } else if (a[j] > x) {
        --t;
        swap(a[j], a[t]);
      } else {
        ++j;
      }
    }

    if (k < i) {
      r = i;
    } else if (k >= t) {
      l = t;
    } else {
      return x;
    }
  }

  G(a, l, r);
  return a[k];
}

int main() {
  constexpr int c_a = 123;
  constexpr int c_b = 45;
  constexpr int c_mod = 10004321;
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  int k;
  int x;
  int y;
  cin >> n >> k >> x >> y;

  vector<int> a(n);
  a[0] = x;
  if (n > 1) {
    a[1] = y;
  }

  for (int i = 2; i < n; ++i) {
    a[i] = (a[i - 1] * c_a + a[i - 2] * c_b) % c_mod;
  }

  cout << F(a, 0, n, k - 1);
}
