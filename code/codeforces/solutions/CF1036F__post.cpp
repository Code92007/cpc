#include <bits/stdc++.h>
using namespace std;
#define ll long long

int T, mu[99];
ll n, ans;

// 求 floor(n^(1/k))，即 n 以内完全 k 次方数的个数（包含 1）
ll gen(ll n, ll k) {
    // 防浮点误差的开根技巧
    ll t = powl(n, 1. / k) - 0.5;
    return t + (powl(t + 1, k) - 0.5 <= n);
}

int main() {
    // O(60^2) 预处理莫比乌斯函数
    for (int i = 2; i < 60; ++i) {
        // mu[i] 已累加所有大于 1 的真因子的 mu 值，再补上 mu[1] = 1 的贡献
        mu[i] = -1 - mu[i];
        for (int j = i + i; j < 60; j += i)
            mu[j] += mu[i];
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (cin >> T; T--;) {
        cin >> n;
        ans = n - 1;  // F(1)，即 [2, n] 中的所有数

        // 容斥：减去平方数、立方数，再加回六次方数……
        for (int i = 2; i < 60; ++i) {
            ans += mu[i] * (gen(n, i) - 1);
        }

        cout << ans << '\n';
    }

    return 0;
}
