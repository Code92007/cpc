#include <bits/stdc++.h>
using namespace std;

const int N = 7, M = 1 << N;
int step[N], b[M];

// last 表示上一行的染色数，下一行的染色数不能更少。
bool dfs(int x, int now, int lim, int last) {
    if (now + (N - x) * last > lim) return false;
    if (x == N) return true;

    // sig[c] 记录第 c 列在已经填好的各行中的状态。
    int sig[N] = {};
    for (int c = 0; c < N; ++c)
        for (int r = 0; r < x; ++r)
            sig[c] |= ((step[r] >> c) & 1) << r;

    for (int cnt = last; cnt <= N; ++cnt) {
        // 包括当前行在内，剩余每行都至少染 cnt 格。
        if (now + (N - x) * cnt > lim) break;
        for (int s = 0; s < M; ++s) {
            if (b[s] != cnt) continue;
            bool good = true;

            // 前缀相同的列可以互换：组内只保留先 1 后 0 的状态。
            for (int c = 0; c < N && good; ++c)
                for (int d = c + 1; d < N; ++d)
                    if (sig[c] == sig[d] &&
                        (s >> c & 1) < (s >> d & 1)) {
                        good = false;
                        break;
                    }
            if (!good) continue;

            for (int j = 0; j < x && good; ++j)
                for (int k = j + 1; k < x; ++k)
                    if (b[step[j] | step[k] | s] < N - 2) {
                        good = false;
                        break;
                    }
            if (!good) continue;

            step[x] = s;
            if (dfs(x + 1, now + cnt, lim, cnt)) return true;
        }
    }
    return false;
}

int main() {
    for (int s = 1; s < M; ++s)
        b[s] = b[s >> 1] + (s & 1);
    for (int lim = 0; lim <= N * N; ++lim) {
        if (!dfs(0, 0, lim, 0)) continue;
        for (int r = 0; r < N; ++r)
            for (int c = 0; c < N; ++c)
                printf("%d%c", step[r] >> c & 1, c == N - 1 ? '\n' : ' ');
        break;
    }
    return 0;
}
