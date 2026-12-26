#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

int N, M;
vector<vector<int>> adj;
vector<int> pairU, pairV, dist;

// Hopcroft-Karp 算法求二分图最大匹配
bool bfs() {
    queue<int> q;
    for (int u = 1; u <= N; ++u) {
        if (pairU[u] == 0) {
            dist[u] = 0;
            q.push(u);
        } else {
            dist[u] = INF;
        }
    }
    dist[0] = INF;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] < dist[0]) {
            for (int v : adj[u]) {
                if (dist[pairV[v]] == INF) {
                    dist[pairV[v]] = dist[u] + 1;
                    q.push(pairV[v]);
                }
            }
        }
    }
    return dist[0] != INF;
}

bool dfs(int u) {
    if (u != 0) {
        for (int v : adj[u]) {
            if (dist[pairV[v]] == dist[u] + 1) {
                if (dfs(pairV[v])) {
                    pairV[v] = u;
                    pairU[u] = v;
                    return true;
                }
            }
        }
        dist[u] = INF;
        return false;
    }
    return true;
}

int hopcroft_karp() {
    pairU.assign(N + 1, 0);
    pairV.assign(N + 1, 0);
    dist.assign(N + 1, 0);

    int matching = 0;
    while (bfs()) {
        for (int u = 1; u <= N; ++u) {
            if (pairU[u] == 0) {
                if (dfs(u)) {
                    matching++;
                }
            }
        }
    }
    return matching;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> M)) return 0;

    adj.resize(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        // 原图的无向边直接作为二分图的可能匹配关系
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 跑最大匹配
    int max_matching = hopcroft_karp();

    // 计算最终答案 (注意使用 long long 防溢出)
    long long ans = 1013LL * (2LL * N - max_matching);

    cout << ans << "\n";

    return 0;
}
