#include <bits/stdc++.h>
using namespace std;

#define int long long

const int mod = 1000000007;
const int MAXN = 20005;

int n, m;
int c[MAXN], mask[MAXN], cnt[MAXN];
int F[MAXN], tf[MAXN];
int fac[MAXN], inv[MAXN], ifac[MAXN];

inline void chkadd(int &x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}

// 清除当前测试用例使用过的数组范围
inline void clear_case() {
    for (int i = 1; i <= n; i++) c[i] = 0;
    for (int i = 1; i <= m; i++) mask[i] = cnt[i] = 0;
    for (int s = -n; s <= n; s++) F[s + n] = tf[s + n] = 0;
}

inline int fp(int x, int p) {
    int res = 1;
    x = (x + mod) % mod;  // s 可能为负数
    while (p) {
        if (p & 1) res = res * x % mod;
        x = x * x % mod;
        p >>= 1;
    }
    return res;
}

inline void solve() {
    scanf("%lld%lld", &n, &m);

    for (int i = 1; i <= n; i++) {
        scanf("%lld", &c[i]);
        cnt[c[i]]++;
    }
    for (int i = 1; i <= m; i++) scanf("%lld", &mask[i]);

    // 一个孤立点的度数为 0，所有颜色的度数和都必须为偶数
    if (n == 1) {
        for (int i = 1; i <= m; i++) {
            if (mask[i]) {
                puts("0");
                clear_case();
                return;
            }
        }
        puts("1");
        clear_case();
        return;
    }

    // 两个点时只有一棵树，直接判断两个度数为 1 的点造成的奇偶性
    if (n == 2) {
        if (c[1] == c[2]) {
            for (int i = 1; i <= m; i++) {
                if (mask[i]) {
                    puts("0");
                    clear_case();
                    return;
                }
            }
            puts("1");
            clear_case();
            return;
        }

        for (int i = 1; i <= m; i++) {
            if (i != c[1] && i != c[2] && mask[i]) {
                puts("0");
                clear_case();
                return;
            }
            if ((i == c[1] || i == c[2]) && !mask[i]) {
                puts("0");
                clear_case();
                return;
            }
        }
        puts("1");
        clear_case();
        return;
    }

    // 空乘积：1 = e^(0x)
    F[n] = 1;

    for (int color = 1; color <= m; color++) {
        int typ = (cnt[color] % 2) ^ mask[color];
        int t = cnt[color];

        // tf 保存上一层，F 清零后写入新一层
        for (int s = -n; s <= n; s++) {
            tf[s + n] = F[s + n];
            F[s + n] = 0;
        }

        for (int s = -n; s <= n; s++) {
            // 选择 (1/2)e^(tx)
            if (s + t <= n) {
                chkadd(F[s + t + n], inv[2] * tf[s + n] % mod);
            }

            // 选择 ((-1)^typ / 2)e^(-tx)
            if (s - t >= -n) {
                int coefficient = !typ ? inv[2] : mod - inv[2];
                chkadd(F[s - t + n], coefficient * tf[s + n] % mod);
            }
        }
    }

    const int L = n - 2;
    int ans = 0;

    for (int s = -n; s <= n; s++) {
        // [x^L]e^(sx) = s^L / L!
        int contribution = fp(s, L) * F[s + n] % mod * ifac[L] % mod;
        chkadd(ans, contribution);
    }

    // 把指数生成函数的系数乘回 L!
    printf("%lld\n", ans * fac[L] % mod);
    clear_case();
}

signed main() {
    fac[0] = inv[1] = ifac[0] = 1;

    for (int i = 1; i < MAXN; i++) {
        fac[i] = fac[i - 1] * i % mod;
    }

    // 线性预处理每个整数的模逆元
    for (int i = 2; i < MAXN; i++) {
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    }

    // 1 / i! = (1 / (i-1)!) * (1 / i)
    for (int i = 1; i < MAXN; i++) {
        ifac[i] = ifac[i - 1] * inv[i] % mod;
    }

    int testcase;
    scanf("%lld", &testcase);
    while (testcase--) solve();
    return 0;
}
