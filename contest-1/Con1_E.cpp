#include <iostream>
#include <vector>

using namespace std;

using Ll = long long;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<Ll> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }

  vector<Ll> b(n);
  for (int i = 0; i < n; ++i) {
    cin >> b[i];
  }

  int q;
  cin >> q;

  while (q-- > 0) {
    Ll x;
    cin >> x;

    int l = 0;
    int r = n - 1;

    while (l <= r) {
      int m = (l + r) / 2;

      if (a[m] + x >= b[m]) {
        r = m - 1;
      } else {
        l = m + 1;
      }
    }

    int ans;

    if (l == 0) {
      ans = 0;
    } else if (l == n) {
      ans = n - 1;
    } else {
      Ll val1 = max(a[l - 1] + x, b[l - 1]);
      Ll val2 = max(a[l] + x, b[l]);

      if (val1 < val2) {
        ans = l - 1;
      } else {
        ans = l;
      }
    }

    cout << ans + 1 << '\n';
  }
}