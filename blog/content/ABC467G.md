### 题目

![原文配图](https://picx.zhimg.com/v2-08625dc069f4d1ee818302e32646f391_r.jpg?source=d16d100b)

### 思路来源

乱搞ac

### 题解

这个和前段时间补的一个树套树（带修主席树）的题很像，

[洛谷P4175 [CTSC2008] 网络管理（树状数组+主席树二分 差分思想）](https://zhuanlan.zhihu.com/p/2053845722349539538)

每个位置维护主席树的值，改的话直接让root[i]对应的子树里的值域里的值对应做+1和-1

然后整体操作在树状数组上进行，每次修改改logn个root，每个root在值域上改logV个点

复杂度O(nlognlogV)，空间和时间都是这么多

查询的时候，树状数组前缀和思想，看成是[1,r]和[1,l-1]两个区间做差

那每个树状数组端点，都对应log个主席树端点，把这2log个端点，

根据加和减的不同，处理到对应addroot和delroot里去

然后按值域在主席树上二分，类似主席树kth，优先往右子树里凑，

如果右子树和还不够再往左子树里凑，

在主席树上往右走或是往左走的时候，得控制让这2\*log个节点一起往这个方向走

主席树里维护的值实际一个是区间的和，一个是这个区间内值的个数，因为要最小化个数

### 代码

```cpp
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
const int N=2e5+10,MAX_NUM=1e9;

int n,q;
int p,w,l,r,val[N];
ll k;

int Lowbit(int now) {
    return now & -now;
}

struct SegmentTree {
    ll sum;
    int cnt, lson, rson;
} sgt[N * 300];
int sgt_cnt,root[N];
int add_cnt, dec_cnt;
int add_root[N], dec_root[N];

void PushUp(int now) {
    sgt[now].sum = sgt[sgt[now].lson].sum + sgt[sgt[now].rson].sum;
    sgt[now].cnt = sgt[sgt[now].lson].cnt + sgt[sgt[now].rson].cnt;
}

void Updata(int num, int w, int &now, int left = 1, int right = MAX_NUM) {
    if (num < left || right < num) return;
    if (!now) now = ++sgt_cnt;
    if (left == right) {
        sgt[now].sum += w*left;
        sgt[now].cnt += w;
        return;
    }
    int mid = (left + right) >> 1;
    Updata(num, w, sgt[now].lson, left, mid);
    Updata(num, w, sgt[now].rson, mid + 1, right);
    PushUp(now);
}

void Change(int p, int w, bool del=1) {
    if(del){
        for (int i = p; i <= n; i += Lowbit(i)) {
            Updata(val[p], -1, root[i]);
        }
    }
    val[p] = w;
    for (int i = p; i <= n; i += Lowbit(i)) {
        Updata(val[p], 1, root[i]);
    }
}

ll GetSum() {
    ll result = 0;
    rep(i, 1, add_cnt) result += sgt[add_root[i]].sum;
    rep(i, 1, dec_cnt) result -= sgt[dec_root[i]].sum;
    return result;
}

ll GetSumRight() {
    ll result = 0;
    rep(i, 1, add_cnt) result += sgt[sgt[add_root[i]].rson].sum;
    rep(i, 1, dec_cnt) result -= sgt[sgt[dec_root[i]].rson].sum;
    return result;
}

int GetCountRight() {
    int result = 0;
    rep(i, 1, add_cnt) result += sgt[sgt[add_root[i]].rson].cnt;
    rep(i, 1, dec_cnt) result -= sgt[sgt[dec_root[i]].rson].cnt;
    return result;
}

void GetRootLeft() {
    rep(i, 1, add_cnt) add_root[i] = sgt[add_root[i]].lson;
    rep(i, 1, dec_cnt) dec_root[i] = sgt[dec_root[i]].lson;
}

void GetRootRight() {
    rep(i, 1, add_cnt) add_root[i] = sgt[add_root[i]].rson;
    rep(i, 1, dec_cnt) dec_root[i] = sgt[dec_root[i]].rson;
}

int QueryKth(ll need, int left = 1, int right = MAX_NUM) {
    if (left == right){
        return (need+left-1)/left;
    }
    int mid = (left + right) >> 1;
    ll sum = GetSumRight();
    int num = GetCountRight();
    if (sum >= need) {
        GetRootRight();
        return QueryKth(need, mid + 1, right);
    }
    GetRootLeft();
    return num + QueryKth(need - sum, left, mid);
}

void op(int pos,int w,int l,int r,ll k) {
    Change(pos,w);
    add_cnt = dec_cnt = 0;
    for (int i = r; i; i -= Lowbit(i)) add_root[++add_cnt] = root[i];
    for (int i = l-1; i; i -= Lowbit(i)) dec_root[++dec_cnt] = root[i];
    //printf("sum:%lld\n",GetSum());
    if (GetSum() < k) {
        puts("-1");
        return;
    }
    printf("%d\n", QueryKth(k));
}

int main(){
    sci(n),sci(q);
    rep(i,1,n){
        sci(val[i]);
        Change(i, val[i], 0);
    }
    rep(i,1,q){
        sci(p),sci(w),sci(l),sci(r);
        scanf("%lld",&k);
        op(p,w,l,r,k);
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2062273632756413601)
