#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int m = 2 * n;

    vector<int> a(n), b(n);
    vector<int> partner(m + 1);
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        partner[a[i]] = b[i];
        partner[b[i]] = a[i];
    }

    // 0 表示尚未染色，1 和 2 表示两种食物。
    vector<int> color(m + 1, 0);
    vector<int> q;
    q.reserve(m);

    for (int start = 1; start <= m; ++start) {
        if (color[start] != 0) continue;

        q.clear();
        q.push_back(start);
        color[start] = 1;

        for (size_t head = 0; head < q.size(); ++head) {
            int u = q[head];
            int adjacent = (u % 2 == 1 ? u + 1 : u - 1);
            int neighbors[2] = {partner[u], adjacent};

            for (int v : neighbors) {
                if (color[v] != 0) continue;
                color[v] = 3 - color[u];
                q.push_back(v);
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << color[a[i]] << ' ' << color[b[i]] << '\n';
    }
    return 0;
}
