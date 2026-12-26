### 题目

![原文配图](https://picx.zhimg.com/v2-9c02b0e24495b21871db334d157de0fa_r.jpg?source=d16d100b)

### 思路来源

官方题解、蔡光代码

### 题解

![原文配图](https://pica.zhimg.com/v2-87c3afd532337e1dcff5a31de0923ea7_r.jpg?source=d16d100b)

treap板子题，考虑用平衡树treap维护，

从左到右考虑每个ai，插入一个新的点(i,ai)的时候，需要给历史上所有>=ai的点都+ai，小于的点不处理

所以，每次加入一个新点的时候，先将树split成<ai的一棵和>=ai的一棵，

然后对>=ai的这棵的树根打+ai的标记，再将两棵树和这一个新点合并成一棵树，

最后dfs一遍全树，将所有标记下放，得到每个点的答案

treap的优先级是随机的，保证了全局复杂度，

优先级、打标记、pushdown、pushup、merge、split的部分也都是板子

基本就insert和dfs的部分要写一写，主要是要想到用平衡树维护

这个题由于权值很分散，且权值在处理过程中动态变化，无法被离散化，所以很难用线段树写

### 代码

```cpp
#include <bits/stdc++.h>

using namespace std;

using u64 = unsigned long long;
using u32 = unsigned;
using i64 = long long;
using i32 = signed;

template <i32 MOD>
u32 down(u32 x) { return x >= MOD ? x - MOD : x; }

template <i32 MOD>
struct MInt {
    u32 x;
    MInt () : x(0) {}
    MInt (u32 x) : x(x) {}
    friend MInt operator+(MInt a, MInt b) { return down<MOD>(a.x + b.x); }
    friend MInt operator-(MInt a, MInt b) { return down<MOD>(a.x - b.x + MOD); }
    friend MInt operator*(MInt a, MInt b) { return 1ULL * a.x * b.x % MOD; }
    friend MInt operator/(MInt a, MInt b) { return a * ~b; }
    friend MInt operator^(MInt a, i64 b) {
        MInt ans = 1;
        while (b) {
            if (b & 1) ans = ans * a;
            a = a * a;
            b /= 2;
        }
        return ans;
    }
    friend MInt operator~(MInt a) { return a ^ (MOD - 2); }
    // friend MInt operator~(MInt a) { return MInt(INV::inv(a.x)); }
    friend std::istream &operator>>(std::istream &in, MInt &a) { return in >> a.x; }
    friend std::ostream &operator<<(std::ostream &out, MInt a) { return out << a.x; }
    friend MInt operator-(MInt a) { return down<MOD>(MOD - a.x); }
    friend MInt &operator+=(MInt &a, MInt b) { return a = a + b; }
    friend MInt &operator-=(MInt &a, MInt b) { return a = a - b; }
    friend MInt &operator*=(MInt &a, MInt b) { return a = a * b; }
    friend MInt &operator/=(MInt &a, MInt b) { return a = a / b; }
    friend MInt &operator^=(MInt &a, long long b) { return a = a ^ b; }
    friend bool operator==(MInt a, MInt b) { return a.x == b.x; }
    friend bool operator!=(MInt a, MInt b) { return !(a == b); }
    friend bool operator<(MInt a, MInt b) { return a.x < b.x; }
};

const i32 MOD = 998244353;
using Z = MInt<MOD>;

mt19937_64 mrand(chrono::steady_clock().now().time_since_epoch().count());

struct Node {
    Node *l = nullptr;
    Node *r = nullptr;
    i64 val = 0;
    int st = 0;
    int sz = 1;
    int prio = 0;
    i64 add = 0;
    bool tag = 0;

    Node(){}
    Node (int _st, i64 _val) : st(_st), val(_val) {
        prio = mrand();

    }
    void pushup() {
        sz = 1;
        if (l != nullptr) sz += l->sz;
        if (r != nullptr) sz += r->sz;
    }

    void pushdown() {
        if (tag) {
            std::swap(l, r);
            if (l != nullptr) l->tag ^= 1;
            if (r != nullptr) r->tag ^= 1;
            tag = false;
        }
        if (add != 0) {
            if (l != nullptr) {
                l->val += add;
                l->add += add;
            }
            if (r != nullptr) {
                r->val += add;
                r->add += add;
            }
            add = 0;
        }
    }


} pool[1 << 23];

struct Treap {
    int idx = 0;

    Node* root = nullptr;
    Node* newnode(int st, i64 val) {
        pool[++idx] = Node(st, val);
        return &pool[idx];
    }

    int siz(Node *cur) {
        return cur == nullptr ? 0 : cur->sz;
    }


    std::pair<Node*, Node*> split(Node *cur, i64 val) {
        if (cur == nullptr) return {nullptr, nullptr};
        cur->pushdown();
        if (cur->val < val) {
            auto tmp = split(cur->r, val);
            cur->r = tmp.first;
            cur->pushup();
            return {cur, tmp.second};
        } else {
            auto tmp = split(cur->l, val);
            cur->l = tmp.second;
            cur->pushup();
            return {tmp.first, cur};
        }
    }

    Node* merge(Node *sm, Node *bg) {
        if (sm == nullptr) return bg;
        if (bg == nullptr) return sm;

        sm->pushdown();
        bg->pushdown();

        if (sm->prio < bg->prio) {
            sm->r = merge(sm->r, bg);
            sm->pushup();
            return sm;
        } else {
            bg->l = merge(sm, bg->l);
            bg->pushup();
            return bg;
        }
    }

    void insert(int st, i64 x) {
        auto [left, right] = split(root, x);

        if (right != nullptr) {
            right->val += x;
            right->add += x;
        }

        Node* now = newnode(st, x);

        root = merge(left, merge(now, right));
    }

    void dfs(Node* cur, vector<i64>& ans) {
        if (cur == nullptr) return;
        cur->pushdown();
        dfs(cur->l, ans);
        ans[cur->st] = cur->val;
        dfs(cur->r, ans);
    }

    void clear() {
        idx = 0;
        root = nullptr;
    }
} T;

void solve() {
    int n;
    cin >> n;

    vector<i64> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    T.clear();

    for (int i = 1; i <= n; i++) {
        T.insert(i, a[i]);
    }

    vector<i64> ans(n + 1);
    T.dfs(T.root, ans);

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " \n"[i == n];
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2003994131131814542)
