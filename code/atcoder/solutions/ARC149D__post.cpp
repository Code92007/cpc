// #pragma GCC optimize("Ofast,unroll-loops")  // debug模式下需要注销，不然单步调试会改变代码结构
#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using i128 = __int128_t;
using pii = pair<int, int>;
#define all(x) x.begin(), x.end()

constexpr int N = 1e6;

void run() {
    int n, m;
    cin >> n >> m;
    vector<int> x(n), d(m);
    for (int i = 0; i < n; i++)
        cin >> x[i];
    for (int i = 0; i < m; i++)
        cin >> d[i];
    vector<pair<bool, int>> ans(N + 1);
    vector<int> fa(N + 1, -1);
    vector<int> order;

    int l = 1, r = N + 1, add = 0;
    for (int i = 0; i < m; i++) {
        if (l >= r) {
            break;
        }
        int dd = d[i];
        add += (l + add > 0 ? -dd : +dd);
        int mid = -add;
        if (mid < l || r <= mid)
            continue;

        ans[mid] = {true, i + 1};
        int ls = mid - l, rs = r - (mid + 1);
        if (ls <= rs) {
            for (int x = l; x < mid; x++) {
                int y = 2 * mid - x;
                fa[x] = y;
                order.emplace_back(x);
            }
            l = mid + 1;
        } else {
            for (int x = mid + 1; x < r; x++) {
                int y = 2 * mid - x;
                fa[x] = y;
                order.emplace_back(x);
            }
            r = mid;
        }
    }
    for (int x = l; x < r; x++) {
        ans[x] = {false, x + add};
    }
    reverse(all(order));
    for (auto v : order) {
        int p = fa[v];
        if (ans[p].first) {
            ans[v] = ans[p];
        } else {
            ans[v] = {false, -ans[p].second};
        }
    }
    for (auto&& xx : x) {
        string yesno = (ans[xx].first ? "Yes" : "No");
        cout << yesno << " " << ans[xx].second << "\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int T = 1;
    // cin >> T;
    while (T--) {
        run();
    }
    return 0;
}
