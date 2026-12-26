### 题意

给定两个正整数 $n,m$，

求长度为 $n$ 的正整数数组 $a_0,a_1,\ldots,a_{n-1}$ 的个数，

要求每一项均不超过 $m$，且对所有 $0\le i<n-1$，都有 $a_i\mid a_{i+1}$。

输入一行两个整数 $n,m$，满足 $1\le n,m\le 2\times 10^5$。

输出满足条件的数组个数，对 $998244353$ 取模。

### 题解

### 转化为有序乘积分解

当 $n=1$ 时，唯一的一项可以取 $1$ 到 $m$ 中的任意整数，答案为 $m$。下面只考虑 $n\ge 2$。

令相邻两项的比值为

$$b_i=\frac{a_i}{a_{i-1}},\qquad 1\le i<n.$$

由整除条件可知，每个 $b_i$ 都是正整数。记这些比值的乘积为

$$t=\prod_{i=1}^{n-1}b_i,$$

则末项为 $a_{n-1}=a_0t$。

因为所有比值至少为 $1$，原数组单调不减，只需保证末项不超过 $m$，就能保证每一项都不超过 $m$。

固定一组乘积为 $t$ 的比值后，首项 $a_0$ 可以取 $1$ 到 $\lfloor m/t\rfloor$，共有 $\lfloor m/t\rfloor$ 种选择。设 $f(t)$ 表示把 $t$ 写成 $n-1$ 个正整数的有序乘积的方案数，因子允许为 $1$，则答案为

$$\boxed{\operatorname{ans}=\sum_{t=1}^{m}f(t)\left\lfloor\frac{m}{t}\right\rfloor}.$$

### 计算每个质因子的贡献

设 $t$ 的质因数分解为

$$t=\prod_{j=1}^{r}p_j^{e_j}.$$

对于其中一个质因子 $p^e$，需要将它的 $e$ 个指数分配到 $n-1$ 个有序因子中。设分配到各个因子中的指数为 $x_1,x_2,\ldots,x_{n-1}$，则

$$x_1+x_2+\cdots+x_{n-1}=e,\qquad x_i\ge 0.$$

由隔板法，方案数为

$$c_e=\binom{e+n-2}{n-2}=\binom{e+n-2}{e}.$$

不同质因子的指数分配相互独立，因此

$$f(t)=\prod_{j=1}^{r}c_{e_j},\qquad f(1)=1.$$

令 $k=n-2$，组合数可以按下面的递推预处理：

$$c_0=1,\qquad c_e=c_{e-1}\cdot(k+e)\cdot e^{-1}\pmod{998244353}.$$

因为 $2^{18}>2\times 10^5$，所需指数最大为 $17$。

代码预处理到 $20$ 即可，其中 $e^{-1}$ 用模快速幂计算。

### 用线性筛维护质因子信息

为了避免对每个整数重新分解质因数，在线性筛中维护三个数组：

- $p[i]$：$i$ 的最小质因子。
- $\operatorname{cnt}[i]$：$p[i]$ 在 $i$ 的质因数分解中的指数。
- $\operatorname{pw}[i]=p[i]^{\operatorname{cnt}[i]}$：$i$ 中包含的完整最小质因子幂。

筛到质数 $i$ 时，初始化

$$p[i]=i,\qquad \operatorname{cnt}[i]=1,\qquad \operatorname{pw}[i]=i.$$

在线性筛中，用质数 $v$ 生成 $w=i\cdot v$。此时 $v$ 是 $w$ 的最小质因子：

- 若 $v\mid i$，则指数增加 $1$，令 $\operatorname{cnt}[w]=\operatorname{cnt}[i]+1$、$\operatorname{pw}[w]=\operatorname{pw}[i]\cdot v$，并结束当前内层循环。
- 若 $v\nmid i$，则 $v$ 在 $w$ 中只出现一次，令 $\operatorname{cnt}[w]=1$、$\operatorname{pw}[w]=v$。

筛完后，对于每个 $i\ge 2$，将它的完整最小质因子幂去掉。

剩余部分与该质因子幂互质，所以可以直接递推：

$$\boxed{f(i)=f\left(\frac{i}{\operatorname{pw}[i]}\right)\cdot c_{\operatorname{cnt}[i]}\pmod{998244353}}.$$

由于 $i/\operatorname{pw}[i]<i$，按 $i$ 从小到大计算即可。最后代入求和式得到答案。

例如 $n=3,m=4$ 时，需要把 $t$ 分成两个有序因子，有 $f(1),f(2),f(3),f(4)=1,2,2,3$，因此

$$\operatorname{ans}=1\cdot4+2\cdot2+2\cdot1+3\cdot1=13.$$

### 正确性

每个合法数组唯一确定其首项及相邻比值；

反过来，每组乘积为 $t$ 的正整数比值，配合一个不超过 $\lfloor m/t\rfloor$ 的正整数首项，也唯一确定一个合法数组，因此求和式不重不漏。

对于固定的 $t$，隔板法准确计算每个质因子的指数分配方案，不同质因子的选择相互独立，故 $f(t)=\prod c_{e_j}$。

线性筛正确维护完整最小质因子幂，每次递推恰好提取其中一个质因子的贡献，因此能正确计算所有 $f(t)$，最终得到的答案正确。

### 复杂度

线性筛中每个合数只生成一次，之后计算所有 $f(i)$ 和累加答案也只需各遍历一次。

组合数仅预处理 $20$ 项，在本题固定模数下为常数开销，因此总时间复杂度为 $O(m)$，空间复杂度为 $O(m)$。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N=2e5+10,mod=998244353;
int n,m,k,tot,p[N],cnt[N],pw[N],pr[N];
ll c[25],f[N],ans;

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int main(){
    scanf("%d%d",&n,&m);
    if(n==1){
        printf("%d\n",m);
        return 0;
    }
    k=n-2;
    for(int i=2;i<=m;++i){
        if(!p[i]){
            p[i]=i;
            cnt[i]=1;
            pw[i]=i;
            pr[++tot]=i;
        }
        for(int j=1;j<=tot;++j){
            int v=pr[j];
            if(1ll*i*v>m)break;
            int w=i*v;
            p[w]=v;
            if(i%v==0){
                cnt[w]=cnt[i]+1;
                pw[w]=pw[i]*v;
                break;
            }
            else{
                cnt[w]=1;
                pw[w]=v;
            }
        }
    }
    c[0]=1;
    for(int i=1;i<=20;++i){
        c[i]=c[i-1]*(k+i)%mod;
        c[i]=c[i]*modpow(i,mod-2,mod)%mod;
    }
    f[1]=1;
    for(int i=2;i<=m;++i){
        f[i]=f[i/pw[i]]*c[cnt[i]]%mod;
    }
    for(int i=1;i<=m;++i){
        ans=(ans+f[i]*(m/i))%mod;
    }
    printf("%lld\n",ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2115591640249263251)
