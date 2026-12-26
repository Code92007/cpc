#include <iostream>
#include <vector>

using namespace std;

const int MOD = 998244353;
const int MAXN = 1000005;

long long fact[MAXN];
long long invFact[MAXN];

// 快速幂
long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

// 求逆元
long long modInverse(long long n) {
    return power(n, MOD - 2);
}

// 预处理阶乘和逆元
void precompute() {
    fact[0] = 1;
    invFact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invFact[MAXN - 1] = modInverse(fact[MAXN - 1]);
    for (int i = MAXN - 2; i >= 1; i--) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }
}

// 组合数 C(n, k)
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

// 快速沃尔什变换 (仅需异或前向变换，不用取模)
void fwt_xor(vector<long long>& a) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                long long u = a[i + j];
                long long v = a[i + len + j];
                a[i + j] = u + v;
                a[i + len + j] = u - v;
            }
        }
    }
}

void solve() {
    int n, k;
    cin >> n >> k;

    int max_a = 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (a[i] > max_a) {
            max_a = a[i];
        }
    }

    // 找到大于 max_a 的最小的 2 的幂次
    int sz = 1;
    while (sz <= max_a) sz <<= 1;

    vector<long long> freq(sz, 0);
    for (int i = 0; i < n; ++i) {
        freq[a[i]]++;
    }

    // 步骤1：对频率数组进行 FWT
    fwt_xor(freq);

    long long total_sum = 0;

    // 步骤2 & 3：计算每个位置的 C_j 并求和
    for (int j = 0; j < sz; ++j) {
        long long E = (n + freq[j]) / 2; // E_j 的数量
        long long C_j = 0;

        for (int m = 0; m <= k; ++m) {
            long long term = nCr(E, m) * nCr(n - E, k - m) % MOD;
            if ((k - m) % 2 != 0) {
                term = (MOD - term) % MOD; // 加上负号
            }
            C_j = (C_j + term) % MOD;
        }
        total_sum = (total_sum + C_j) % MOD;
    }

    // 步骤4：求平均值 (即 IFWT 之后的第 0 项)
    long long ans = total_sum * modInverse(sz) % MOD;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute();

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
