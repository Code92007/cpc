## 题意

初始有一个整数 $1$。

每次掷一枚均匀的 $N$ 面骰子，独立地得到 $1$ 到 $N$ 中的一个整数，

并把当前的数乘上它，直到乘积**严格大于** $M$。

求掷骰子次数的期望，最后一次也算在内。

输入一行两个整数 $N,M$，其中 $2\le N\le 10^9$，$1\le M\le 10^9$。

输出期望对 $p=10^9+7$ 取模的结果。

若期望的最简分数为 $P/Q$，则输出 $P\cdot Q^{-1}\bmod p$。

### 思路来源

gpt

### 心得

这个转移有点类似杜教筛，但感觉推式子部分更重要一些，优化部分比较套路

并且因为只有单组查询，所以不需要预处理1-1e5的部分

### 题解

### 1. 当前的数还能乘多大？

假设 $M=12$，当前的数是 $5$ 或 $6$，这两种情况有区别吗？

- 接下来掷出的数的乘积为 $2$ 时，当前的数分别变成 $10$ 和 $12$，都要继续掷。
- 接下来掷出的数的乘积达到 $3$ 或更大时，两边都已经结束了。

所以只要接下来掷出的点数序列相同，两边就一定会在同一轮结束。剩余掷骰次数的期望自然也相同。

一般地，设当前的数为 $a$，之后掷出的数的乘积为 $t$。游戏还在继续，当且仅当

$$at\le M \quad\Longleftrightarrow\quad t\le \left\lfloor\frac{M}{a}\right\rfloor.$$

因此，已知当前的数是 $a$，就相当于**重新从 $1$ 开始玩，把上限换成 $\lfloor M/a\rfloor$**。

设 $f(x)$ 表示从 $1$ 开始，直到乘积严格大于 $x$ 所需的掷骰次数的期望。答案就是 $f(M)$。特别地，$f(0)=0$，因为初始的 $1$ 已经大于 $0$。

### 2. 掷到 $1$ 怎么办？

当 $x\ge 1$ 时，一定要先掷一次。

假如掷出 $i$，根据上面的结论，剩下的期望就是 $f(\lfloor x/i\rfloor)$。

把所有可能的点数取平均，得到

$$f(x)=1+\frac{1}{N}\sum_{i=1}^{N} f\left(\left\lfloor\frac{x}{i}\right\rfloor\right).$$

这里有一项比较特殊。

掷到 $1$ 时，乘积不变，右边又出现了 $f(x)$。把等式两边同乘 $N$，再把这一项单独写出来。

$$Nf(x)=N+f(x)+\sum_{i=2}^{N} f\left(\left\lfloor\frac{x}{i}\right\rfloor\right).$$

把这个 $f(x)$ 移到左边。再注意到 $i>x$ 时这一掷就结束了，后续贡献为 $f(0)=0$，于是

$$\boxed{ f(x)=\frac{N+\displaystyle\sum_{i=2}^{\min(N,x)} f\left(\left\lfloor x/i\right\rfloor\right)}{N-1} }$$

注意分子里的常数仍然是 **$N$**。即使掷出 $i>x$ 后立刻结束，这一次也已经掷了。

省去的只是后续的期望。

剩下的每一项都满足 $\lfloor x/i\rfloor\le \lfloor x/2\rfloor$，可以直接递归。

比如样例三中 $N=3,M=2$，有

$$f(1)=\frac{3}{2},\qquad f(2)=\frac{3+f(1)}{2}=\frac{9}{4}.$$

### 3. 用整除分块合并相同的转移

当 $N$ 和 $x$ 都很大时，逐个枚举点数还是太慢。

以 $N=10,x=12$ 为例，把求和中的各项列出来。

| 掷出的点数 i | 新上限 \lfloor 12/i\rfloor | 对求和的贡献 |
| --- | --- | --- |
| 2 | 6 | f(6) |
| 3 | 4 | f(4) |
| 4 | 3 | f(3) |
| 5,6 | 2 | 2f(2) |
| 7,8,9,10 | 1 | 4f(1) |

开头讨论的 $5$ 和 $6$ 就落在同一块里。**知道一块的左端点 $l$，怎样直接找到右端点 $r$？**

令 $q=\lfloor x/l\rfloor$。从 $l$ 开始往右走，商只会减小或保持不变，所以要让商仍等于 $q$，只需保证它不小于 $q$，即

$$\left\lfloor\frac{x}{i}\right\rfloor\ge q \quad\Longleftrightarrow\quad i\le\left\lfloor\frac{x}{q}\right\rfloor.$$

骰子最多掷出 $N$，所以这一块的右端点为

$$r=\min\left(N,\left\lfloor\frac{x}{q}\right\rfloor\right).$$

这一整块只需累加一次 $(r-l+1)f(q)$，然后跳到 $r+1$。

比如从 $l=5$ 开始，$q=2$，算出 $r=6$，下一块就从 $7$ 开始。

此时 $q=1$，虽然 $12$ 除以 $7$ 到 $12$ 的商都是 $1$，但骰子只有 $10$ 面，所以这一块到 $10$ 就结束了。

### 4. 为什么记忆化就够了？

即使分了块，不同的递归分支也会算到同一个状态。

比如从 $12$ 出发，先除以 $2$ 再除以 $3$，和直接除以 $6$，都会算到 $f(2)$。

回到状态的含义。假设已经掷出的数的乘积是 $d$，那么剩下的上限就是 $\lfloor M/d\rfloor$。

再掷出一个 $i$，乘积变为 $di$。

无论是把剩下的上限除以 $i$，还是用原上限 $M$ 直接除以 $di$，得到的新上限都一样。

$$\left\lfloor\frac{\lfloor M/d\rfloor}{i}\right\rfloor =\left\lfloor\frac{M}{di}\right\rfloor.$$

所以递归中出现的所有状态，都是 **$M$ 除以某个正整数得到的整除商**。

这样的商有多少个？令 $B=\lfloor\sqrt M\rfloor$。

- 当 $d\le B$ 时，除数只有 $B$ 种。
- 当 $d>B$ 时，商不超过 $B$，正的商至多有 $B$ 种。

因此只会算到 $O(\sqrt M)$ 个不同的正状态。

即使 $M=10^9$，也最多只有 $2\times 31622=63244$ 个。

用 `unordered_map` 记录已经算过的 $f(x)$，下次遇到时直接返回即可。

这也是本题和杜教筛相似的地方。两者都递归求解形如 $f(\lfloor x/i\rfloor)$ 的子问题，用整除分块合并相同的商，再用记忆化避免重复计算。本题的递推式直接来自期望方程，不需要用到狄利克雷卷积。

### 复杂度

把上面统计商的办法用在 $x$ 上，可知计算一次 $f(x)$ 最多枚举 $O(\sqrt x)$ 个块。小状态的分块数也更少，所以要把各个状态的开销分别加起来。

- 对于 $x\le B$ 的状态，最多有 $B$ 个，每个最多花 $O(\sqrt B)$，总计 $O(B\sqrt B)=O(M^{3/4})$。
- 对于 $x>B$ 的状态，一定有 $x=\lfloor M/d\rfloor$ 且 $d\le B$。这部分的总分块数至多为下式的常数倍。

$$\sum_{d=1}^{B}\sqrt{\frac{M}{d}} =\sqrt M\sum_{d=1}^{B}\frac{1}{\sqrt d} \le 2\sqrt M\sqrt B =O(M^{3/4}).$$

其中的不等式可以用裂项求和得到。由

$$\frac{1}{\sqrt d}\le \frac{2}{\sqrt d+\sqrt{d-1}}=2(\sqrt d-\sqrt{d-1}),$$

两边从 $d=1$ 加到 $B$，右边中间各项恰好抵消，只剩下 $2\sqrt B$。

按哈希表单次操作平均 $O(1)$ 计算，**期望时间复杂度为 $O(M^{3/4})$，空间复杂度为 $O(\sqrt M)$**。

### 代码

每个状态都除以同一个 $N-1$，且 $1\le N-1<p$，所以只需预先用快速幂求一次逆元。

代码中 `sum` 对应递推式的分子，初值为 $N$。

当 $x=1$ 时循环不会执行，自然得到 $f(1)=N/(N-1)$。

```cpp
#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
int n,m,inv;
unordered_map<int,int> dp;

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int f(int x){
    auto it=dp.find(x);
    if(it!=dp.end())return it->second;

    int sum=n;
    for(int l=2,r;l<=min(n,x);l=r+1){
        int q=x/l;
        r=min(n,x/q);
        sum=(sum+1ll*(r-l+1)*f(q))%mod;
    }
    return dp[x]=1ll*sum*inv%mod;
}

int main(){
    scanf("%d%d",&n,&m);
    inv=modpow(n-1,mod-2,mod);
    printf("%d\n",f(m));
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2118819400006497081)
