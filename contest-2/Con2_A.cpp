#include <iostream>
#include <vector>

using namespace std;
using Ll = long long;
using Vpll = vector<pair<Ll, Ll>>;

Vpll G(Vpll& l, Vpll& r, int r1, int r2) {
  Vpll ans(r1 + r2);

  int i1 = 0;
  int i2 = 0;

  while (i1 + i2 < r1 + r2) {
    if (i1 == r1) {
      ans[i1 + i2] = r[i2];
      ++i2;
      continue;
    }
    if (i2 == r2) {
      ans[i1 + i2] = l[i1];
      ++i1;
      continue;
    }
    if (l[i1].first > r[i2].first) {
      ans[i1 + i2] = r[i2];
      ++i2;
    } else {
      ans[i1 + i2] = l[i1];
      ++i1;
    }
  }

  return ans;
}

Vpll F(Vpll& x, int r) {
  if (r == 1) {
    return x;
  }
  if (r == 2) {
    if (x[0].first > x[1].first) {
      Vpll y(2);
      y[0] = x[1];
      y[1] = x[0];
      return y;
    }
    return x;
  }

  Vpll l(x.begin(), x.begin() + r / 2);
  Vpll rr(x.begin() + r / 2, x.begin() + r);

  int r1 = r / 2;
  int r2 = r - r1;

  l = F(l, r1);
  rr = F(rr, r2);

  return G(l, rr, r1, r2);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  Vpll x(n);
  for (int i = 0; i < n; ++i) {
    Ll l;
    Ll r;
    cin >> l >> r;
    x[i] = {l, r};
  }

  Vpll sl = F(x, n);

  Ll l1;
  Ll r1;
  l1 = sl[0].first;
  r1 = sl[0].second;
  int k = 0;
  Vpll ans(n);

  for (int i = 1; i < n; ++i) {
    if (sl[i].first <= r1) {
      if (sl[i].second > r1) {
        r1 = sl[i].second;
      }
    } else {
      ans[k] = {l1, r1};
      ++k;
      l1 = sl[i].first;
      r1 = sl[i].second;
    }
  }

  ans[k] = {l1, r1};
  ++k;

  cout << k << '\n';

  for (int i = 0; i < k; ++i) {
    cout << ans[i].first << ' ' << ans[i].second << '\n';
  }
}
