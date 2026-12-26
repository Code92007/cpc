### 题目

[QOJ #15322 - Round screws](https://qoj.ac/problem/15322)

- 关键词：线性 DP、DP 优化、值域分块、高低位拆分、异或

给定长度为 $n$ 的非负整数序列 $a$，定义

$$V_a=a_1+a_n+\sum_{i=1}^{n-1}(a_i\oplus a_{i+1}).$$

一次操作可以选择一个位置，把该位置改成任意非负整数，代价为 $C$。设一共操作了 $p$ 次，操作后的序列为 $a'$，要求最小化

$$pC+V_{a'}.$$

数据范围：

$$2\le n\le 10^5,\qquad 0\le a_i<2^{18},\qquad 0\le C<2^{19},$$

多组数据的 $n$ 之和不超过 $2\times 10^5$。

### 思路来源

gpt

### 题解

### 1. 给序列补两个零

令

$$a_0=a_{n+1}=0.$$

因为 $0\oplus x=x$，原来的序列价值可以统一写成

$$V_a=\sum_{i=0}^{n}(a_i\oplus a_{i+1}).$$

这样，开头的 $a_1$、结尾的 $a_n$ 和中间相邻项的异或都变成了同一种边权。两个哨兵只是为了描述边界，不允许修改，也不产生操作费用。

### 2. 修改一个位置等价于删去这个位置

异或可以看作带权汉明距离。逐个二进制位考虑可得

$$x\oplus z\le (x\oplus y)+(y\oplus z).$$

原因是：如果 $x,z$ 的某一位不同，那么从 $x$ 经过 $y$ 到 $z$ 时，这一位至少要变化一次；

如果这一位相同，右边的贡献也不可能为负。

更一般地，对于任意一条数值链

$$x=b_0,b_1,\ldots,b_k=y,$$

都有

$$\sum_{t=0}^{k-1}(b_t\oplus b_{t+1})\ge x\oplus y.$$

假设位置 $j$ 和 $i$ 保留原值，而中间的 $i-j-1$ 个位置全部被修改。它们形成的异或链至少贡献 $a_j\oplus a_i$。

这个下界一定能取到：把所有中间元素都改成 $a_j$ 即可，此时只有最后一条边产生 $a_j\oplus a_i$ 的贡献。

因此，修改一段连续元素后，这些元素在异或路径中可以直接删去，只留下左右两个没有修改的端点。问题变成：

> 选择哪些原位置保留，其余位置支付 $C$ 后删除；相邻保留位置 $j,i$ 之间再支付 $a_j\oplus a_i$。

### 3. 朴素 DP

定义

$$dp_i=\text{处理到位置 }i\text{，并保留 }a_i\text{ 时的最小总代价}.$$

这里把两个哨兵也看作必选位置，并令 $dp_0=0$。若上一个保留的位置是 $j<i$，则：

- 中间 $i-j-1$ 个位置被修改，费用为 $(i-j-1)C$；
- 两个保留值之间的异或贡献为 $a_j\oplus a_i$。

所以

$$\boxed{ dp_i=\min_{0\le j<i} \left(dp_j+(i-j-1)C+(a_i\oplus a_j)\right) }$$

最终答案是 $dp_{n+1}$。

当 $i=n+1$ 时，式中的 $i-j-1=n-j$ 恰好是最后一个保留位置之后被修改的真实元素数量，不会给哨兵收费。

直接枚举 $j$ 的复杂度是 $O(n^2)$，无法通过。

### 4. 先把下标从转移中拆出去

整理转移式：

$$\begin{aligned} dp_i &=\min_{j<i}\left(dp_j+(i-j-1)C+(a_i\oplus a_j)\right)\\ &=(i-1)C+\min_{j<i}\left(dp_j-jC+(a_i\oplus a_j)\right). \end{aligned}$$

对于相同的值 $v=a_j$，历史位置 $j$ 对未来的区别只剩下 $dp_j-jC$。可以定义

$$F_v=\min_{j:a_j=v}(dp_j-jC),$$

于是

$$dp_i=(i-1)C+\min_v\left(F_v+(a_i\oplus v)\right).$$

值域大小是 $2^{18}$。每次枚举整个值域仍然需要 $O(n2^{18})$，但现在瓶颈已经完全转移到了值域上，可以利用 18 位这一特殊限制继续优化。

### 5. 把值域拆成高 9 位和低 9 位

令

$$B=2^9=512.$$

任意值 $x<2^{18}$ 都可以唯一写成

$$x=x_HB+x_L,\qquad 0\le x_H,x_L<B,$$

其中 $x_H$ 是高 9 位，$x_L$ 是低 9 位。高低位互不重叠，因此

$$x\oplus y =B(x_H\oplus y_H)+(x_L\oplus y_L).$$

对于当前值 $a_i=hB+l$，如果固定历史值的高 9 位为 $H$，低 9 位记为 $L$，这一部分的最优转移是

$$\min_L\left(F_{HB+L}+(L\oplus l)\right)+B(H\oplus h).$$

定义二维数组

$$G_{H,q}=\min_{0\le L<B}\left(F_{HB+L}+(L\oplus q)\right).$$

这里 $q$ 表示未来查询值的低 9 位。于是转移变成

$$\boxed{ dp_i=(i-1)C+ \min_{0\le H<B} \left(G_{H,l}+B(H\oplus h)\right) }$$

查询时只需枚举历史值的高 9 位 $H$，共 512 种。

### 如何插入一个新状态

算出 $dp_i$ 后，位置 $i$ 可以作为以后转移的上一个保留位置。记

$$w=dp_i-iC,\qquad a_i=hB+l.$$

它只会影响高位为 $h$ 的那一行。枚举未来查询的低位 $q$，执行

$$\boxed{ G_{h,q}\gets \min\left(G_{h,q},\ w+(l\oplus q)\right) }$$

同样只需 512 次更新。

这就是本题的值域分块：不是对下标分块，而是把 $2^{18}$ 的值拆成两个 $2^9$ 的部分。

查询时枚举高位，插入时枚举低位，用 $2^{18}$ 的空间把单次转移降到 $O(2^9)$。

### 6. 初始化与执行顺序

初始哨兵满足

$$a_0=0,\qquad dp_0=0,\qquad dp_0-0\cdot C=0.$$

它的高低位都是 0，所以初始化

$$G_{0,q}=q\qquad(0\le q<B),$$

因为 $0+(0\oplus q)=q$。其余位置设为无穷大。

随后依次处理 $i=1,2,\ldots,n+1$：

1. 先用当前的 $G$ 查询 $dp_i$，此时数组中只包含 $j<i$ 的状态；
2. 如果 $i\le n$，再把位置 $i$ 插入 $G$；
3. 对于 $i=n+1$，令 $a_{n+1}=0$，只查询不插入，所得 $dp_{n+1}$ 就是答案。

“先查询、后插入”保证转移严格来自 $j<i$。

### 7. 正确性证明

### 引理一

若两个保留位置为 $j<i$，而中间位置全部被修改，则这段异或和的最小值为 $a_j\oplus a_i$。

**证明：**

异或距离满足三角不等式，任何连接 $a_j$ 和 $a_i$ 的数值链的异或和都不少于 $a_j\oplus a_i$。

把中间所有值都改为 $a_j$ 时可以恰好达到这个下界。引理得证。

### 引理二

朴素转移

$$dp_i=\min_{j<i}\left(dp_j+(i-j-1)C+(a_i\oplus a_j)\right)$$

正确计算了保留位置 $i$ 时的最小代价。

**证明：**

任取一种以 $i$ 为最后保留位置的方案，设它的上一个保留位置为 $j$。

两者之间恰有 $i-j-1$ 个位置被修改；

由引理一，它们之间的最小异或贡献为 $a_j\oplus a_i$，所以该方案的最优代价正是转移式中的对应项。

反过来，每个转移项都可以通过把中间值全部改为 $a_j$ 实现。

因此对所有 $j$ 取最小值既不会漏解，也不会得到不可实现的值。引理得证。

### 引理三

数组 $G$ 给出的优化转移与朴素转移等价。

**证明：**

对任意历史位置 $j$，把 $a_j$ 拆成高位 $H$ 和低位 $L$。它对当前 $a_i=hB+l$ 的贡献为

$$(dp_j-jC)+(L\oplus l)+B(H\oplus h).$$

对于固定的 $H$，前两项关于所有低位 $L$ 的最小值按定义就是 $G_{H,l}$；再枚举全部高位 $H$，就覆盖了所有历史值，也就覆盖了所有 $j<i$。因此优化式与朴素式取到完全相同的最小值。引理得证。

### 定理

算法输出的 $dp_{n+1}$ 等于题目要求的最小总代价。

**证明：**

由引理二，朴素 DP 正确；

由引理三，高低位拆分没有改变任何转移的最小值。

零哨兵把原式中的首项、末项完整地转成异或边，并且 $dp_{n+1}$ 已包含最后一段被修改元素的费用。

因此算法输出的就是原问题的最优解。定理得证。

### 8. 复杂度分析

每个位置查询 512 个高位，并更新 512 个低位：

- 单组时间复杂度：$O(n\cdot 2^9+2^{18})$；
- 空间复杂度：$O(2^{18})$，二维数组约占 2 MiB。

其中 $O(2^{18})$ 是每组数据初始化数组的开销。

若记完整值域为 $V=2^{18}$，也可以写成 $O(n\sqrt V+V)$ 时间、$O(V)$ 空间。

### 9. 容易出错的地方

1. 必须同时加入 $a_0=a_{n+1}=0$。只加一个哨兵会漏掉原式中的 $a_1$ 或 $a_n$。
2. 拆下标后维护的是 $dp_j-jC$，查询外部加的是 $(i-1)C$，两个偏移不要写错。
3. 每个位置必须先查询、后插入，否则会错误地允许 $j=i$。
4. 右哨兵只用于最后一次查询，不需要插入，也不能为它计算修改费用。
5. dp\_i-iC 可能为负数，最终答案和中间状态也可能超过 32 位，必须使用 long long。
6. 本题分的是值域的二进制高低位，不是按数组下标做普通分块。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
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
const int N=1e5+10,M=(1<<18)+5;
const ll INF=0x3f3f3f3f3f3f3f3fll;
int t,n,c,a[N];
ll dp[N],g[M];
//dp[i]=min(dp[i],dp[j]+(i-j-1)*c+(ai^aj),1<=j<i)
////dp[i]=min(dp[i],dp[j]-(j+1)*c+i*c+(ai^aj),1<=j<i)
ll sol(){
    memset(g,INF,sizeof g);
    memset(dp,INF,sizeof dp);
    a[0]=0;
    a[++n]=0;
    dp[0]=0;
    g[0]=-c;
    int bit=1<<9,mask=(1<<9)-1;
    for(int i=0;i<bit;++i){
        g[i]=g[0]+i;
    }
    rep(i,1,n){
        int high=a[i]>>9,low=a[i]&mask;
        for(int j=0;j<bit;++j){
            int highxor=high^j,val=(j<<9)|low;
            dp[i]=min(dp[i],1ll*i*c+g[val]+(highxor<<9));
        }
        for(int j=0;j<bit;++j){
            int lowxor=low^j,val=(high<<9)|j;
            g[val]=min(g[val],dp[i]-1ll*(i+1)*c+lowxor);
        }
    }
    return dp[n];
}
int main(){
    sci(t);
    while(t--){
        sci(n),sci(c);
        rep(i,1,n)sci(a[i]);
        printf("%lld\n",sol());
    }
    return 0;
}
/*
3
4 4
1 4 5 6
8 6
6 6 6 1 1 6 6 6
6 7
1 7 2 6 3 5
*/
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2088289967881589864)
