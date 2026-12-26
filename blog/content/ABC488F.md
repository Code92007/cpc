## 题意

有 $N$ 张牌，每张牌独立、等概率地露出正面 $A_i$ 或反面 $B_i$。设桌面上能看到 $X$ 种不同的数字，求 $\mathbb E[X^2]$ 对 $998244353$ 取模的值。范围为 $N\le 2\times 10^5$，所有牌面数字都在 $[1,2N]$ 内。

### 思路来源

gpt

### 题解

### 把平方看成数有序对

如果桌面上出现了 $x$ 种数字，那么从中先选一个、再选一个，允许两次选同一个，一共有 $x^2$ 种选法。

因此，每个有序对 $(u,v)$ 对答案的贡献就是“$u,v$ 都出现”的概率。

令 $I_u$ 表示数字 $u$ 是否出现，则

$$X^2=\left(\sum_u I_u\right)^2=\sum_u I_u+2\sum_{u<v}I_uI_v.$$

直接枚举所有数对需要 $O(N^2)$。但两个数字只有写在同一张牌的两面时，才可能因那张牌的朝向而互相影响。这样的无序数对最多只有 $N$ 个。

### 从“没出现”算概率

记 $q_u=\Pr(u\text{ 没出现})$，$p_u=1-q_u$。初始令每个 $q_u=1$。对于一张两面不同的牌 $(u,v)$，要避开 $u$ 就必须翻出 $v$，所以 $q_u$ 乘 $1/2$，同理 $q_v$ 也乘 $1/2$。各张牌独立，逐张相乘即可。若遇到 $(u,u)$，则 $u$ 必定出现，直接令 $q_u=0$。

考虑两个不同的数字 $u,v$。

- **没有共用的牌。** 决定 $u$ 是否出现的牌，与决定 $v$ 是否出现的牌互不重叠。因此两者独立，同时出现的概率是 $p_up_v$。
- **至少有一张 $(u,v)$。** 无论这张牌怎样翻，至少会露出两者之一，所以两者同时缺席的概率为零。由容斥，同时出现的概率为 $1-q_u-q_v$。而 $p_up_v=(1-q_u)(1-q_v)=1-q_u-q_v+q_uq_v$，所以要从乘积中扣掉 $q_uq_v$。

### 合并贡献

记 $S=\sum_u p_u$，$E$ 为所有两面不同的牌对应的**去重无序数对**。

先取 $S^2$，它给每个有序对都计入了 $p_up_v$，再修正两处。

1. 对角线 $(u,u)$ 应贡献 $p_u$。补上差值 $p_u-p_u^2=p_uq_u$。
2. 每个 $\{u,v\}\in E$ 对应 $(u,v)$ 和 $(v,u)$ 两项，共扣掉 $2q_uq_v$。

于是

$$\boxed{\mathbb E[X^2]=S^2+\sum_u p_uq_u-2\sum_{\{u,v\}\in E}q_uq_v.}$$

重复的牌在两个步骤里作用不同。算 $q_u$ 时每张牌都是一次独立翻面，必须逐张统计。修正数对时，只要有一张 $(u,v)$ 就能保证两者无法同时缺席，所以同一数对只扣一次。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e5+10,mod=998244353,inv2=(mod+1)/2;
int n,u,v,vis[N];
ll no[N],sum,var;
vector<int>e[N];
int main(){
    scanf("%d",&n);
    fill(no+1,no+2*n+1,1);
    for(int i=1;i<=n;++i){
        scanf("%d%d",&u,&v);
        if(u==v){
            no[u]=0;
            continue;
        }
        no[u]=no[u]*inv2%mod;
        no[v]=no[v]*inv2%mod;
        if(u>v)swap(u,v);
        e[u].push_back(v);
    }
    for(int u=1;u<=2*n;++u){
        ll yes=(1-no[u]+mod)%mod;
        sum=(sum+yes)%mod;
        var=(var+yes*no[u])%mod;
        for(auto &v:e[u]){
            if(vis[v]==u)continue;
            vis[v]=u;
            ll sub=2*no[u]*no[v]%mod;
            var=(var-sub+mod)%mod;
        }
    }
    int ans=1ll*(sum*sum+var)%mod;
    printf("%d\n",ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2115223651901620581)
