#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
using namespace std;
typedef long long ll;
const int N = 2e5 + 10, mod = 1e9 + 7, inv2 = (mod + 1) / 2;
ll n, Sqr, w[N];
ll pri[N], id1[N], id2[N], h[N], g[N], c;
bool zs[N];
int tot, sp[N];
void pre(int n) {
    zs[1] = true;
    for (int i = 2; i <= n; ++i) {
        if (!zs[i]) {
            pri[++tot] = i;
            sp[tot] = (sp[tot - 1] + i) % mod;
        }
        for (int j = 1; j <= tot && i * pri[j] <= n; ++j) {
            zs[i * pri[j]] = true;
            if (i % pri[j] == 0)
                break;
        }
    }
}
int S(ll x, int y) {
    if (x <= 1 || pri[y] > x)
        return 0;
    int k = (x <= Sqr) ? id1[x] : id2[n / x], ret = (g[k] - sp[y - 1] - h[k] + y - 1) % mod;
    if (y == 1)
        ret += 2;
    for (int i = y; i <= tot && 1ll * pri[i] * pri[i] <= x; ++i) {
        ll t1 = pri[i], t2 = 1ll * pri[i] * pri[i];
        for (int e = 1; t2 <= x; ++e, t1 = t2, t2 *= pri[i]) {
            ret = (ret + ((1ll * S(x / t1, i + 1) * (pri[i] ^ e) % mod + (pri[i] ^ (e + 1)) % mod))) % mod;
        }
    }
    return ret;
}
int main() {
    scanf("%lld", &n);
    Sqr = sqrt(n);
    pre(Sqr);
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        w[++c] = n / l;
        h[c] = (w[c] - 1) % mod;
        g[c] = (w[c] % mod) * ((w[c] + 1) % mod) % mod * inv2 % mod - 1;
        if (w[c] <= Sqr)
            id1[w[c]] = c;
        else
            id2[r] = c;
    }
    for (int j = 1; j <= tot; ++j) {
        for (int i = 1; i <= c && pri[j] * pri[j] <= w[i]; ++i) {
            int k = (w[i] / pri[j] <= Sqr) ? id1[w[i] / pri[j]] : id2[n / (w[i] / pri[j])];
            g[i] = (g[i] - 1ll * pri[j] * (g[k] - sp[j - 1]) % mod) % mod;
            h[i] = (h[i] - (h[k] - j + 1)) % mod;
        }
    }
    int ans = S(n, 1) + 1;
    printf("%d\n", (ans + mod) % mod);
    return 0;
}
