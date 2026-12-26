### 题目

![原文配图](https://picx.zhimg.com/v2-ae44dd6354422e2e08f089aa71d9f0ea_r.jpg?source=d16d100b)

需要给n个点每个点赋权值，

有m条边，每条边(i,j)给到一个wi+wj<=2026的限制

现在需要让全局点权和最大，输出这个点权和

### 思路来源

gemini/官方题解

### 题解

其实主要是这个结论，每个点的权值只在{0,v/2,v}（v是偶数）取的时候一定能取到最优解

有这个结论之后根据无向边拆入点、出点转二分图跑最大独立集是基本操作，

但关于这个结论证明其实没太看懂，就记结论吧...

### 官方题解

![原文配图](https://picx.zhimg.com/v2-90bac1550b6d8d7de0a6fedb4a411696_r.jpg?source=d16d100b)

![原文配图](https://pica.zhimg.com/v2-96b187ee433ba91666e7f5e695150f6f_r.jpg?source=d16d100b)

### gemini题解

![原文配图](https://pica.zhimg.com/v2-6fdd9ce7aa6b3672d25c8fa89c88d88d_r.jpg?source=d16d100b)

![原文配图](https://pic1.zhimg.com/v2-8fb21baedd40c1911ff7718c4c298d1a_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-c848fd4cb4e0b81a472d9088149685ac_r.jpg?source=d16d100b)

### 代码

```cpp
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
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2046782891569442839)
