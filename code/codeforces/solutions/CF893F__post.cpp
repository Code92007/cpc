#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct PersistentSegmentTree {
    static constexpr int INF = 2000000000;
    struct Node { int lc, rc, mn; };
    vector<Node> tr;
    PersistentSegmentTree(int n) {
        tr.reserve(1 + n * 19);
        tr.push_back({0, 0, INF}); // 空节点代表整段均为 INF
    }
    int update(int old, int l, int r, int pos, int value) {
        int cur = (int)tr.size();
        tr.push_back(tr[old]);
        if (l == r) {
            tr[cur].mn = value;
            return cur;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) {
            int child = update(tr[old].lc, l, mid, pos, value);
            tr[cur].lc = child;
        } else {
            int child = update(tr[old].rc, mid + 1, r, pos, value);
            tr[cur].rc = child;
        }
        tr[cur].mn = min(tr[tr[cur].lc].mn, tr[tr[cur].rc].mn);
        return cur;
    }
    int query(int p, int l, int r, int ql, int qr) const {
        if (!p) return INF;
        if (ql <= l && r <= qr) return tr[p].mn;
        int mid = (l + r) / 2, ans = INF;
        if (ql <= mid) ans = min(ans, query(tr[p].lc, l, mid, ql, qr));
        if (qr > mid) ans = min(ans, query(tr[p].rc, mid + 1, r, ql, qr));
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, r;
    cin >> n >> r;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> dep(n + 1), tin(n + 1), tout(n + 1);
    vector<vector<int>> level(n + 1);
    // 迭代 DFS：正数表示进入节点，负数表示退出节点。
    vector<int> parent(n + 1), st;
    st.push_back(r);
    dep[r] = 1;
    int timer = 0, maxDep = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        if (u < 0) {
            tout[-u] = timer;
            continue;
        }
        tin[u] = ++timer;
        level[dep[u]].push_back(u);
        maxDep = max(maxDep, dep[u]);
        st.push_back(-u);
        for (int v : g[u]) if (v != parent[u]) {
            parent[v] = u;
            dep[v] = dep[u] + 1;
            st.push_back(v);
        }
    }

    PersistentSegmentTree seg(n);
    vector<int> root(maxDep + 1);
    for (int d = 1; d <= maxDep; ++d) {
        root[d] = root[d - 1];
        for (int u : level[d])
            root[d] = seg.update(root[d], 1, n, tin[u], a[u]);
    }

    int m, last = 0;
    cin >> m;
    while (m--) {
        long long p, q;
        cin >> p >> q;
        int x = (p + last) % n + 1;
        int k = (q + last) % n;
        int D = min(maxDep, dep[x] + k);
        last = seg.query(root[D], 1, n, tin[x], tout[x]);
        cout << last << '\n';
    }
    return 0;
}
