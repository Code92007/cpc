#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include <set>
#include <random>
using namespace std;

using ll = long long;

const ll MAXA = 1e6 + 5;
const ll N = 2e5 + 5;

// === 欧拉筛预处理莫比乌斯函数 ===
int primes[MAXA], cnt_p;
bool st[MAXA];
int mu[MAXA];
ll cnt_divisor[MAXA];
vector<int> fac[MAXA];

void init_sieve() {
    mu[1] = 1;
    for (int i = 2; i < MAXA; i++) {
        if (!st[i]) {
            primes[cnt_p++] = i;
            mu[i] = -1; // 质数的 mu 值为 -1
        }
        for (int j = 0; primes[j] * i < MAXA; j++) {
            st[primes[j] * i] = true;
            if (i % primes[j] == 0) {
                mu[primes[j] * i] = 0; // 包含平方因子，mu 值为 0
                break;
            }
            mu[primes[j] * i] = -mu[i];
        }
    }

    // 【优化】独立预处理 fac，并只存入 mu != 0 的有效因子，同时补上漏掉的 1
    for (int i = 1; i < MAXA; i++) {
        if (mu[i] != 0) {
            for (int j = i; j < MAXA; j += i) {
                fac[j].push_back(i);
            }
        }
    }
}

ll gcd(ll a, ll b) { return __gcd(a, b); }

vector<pair<ll, ll>> vec;
ll cnt_gcd[N];
bool used[N];

void cal() {
    vector<ll> active_divs; // 【修复】补回记录用过哪些约数的数组

    // 第一步：计算所有出现过的约数频次
    for (ll i = 0; i < (ll)vec.size(); i++) {
        ll x = vec[i].first;
        for (auto &v : fac[x]) {
            if (cnt_divisor[v] == 0) active_divs.push_back(v);
            cnt_divisor[v]++; // 【修复】j 改为 v
        }
    }

    // 第二步：使用预处理的 mu 数组进行容斥，计算互质对数
    // 公式: 互质个数 = \sum_{d|x} \mu(d) * cnt_divisor[d]
    for (ll i = 0; i < (ll)vec.size(); i++) {
        ll x = vec[i].first;
        ll sum = 0;
        for (auto &v : fac[x]) {
            sum += mu[v] * cnt_divisor[v];
        }
        cnt_gcd[i] = sum;
        if (x == 1) {
            cnt_gcd[i]--; // 因为 1 与自己互质，容斥时会把自身算进去，需要扣除
        }
    }

    // 第三步：精准清空本轮用过的计数器，为下一个 testcase 保持环境干净
    for (ll d : active_divs) {
        cnt_divisor[d] = 0;
    }
}

void solve() {
    ll n, m;
    cin >> n >> m;
    vec.clear();
    fill(used, used + n + 1, false);
    fill(cnt_gcd, cnt_gcd + n + 1, 0);

    for (ll i = 0; i < n; i++) {
        ll x;
        cin >> x;
        vec.push_back(make_pair(x, i + 1));
    }

    shuffle(vec.begin(), vec.end(), mt19937(random_device()()));
    cal();

    vector<ll> ans;
    for (ll step = 0; step < 2; step++) {
        set<pair<ll, ll>> pq;
        for (ll i = 0; i < n; i++) {
            if (cnt_gcd[i] != 0 && !used[i])
                pq.insert(make_pair(cnt_gcd[i], i));
        }
        if (pq.empty()) break;

        auto f = *pq.begin();
        pq.erase(pq.begin());
        ll minn = 0x3f3f3f3f3f3f3f3f, mini = -1;
        used[f.second] = true;

        for (ll j = 0; j < n; j++) {
            if (!used[j] && gcd(vec[j].first, vec[f.second].first) == 1 && cnt_gcd[j] < minn) {
                minn = cnt_gcd[j];
                mini = j;
            }
        }

        if (mini == -1) {
            used[f.second] = false;
            break;
        }

        used[mini] = true;
        ans.push_back(vec[f.second].second);
        ans.push_back(vec[mini].second);

        for (ll j = 0; j < n; j++) {
            if (!used[j]) {
                if (gcd(vec[f.second].first, vec[j].first) == 1) cnt_gcd[j]--;
                if (gcd(vec[mini].first, vec[j].first) == 1) cnt_gcd[j]--;
            }
        }
    }

    if ((ll)ans.size() < 4) {
        cout << "0\n";
        return;
    }
    for (ll i = 0; i < 4; i++) {
        cout << ans[i] << " ";
    }
    cout << "\n";
}

int main() {
    // 关闭同步流以加速 cin/cout
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init_sieve(); // 核心：程序启动时预处理出全部的 mu 值和有效因子

    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
