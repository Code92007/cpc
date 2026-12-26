### 题目

![原文配图](https://pic1.zhimg.com/v2-31ad36721e16320e517b11d552711788_r.jpg?source=d16d100b)

### 思路来源

starsilk

### 题解

自己的做法是，先按性价比排序，即按w/v排降序，贪心选直到不能选

然后把选中的部分里，权值为1的最后3个、权值为2的最后3个、权值为3的最后3个吐出来不选

（因为可能有1+3替换2+2这种）

对余下的权值c和剩下的物品做01背包即可，复杂度大概是O(n\*20\*20)吧

补一个starsilk的写法，感觉常数更低，能适用w[i]更略微大一点的情况，也很简洁

先贪心地选，直到不能选，

used[i]记录一下每种用了多少个，把物品分成两堆，一堆是用过的，一堆是没用过的

此时c最多可能剩2，然后考虑dp微调，

先吐出一些物品，求把选的值吐掉若干个（吐出的重量实际不超过6）时对应的最大价值，类似回退背包

然后再加回一些没选的物品，求把没选的那部分新纳入（纳入的重量实际不超过8）时对应的最大价值

最后答案一定会落在微调的这几个重量之间

### 代码

```cpp
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
#define fi first
#define se second
#define pb push_baused
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
const int N=2e5+10;
const ll INF=1e18;
struct Item{
    ll v,w,k;
    friend bool operator<(Item a,Item b){
        return a.v*b.w>b.v*a.w;
    }
}a[N];
int n;
ll c,dp[9],used[N],res,ans;

int main(){
    scanf("%d%lld",&n,&c);
    rep(i,0,n-1){
        scanf("%lld%lld%lld",&a[i].w,&a[i].v,&a[i].k);
    }
    sort(a,a+n);
    res=0;
    bool all=true;
    rep(i,0,n-1){
        ll d=min(a[i].k,c/a[i].w);
        res+=d*a[i].v;
        c-=d*a[i].w;
        used[i]=d;
        if(d!=a[i].k){
            all=false;
            break;
        }
    }
    if(all){
        printf("%lld\n",res);
        return 0;
    }
    rep(i,0,8) {
        dp[i]=-INF;
    }
    dp[8-c]=res;
    rep(i,0,n-1){
        rep(j,0,8){
            rep(t,1,used[i]){
                if(j-t*a[i].w<0) break;
                dp[j-t*a[i].w]=max(dp[j-t*a[i].w],dp[j]-t*a[i].v);
            }
        }
    }
    rep(i,0,n-1){
        per(j,8,0){
            rep(t,1,a[i].k-used[i]){
                if(j+t*a[i].w>8) break;
                dp[j+t*a[i].w]=max(dp[j+t*a[i].w],dp[j]+t*a[i].v);
            }
        }
    }
    ans=-INF;
    rep(i,0,8) {
        ans=max(ans,dp[i]);
    }
    printf("%lld\n",ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/1998567026386556285)
