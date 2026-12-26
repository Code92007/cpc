#include <algorithm>
#include <atcoder/modint>
#include <iostream>

using namespace std;
using LL = atcoder::modint1000000007;

const int kN = 101, kV = 11;

int n, a[kN];
LL _f[kN][kN * kV * 2], *f[kN];
LL _g[kN * kV * 2], *g = _g + kN * kV;

int main() {
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
  }
  for (int i = 0; i <= n + 1; ++i) {
    f[i] = _f[i] + kN * kV;
  }
  f[0][0] = 1;
  int l = 0, r = 0;
  for (int i = 1; i <= n; ++i) {
    for (int j = l; j <= r; ++j) {
      f[i][j] += f[i - 1][j];
      if (j) {
        f[i][j + a[i]] += f[i - 1][j] + g[j];
      }
    }
    g[a[i]] = f[i - 1][0];
    l += min(0, a[i]), r += max(0, a[i]);
  }
  LL ans = 0;
  for (int i = l; i <= r; ++i) {
    ans += f[n][i];
  }
  cout << ans.val();
  return 0;
}
