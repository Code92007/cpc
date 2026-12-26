#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>
using namespace std;

constexpr int MAX_A = 10000000;

// spf[x]：x 的最小质因子。
// virtualNode[s]：当前测试中半质数 s 对应的虚点编号，0 表示尚未建立。
static int spf[MAX_A + 1];
static int virtualNode[MAX_A + 1];
vector<int> primes;

struct Edge {
    int to;
    int next;
};

void buildSpf() {
    primes.reserve(700000);
    for (int i = 2; i <= MAX_A; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            long long value = 1LL * i * p;
            if (value > MAX_A || p > spf[i]) break;
            spf[value] = p;
        }
    }
}

void solve() {
    int n;
    cin >> n;

    // 原点编号为 [0,n)，随后按需加入虚点。
    vector<int> head(n, -1);
    vector<Edge> edges;

    // ai <= 1e7 时，每个点产生的半质数因子不超过 28 个。
    head.reserve(static_cast<size_t>(n) * 29);
    edges.reserve(static_cast<size_t>(n) * 56);

    vector<int> touched;

    auto addUndirectedEdge = [&](int u, int v) {
        int oldHeadU = head[u];
        head[u] = static_cast<int>(edges.size());
        edges.push_back({v, oldHeadU});

        int oldHeadV = head[v];
        head[v] = static_cast<int>(edges.size());
        edges.push_back({u, oldHeadV});
    };

    auto getVirtualNode = [&](int semiPrime) -> int {
        int &node = virtualNode[semiPrime];
        if (node == 0) {
            node = static_cast<int>(head.size());
            head.push_back(-1);
            touched.push_back(semiPrime);
        }
        return node;
    };

    for (int u = 0; u < n; ++u) {
        int x;
        cin >> x;

        int factor[10];
        int exponent[10];
        int count = 0;

        while (x > 1) {
            int p = spf[x];
            factor[count] = p;
            exponent[count] = 0;
            do {
                x /= p;
                ++exponent[count];
            } while (x % p == 0);
            ++count;
        }

        for (int i = 0; i < count; ++i) {
            if (exponent[i] >= 2) {
                int semiPrime = factor[i] * factor[i];
                addUndirectedEdge(u, getVirtualNode(semiPrime));
            }
            for (int j = i + 1; j < count; ++j) {
                int semiPrime = factor[i] * factor[j];
                addUndirectedEdge(u, getVirtualNode(semiPrime));
            }
        }
    }

    // virtualNode 只表示当前测试中的编号，用过后及时恢复。
    for (int semiPrime : touched) virtualNode[semiPrime] = 0;
    vector<int>().swap(touched);

    const int vertexCount = static_cast<int>(head.size());

    // 第一次遍历：求最大、次大连通块中原点的数量。
    int largest = 0;
    int secondLargest = 0;
    int largestRoot = -1;

    {
        vector<unsigned char> seen(vertexCount, 0);
        vector<int> stack;
        stack.reserve(vertexCount);

        for (int start = 0; start < vertexCount; ++start) {
            if (seen[start]) continue;

            int originalCount = 0;
            seen[start] = 1;
            stack.push_back(start);

            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();

                if (u < n) ++originalCount;

                for (int e = head[u]; e != -1; e = edges[e].next) {
                    int v = edges[e].to;
                    if (!seen[v]) {
                        seen[v] = 1;
                        stack.push_back(v);
                    }
                }
            }

            if (originalCount > largest) {
                secondLargest = largest;
                largest = originalCount;
                largestRoot = start;
            } else if (originalCount > secondLargest) {
                secondLargest = originalCount;
            }
        }
    }

    // 存在两个并列最大的块时，删除一个点无法影响另一个最大块。
    if (secondLargest == largest) {
        cout << largest << '\n';
        return;
    }

    // 第二次遍历：只在最大连通块上做递归 low-link DFS。
    vector<int> dfn(vertexCount, 0);
    vector<int> low(vertexCount, 0);
    vector<int> sub(vertexCount, 0);
    vector<int> cutSum(vertexCount, 0);
    vector<int> cutMax(vertexCount, 0);

    int timer = 0;
    int bestInside = largest - 1;

    auto tarjan = [&](auto &&self, int u, int parentEdge) -> void {
        dfn[u] = low[u] = ++timer;
        sub[u] = (u < n);

        for (int e = head[u]; e != -1; e = edges[e].next) {
            if (e == parentEdge) continue;

            int v = edges[e].to;
            if (dfn[v] == 0) {
                // e^1 是从儿子 v 指回 u 的反向边。
                self(self, v, e ^ 1);

                sub[u] += sub[v];
                low[u] = min(low[u], low[v]);

                if (low[v] >= dfn[u]) {
                    cutSum[u] += sub[v];
                    cutMax[u] = max(cutMax[u], sub[v]);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }

        // 题目只能删除原点，不能删除半质数虚点。
        if (u < n) {
            int remain = largest - 1 - cutSum[u];
            int largestPart = max(cutMax[u], remain);
            bestInside = min(bestInside, largestPart);
        }
    };

    tarjan(tarjan, largestRoot, -1);

    cout << max(secondLargest, bestInside) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    buildSpf();

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
