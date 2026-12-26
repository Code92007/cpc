#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 998244353;

int power(int a, int b) {
    int r = 1;
    for (; b; b >>= 1, a = (ll)a * a % MOD)
        if (b & 1) r = (ll)r * a % MOD;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, k;
    cin >> N >> M >> k;
    if (k > N) {
        cout << 0 << '\n';
        return 0;
    }
    int D = N - k;
    int L = (M + 1) * (D + 1);
    vector<int> fac(L + 1), ifac(L + 1), inv(N + 1);
    fac[0] = 1;
    for (int i = 1; i <= L; ++i) fac[i] = (ll)fac[i - 1] * i % MOD;
    ifac[L] = power(fac[L], MOD - 2);
    for (int i = L; i >= 1; --i) ifac[i - 1] = (ll)ifac[i] * i % MOD;
    inv[1] = 1;
    for (int i = 2; i <= N; ++i)
        inv[i] = MOD - (ll)(MOD / i) * inv[MOD % i] % MOD;
    auto C = [&](int n, int r) -> int {
        if (r < 0 || r > n) return 0;
        return (ll)fac[n] * ifac[r] % MOD * ifac[n - r] % MOD;
    };

    // g[i] = f[i + 1], where F(x) = x G(x).
    vector<int> g(D + 1), h(D + 1);
    for (int t = 1; t <= D + 1; ++t) {
        int ways = 0;
        for (int j = 0; j <= (M * t + 1) / (2 * M + 1); ++j) {
            int term = (ll)C(t, j) * C((M + 1) * t - (2 * M + 1) * j, t - 1) % MOD;
            if (j & 1) {
                ways -= term;
                if (ways < 0) ways += MOD;
            } else {
                ways += term;
                if (ways >= MOD) ways -= MOD;
            }
        }
        g[t - 1] = (ll)ways * inv[t] % MOD;
    }

    // H(x) = G(x)^k; use G H' = k G' H.
    h[0] = 1;
    for (int d = 1; d <= D; ++d) {
        ll value = 0;
        for (int i = 1; i <= d; ++i) {
            int w = ((k + 1) * i - d + MOD) % MOD;
            value = (value + (ll)w * g[i] % MOD * h[d - i]) % MOD;
        }
        h[d] = value * inv[d] % MOD;
    }
    cout << (ll)N * inv[k] % MOD * h[D] % MOD << '\n';
}
