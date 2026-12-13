#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

void F(vector<uint64_t>& a, int n) {
  constexpr int c_bytes = 8;
  constexpr int c_bits = 8;
  constexpr int c_base = 256;
  constexpr uint64_t c_mask = 255;
  vector<uint64_t> b(n);

  for (int p = 0; p < c_bytes; ++p) {
    vector<int> cnt(c_base, 0);
    int shift = p * c_bits;

    for (int i = 0; i < n; ++i) {
      int x = (a[i] >> shift) & c_mask;
      ++cnt[x];
    }

    for (int i = 1; i < c_base; ++i) {
      cnt[i] += cnt[i - 1];
    }

    for (int i = n - 1; i >= 0; --i) {
      int x = (a[i] >> shift) & c_mask;
      --cnt[x];
      b[cnt[x]] = a[i];
    }

    a.swap(b);
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<uint64_t> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }

  F(a, n);

  for (int i = 0; i < n; ++i) {
    cout << a[i] << ' ';
  }
}
