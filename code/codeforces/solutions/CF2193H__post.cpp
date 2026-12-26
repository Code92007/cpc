#include <bits/stdc++.h>
#define ent '\n'
#define int long long

using namespace std;
const int maxn = 200012;
const int mod = 1e9 + 7;

int cnt[maxn], a[maxn], del[maxn];
int sz[maxn], bad[maxn], used[maxn];
vector<int> g[maxn], e[maxn], g2[maxn];
int n, m;

void dfs(int v, int p) {
    sz[v] = 1;
    used[v] = true;
    for(int to : g[v]) {
        if(to == p) {
            continue;
        }

        dfs(to, v);

        if(sz[to] % 2 == 0) {
            e[to].push_back(v);
            bad[v]++;
        }
        else {
            e[v].push_back(to);
            bad[to]++;
        }

        sz[v] += sz[to];
    }
}

void solve() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i] %= 2;
        del[i] = cnt[i] = sz[i] = 0;
        bad[i] = used[i] = 0;
        g[i].clear();
        g2[i].clear();
        e[i].clear();
    }

    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        cnt[u] += a[v], cnt[v] += a[u];

        if(a[u] && a[v]) {
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if( a[u] && !a[v] ) g2[u].push_back(v);
        if( a[v] && !a[u] ) g2[v].push_back(u);
    }
    queue <int> q;

    for(int i = 1; i <= n; i++) {
        if(!cnt[i] && !a[i]) {
            cout << "NO\n";
            return;
        }
    }
    for(int i = 1; i <= n; i++) {
        if(a[i] && !used[i]) {
            dfs(i, 0);
            if(sz[i] % 2 == 0) {
                cout << "NO\n";
                return;
            }
        }
    }
    for(int i = 1; i <= n; i++) {
        if(a[i] && !bad[i]) {
            q.push(i);
        }
    }
    cout << "YES\n";
    int zero[n + 5];

    for( int i = 1; i <= n; i ++ ){
        zero[i] = 0;

        if( !a[i] && cnt[i] % 2 ) cout << i << ' ';
        else if( !a[i] ) zero[i] = 1;
    }
    while(!q.empty()) {
        int v = q.front(); q.pop();
        cout << v << ' ';
        for(int to : g2[v]){
            if(zero[to]) cout << to << ' ', zero[to] = 0;
        }
        for(int to : e[v]) {
            bad[to]--;
            if(bad[to] == 0) q.push(to);
        }
    }
    cout << ent;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while(t--) {
        solve();
    }
}
