// Problem: D. Colorful Constructive
// Contest: Codeforces - Codeforces Round 908 (Div. 1)
// URL: https://codeforces.com/contest/1893/problem/D
// Memory Limit: 512 MB
// Time Limit: 3000 ms
//
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb emplace_back
struct St{
	int cnt, num;
	bool operator <(const St &b) const{
		if (cnt != b.cnt) return cnt > b.cnt;
		return num < b.num;
	}
};
int cnt[200005];
int a[200005], b[200005];
vector<St> ans[200005];
void solve(){
	int n, m; cin >> n >> m;
	for (int i = 1; i <= n; i++) cnt[i] = 0, ans[i].clear();
	for (int i = 1; i <= n; i++){
		int x; cin >> x;
		cnt[x]++;
	}
	set<St> s;
	for (int i = 1; i <= n; i++){
		if (cnt[i]){
			s.insert({cnt[i], i});
		}
	}
	for (int i = 1; i <= m; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> b[i];
	for (int i = 1; i <= m; i++){
		while (a[i] > 0){
			int t = min(a[i], b[i]);
			a[i] -= t;
			if (s.size() < t){
				cout << -1 << '\n';
				return;
			}
			int cnt = 0;
			for (auto j : s){
				ans[i].pb(j);
				cnt++;
				if (cnt == t) break;
			}
			for (auto j : ans[i]){
				s.erase(j);
				if (j.cnt > 1) s.insert({j.cnt - 1, j.num});
			}
		}
	}
	for (int i = 1; i <= m; i++){
		for (auto j : ans[i]) cout << j.num << ' ';
		cout << '\n';
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T; cin >> T;
	while (T--){
		solve();
	}
}
