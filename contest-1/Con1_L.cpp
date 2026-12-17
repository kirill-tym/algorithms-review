#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool F(string& s, string& t, vector<int>& p, int m) {
  int n = s.size();

  vector<bool> del(n, false);

  for (int i = 0; i < m; ++i) {
    del[p[i] - 1] = true;
  }

  int j = 0;

  for (int i = 0; i < n && j < (int)t.size(); ++i) {
    if (!del[i] && s[i] == t[j]) {
      ++j;
    }
  }

  return j == (int)t.size();
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string s;
  string t;
  cin >> s >> t;

  int n = s.size();

  vector<int> p(n);

  for (int i = 0; i < n; ++i) {
    cin >> p[i];
  }

  int l = 0;
  int r = n;

  while (l < r) {
    int m = (l + r + 1) / 2;

    if (F(s, t, p, m)) {
      l = m;
    } else {
      r = m - 1;
    }
  }

  cout << l;
}