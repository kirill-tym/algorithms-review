#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  constexpr int cPrecision = 6;
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;

  cin >> n;

  vector<double> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  int q;

  cin >> q;

  vector<double> pref(n);
  pref[0] = log(a[0]);
  for (int i = 1; i < n; i++) {
    pref[i] = log(a[i]) + pref[i - 1];
  }

  cout << fixed << setprecision(cPrecision);

  while (q-- > 0) {
    int l;
    int r;
    cin >> l >> r;
    if (l == 0) {
      cout << exp((pref[r]) / (r + 1)) << '\n';
    } else {
      cout << exp((pref[r] - pref[l - 1]) / (r - l + 1)) << '\n';
    }
  }
}