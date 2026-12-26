## 题目

自己根据题目描述，让gpt造了个可提交的链接：[U726163 红色主导](https://www.luogu.com.cn/problem/U726163)

upd：qoj出比赛链接了，<https://qoj.ac/contest/4071/problem/20029>

### 题解

## 1. 二维前缀差

对每个位置定义

$$x_i=a_i-b_i,\qquad y_i=a_i-c_i,$$

以及前缀差

$$X_i=\sum_{j=1}^i x_j,\qquad Y_i=\sum_{j=1}^i y_j,$$

其中 $(X_0,Y_0)=(0,0)$。

区间 $[l,r]$ 是 R 主导区间，当且仅当

$$X_r-X_{l-1}\ge0,\qquad Y_r-Y_{l-1}\ge0.$$

### 2. 只需考虑等号边界

每个位置对两个差的贡献都不小于 $-1$。

若一个 R 主导区间同时满足

$$R>G,\qquad R>B,$$

则两个差至少都是 $1$。只要它的左边还有位置，向左多包含一个位置后，两个差仍然非负，所以扩展后的区间仍然 R 主导。

考察一种最优划分中的某个计分区间：

- 若它左边相邻的是不计分区间，就把该区间最右边的一位并入当前计分区间，得分严格增加，产生矛盾；
- 若它左边相邻的也是计分区间，就将两个区间合并。两个 R 主导区间合并后仍然 R 主导，得分不变，并可继续向左讨论。

因此，总能找到一种最优划分，使每个不从位置 $1$ 开始的计分区间至少满足一个等号：$R=G$ 或 $R=B$。

对于以 $i$ 结尾、在 $t$ 之后开始的区间 $[t+1,i]$，需要考虑的情况只有：

1. $t=0$，且 $X_i\ge0,Y_i\ge0$；
2. $X_t=X_i$ 且 $Y_t\le Y_i$，对应 $R=G\ge B$；
3. $Y_t=Y_i$ 且 $X_t\le X_i$，对应 $R=B\ge G$。

这一步把一般的二维偏序查询降成了两类“第一维相等、第二维做前缀”的一维查询。

### 3. 动态规划

令 $dp[i]$ 表示前 $i$ 个位置的最大得分。若最后一个位置不计分，可以从 $dp[i-1]$ 转移。

若最后一个计分区间为 $[t+1,i]$，转移值为

$$dp[t]+i-t=i+(dp[t]-t).$$

所以对每个相同的 $X$，需要支持：

- 按 $Y$ 插入权值 $dp[t]-t$；
- 查询所有 $Y_t\le Y_i$ 的最大权值。

再对每个相同的 $Y$ 对称地维护一套结构，按 $X$ 查询前缀最大值。

此外，若 $X_i\ge0$ 且 $Y_i\ge0$，整个前缀 $[1,i]$ 可以直接贡献 $i$。

于是转移为

$$dp[i]=\max\left\{ dp[i-1], i\ [X_i\ge0\land Y_i\ge0], i+\max_{X_t=X_i,Y_t\le Y_i}(dp[t]-t), i+\max_{Y_t=Y_i,X_t\le X_i}(dp[t]-t) \right\}.$$

### 4. 分组 Fenwick 树

所有前缀坐标都可以预先得到。把点按相同的 $X$ 分组，每组将出现过的 $Y$ 排序，并建立维护最大值的 Fenwick 树；对称地再按相同的 $Y$ 分组一次。

$n$ 达到 $10^6$，不能为每个可能坐标各建立一个 `vector`。标程先统计每组长度，再把所有组的坐标和 Fenwick 数组放进连续的一维数组中。两套结构的总元素数都是 $O(n)$。

### 5. 正确性说明

由第 2 节的扩展与合并论证，存在一种最优划分，其中每个计分区间要么从位置 $1$ 开始，要么满足 $R=G$ 或 $R=B$。第 3 节的三类转移分别且完整地覆盖了这些情况；$dp[i-1]$ 覆盖位置 $i$ 不计分的情况。因此按 $i$ 递增计算得到的 $dp[i]$ 始终是前 $i$ 位的最优得分，最终答案为 $dp[n]$。

### 6. 复杂度

每个前缀点在两套 Fenwick 树中各更新和查询一次。

时间复杂度为 $O(n\log n)$，空间复杂度为 $O(n)$。

### 7. 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,M=2e6+10,INF=0x3f3f3f3f;
struct BIT{
	int n;
    vector<int>tr;
	void init(int _n){
        n=_n;
        tr.resize(n+1);
        fill(tr.begin(),tr.end(),-INF);
	}
	void upd(int x,int v){
		for(int i=x;i<=n;i+=i&-i)
		tr[i]=max(tr[i],v);
	}
	int ask(int x){
		int ans=-INF;
		for(int i=x;i;i-=i&-i)
		ans=max(ans,tr[i]);
		return ans;
	}
}trg[M],trb[M];
int n,r,g,b,rg[N],rb[N];
vector<int>x[M],y[M];
int main(){
    scanf("%d",&n);
    rg[0]=rb[0]=n;
    for(int i=1;i<=n;++i){
        scanf("%d%d%d",&r,&g,&b);
        rg[i]=rg[i-1]+r-g;
        rb[i]=rb[i-1]+r-b;
        x[rg[i]].push_back(rb[i]);
        y[rb[i]].push_back(rg[i]);
    }
    for(int i=0;i<=2*n;++i){
        trg[i].init(x[i].size());
        trb[i].init(y[i].size());
        sort(x[i].begin(),x[i].end());
        sort(y[i].begin(),y[i].end());
    }
    int ans=0;
    for(int i=1;i<=n;++i){
        int tmp=ans;
        if(rg[i]>=n && rb[i]>=n)tmp=i;
        auto &vec1=x[rg[i]];
        int p1=lower_bound(vec1.begin(),vec1.end(),rb[i])-vec1.begin()+1;
        int w1=trg[rg[i]].ask(p1);
        tmp=max(tmp,i+w1);
        auto &vec2=y[rb[i]];
        int p2=lower_bound(vec2.begin(),vec2.end(),rg[i])-vec2.begin()+1;
        int w2=trb[rb[i]].ask(p2);
        tmp=max(tmp,i+w2);
        trg[rg[i]].upd(p1,tmp-i);
        trb[rb[i]].upd(p2,tmp-i);
        ans=tmp;
    }
    printf("%d\n",ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2080130150474184333)
