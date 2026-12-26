#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
#include<string>
#include<cstring>
using namespace std;

#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define ptlle(a) printf("%lld\n",a)

const int N = 1e6 + 10, M = 20, mod = 998244353;

vector<string> s;
vector<vector<int>> is_path, is_path2;
vector<int> e[N];
int n, m, st[N][M], dep[N];
int dfn[N], low[N], bel[N], stk[N], top, num, tot;
bool in[N];

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = M-1; ~i; i--) {
        if (dep[st[u][i]] >= dep[v]) u = st[u][i];
    }
    if (u == v) return u;
    for (int i = M-1; ~i; i--) {
        if (st[u][i] == st[v][i]) continue;
        u = st[u][i];
        v = st[v][i];
    }
    return st[u][0];
}

void add_edge(int v, int p) {
    e[v].pb(p);
    dep[v] = dep[p] + 1;
    st[v][0] = p;
    for (int i = 1; i < M; i++) {
        st[v][i] = st[st[v][i-1]][i-1];
    }
}

void tarjan(int u) {
    low[u] = dfn[u] = ++num;
    in[u] = 1;
    stk[++top] = u;
    for (auto &v : e[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++tot;
        int now;
        do {
            now = stk[top--];
            bel[now] = tot;
            in[now] = 0;
        } while (now != u);
    }
}

int modpow(int x, int n, int mod) {
    int res = 1;
    for (; n; x = 1ll * x * x % mod, n >>= 1)
        if (n & 1) res = 1ll * res * x % mod;
    return res;
}

void init() {
    is_path.assign(n, vector<int>(m, 0));
    is_path2.assign(n, vector<int>(m, 0));

    dep[0] = 0;
    rep(i, 0, n*m-1) {
        e[i].clear();
        dfn[i] = low[i] = bel[i] = 0;
        in[i] = 0;
        memset(st[i], 0, sizeof(st[i]));
    }

    top = num = tot = 0;
}

void sol1() {
    is_path[0][0] = (s[0][0] == '1');
    rep(i, 0, n-1) {
        rep(j, 0, m-1) {
            if (i == 0 && j == 0) continue;
            if (s[i][j] == '0') continue;
            is_path[i][j] = (i > 0 && is_path[i-1][j]) || (j > 0 && is_path[i][j-1]);
            if (!is_path[i][j]) continue;

            int id = i * m + j;
            int par;
            if (i == 0 || !is_path[i-1][j]) par = id - 1;
            else if (j == 0 || !is_path[i][j-1]) par = id - m;
            else par = lca(id - m, id - 1);

            add_edge(id, par);
        }
    }
}

void sol2() {
    dep[n*m-1] = 0;
    memset(st[n*m-1], 0, sizeof(st[n*m-1]));

    is_path2[n-1][m-1] = (s[n-1][m-1] == '1');
    per(i, n-1, 0) {
        per(j, m-1, 0) {
            if (i == n-1 && j == m-1) continue;
            if (s[i][j] == '0') continue;
            is_path2[i][j] = (i+1 < n && is_path2[i+1][j]) || (j+1 < m && is_path2[i][j+1]);
            if (!is_path2[i][j]) continue;

            int id = i * m + j;
            int par;
            if (i+1 == n || !is_path2[i+1][j]) par = id + 1;
            else if (j+1 == m || !is_path2[i][j+1]) par = id + m;
            else par = lca(id + m, id + 1);

            add_edge(id, par);
        }
    }
}

void solve() {
    sci(n); sci(m);
    s.resize(n);
    rep(i, 0, n-1) cin >> s[i];

    init();
    sol1();
    sol2();

    int bad = 0;
    rep(i, 0, n-1) {
        rep(j, 0, m-1) {
            if (!is_path[i][j] || !is_path2[i][j]) bad++;
        }
    }
    ll ans = modpow(2, bad, mod);
    ans = (ans - 1 + mod) % mod;

    rep(i, 0, n*m-1) {
        int x = i / m, y = i % m;
        if (!dfn[i] && is_path[x][y] && is_path2[x][y]) {
            tarjan(i);
        }
    }

    vector<int> sz(n*m + 1, 0);
    rep(i, 0, n*m-1) {
        int x = i / m, y = i % m;
        if (is_path[x][y] && is_path2[x][y]) {
            sz[bel[i]]++;
        }
    }

    rep(i, 1, tot) {
        int c = sz[i];
        if (c == 0) continue;
        ans = (ans + (modpow(2, c, mod) - 1 + mod) % mod) % mod;
    }

    ptlle(ans);
}

int main() {
    int t;
    sci(t);
    while(t--) {
        solve();
    }
    return 0;
}
