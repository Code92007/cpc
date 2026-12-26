### 题目

![原文配图](https://picx.zhimg.com/v2-544cfb4db660c2540e165ffe877666fd_r.jpg?source=d16d100b)

### 思路来源

官方题解

### 题解

头一次不会做575分的题，结果是类欧

赛中看出来是类欧了，但是不会转化成下取整的式子，实际转化很简单

问了一下deepseek怎么用类欧做，ds也把式子化对了，只wa四个点，改一下判一下a=0和b=0的情况就过了

说明这个题还是很板的

![原文配图](https://picx.zhimg.com/v2-0f8782e4b0f152ae0895435c75d1c888_r.jpg?source=d16d100b)

贴下官方题解，转化成 额外限制条件 左边下取整<=右边下取整之后，

又因为本身式子的约束，左边不下取整>=右边不下取整，所以左边下取整-右边下取整恒>=0，

又因为k<M，二者不下取整的值相差最多1，所以下取整之后相差最多也就是1

也就是说下取整作差这个式子只能取{0,1}，我们要统计的是等于0的情况有多少个，

所以直接统计[0,n-1]里有多少个式子是等于1的，然后用n减去即可，

最后就是贴下类欧f的板子

### 代码

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll floor_sum(ll a, ll b, ll c, ll n) {
    if (n < 0) return 0;
    if (a < 0) {
        ll a2 = -a, b2 = -b;
        return -floor_sum(a2, b2 - c + 1, c, n);
    }
    if (b < 0) {
        ll k = (-b + c - 1) / c;
        return floor_sum(a, b + k * c, c, n) - k * (n + 1);
    }
    if (a == 0) {
        return (n + 1) * (b / c);
    }
    if (a >= c || b >= c) {
        return floor_sum(a % c, b % c, c, n) + n * (n + 1) / 2 * (a / c) + (n + 1) * (b / c);
    }
    ll m = (a * n + b) / c;
    return n * m - floor_sum(c, c - b - 1, a, m - 1);
}

void solve() {
    ll N, M, A, B;
    cin >> N >> M >> A >> B;
    ll L = min(N, M);

    // 特判 A=0
    if (A == 0) {
        ll r = B % M;
        ll ans = min(L, r);
        cout << ans << "\n";
        return;
    }

    // 一般情况
    ll p = floor_sum(A, B, M, L - 1) - floor_sum(A - 1, B - 1, M, L - 1);
    ll ans = L - p;
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2001472680046646143)
