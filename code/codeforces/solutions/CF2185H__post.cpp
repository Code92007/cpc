#include <bits/stdc++.h>
using namespace std;
const char el = '\n';
typedef long long ll;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  cout << setprecision(15);
  int tt;
  cin >> tt;
  while (tt--) {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& v : a) cin >> v;
    vector<ll> s{0};
    for (auto v : a) s.push_back(s.back() + v);
    vector<int> pos;
    for (int i = 0; i < n; i++)
      if (a[i] > s[i]) pos.push_back(i);
    for (int i = 0; i < n; i++) {
      vector<int> arr;
      for (auto j : pos)
        if (i != j) {
          if (a[j] > s[j] + (j < i) * a[i]) arr.push_back(j);
        }
      if (arr.size() < k) {
        cout << n << ' ';
        continue;
      }
      int ans = 0;
      if (k) {
        int p = *(arr.end() - k);
        ans += n - p - (p < i);
      }
      if (arr.size() > k) {
        cout << ans << ' ';
        continue;
      }
      if (s[i] < a[i])
        ans += lower_bound(s.begin(), s.end(), a[i] * 2) - s.begin() - 1;
      else
        ans += lower_bound(s.begin(), s.end(), a[i]) - s.begin();
      cout << min(ans, n) << ' ';
    }
    cout << el;
  }
  return 0;
}
