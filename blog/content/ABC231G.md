### 题目

![原文配图](https://pic1.zhimg.com/v2-f87e4f50ec4168654b74fffd57553a2b_r.jpg?source=d16d100b)

https://atcoder.jp/contests/abc231/tasks/abc231\_g

$n(n\leq 10^3)$ 个盒子，每个盒子初始有 $a_{i}$ 个球，

$k(k\leq 10^9)$ 次机会，每次等概率选取一个盒子，往里放入一个球，

$k$ 次操作后记每个盒子的球盒数是 $b_{i}$ ，则最终分数为 $\prod_{i=1}^{n}b_{i}$

求所有情况下，最终分数的期望

### 思路来源

官方题解

### 题解

![原文配图](https://picx.zhimg.com/v2-12dba743193514884e217887c09d8a42_r.jpg?source=d16d100b)

https://atcoder.jp/contests/abc231/editorial/3089

翻译一下它这个官方题解

记期望为 $E(X)$ ，答案是 $E(\prod_{i=1}^{n}(X_{i}+A_{i}))$

由于 $n$ 个操作的对称性， $n$ 次选了 $n$ 个位置之后的期望等于将这 $n$ 个位置重排成有序时的期望

$n$ 个乘积项，每项要么取 $A_{i}$ 要么取 $X_{i}$ ，展开可得，

$E(\prod_{i=1}^{n}(X_{i}+A_{i}))=\sum_{n=0}^{N}S_{N,n}(A_{1},...,A_{N})E(\prod_{i=1}^{N-n}X_{i})$

其中， $S_{N,n}(A_{1},...,A_{N})$ 表示在 $(A_{1},...,A_{N})$ 恰取 $n$ 项时的乘积之和，

对于前半部分 $S_{N,n}(A_{1},...,A_{N})$ ，可以用 $O(n^2)$ 朴素dp来求，

$dp[i][j]$ 表示前 $i$ 项恰取了 $j$ 项时乘积之和，

每次要么取要么不取，有 $dp[i+1][j]=dp[i][j]+dp[i][j-1]*a[i+1]$

也可以考虑生成函数意义，每次要么这项没取，对乘积贡献1，要么取，贡献 $a_{i}$

即 $\prod_{i=1}^n(1+a_{i}*x)$ ，可用分治NTT优化到 $O(n(logn)^2)$

对于后半部分 $E(\prod_{i=1}^nX_{i})$ ，

把 $X_{i}$ 看成是一个 $1*k$ 的向量，若第 $j$ 次操作里取第 $i$ 项记为 $1$ ，否则为 $0$ ，

$E(\prod_{i=1}^nX_{i})=E(\prod_{i=1}^n(X_{i1}+X_{i2}+...+X_{ik}))$ ，

考虑展开，即每个括号内取一项后得到乘积，对所有乘积求和

可以看成是一个 $n$ 行 $k$ 列的矩阵，每一行取一项，

若存在两项在同一列，贡献为 $0$ ，因为一次操作只能选一个位置，

否则每次选中一个位置的概率是 $\frac{1}{N}$ ， $n$ 行选出这样 $n$ 个位置的概率为 $(\frac{1}{N})^n$

第一行有 $k$ 种选法，第二行有 $k-1$ 种，以此类推，选法有 $\prod_{i=1}^n(k+1-i)$ ，

总期望 $E(\prod_{i=1}^{n}X_{i})=\prod_{i=1}^n(k+1-i)(\frac{1}{N})^n$ ，

可 $O(n)$ 递推求出 $n$ 从 $0$ 到 $N$ 的每一项

总复杂度 $O(n^2)$ ，若采用分治NTT则 $O(n(logn)^2)$

### 代码

```cpp
#include<bits/stdc++.h>+
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
using namespace std;
const int N=1e3+10,mod=998244353;
int n,k,a[N],dp[N][N],f[N],inv,ans;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
void add(int &x,int y){
    x=(x+y)%mod;
}
int main(){
    scanf("%d%d",&n,&k);
    rep(i,1,n){
        scanf("%d",&a[i]);
    }
    dp[0][0]=1;
    rep(i,0,n-1){
        rep(j,0,i){
            add(dp[i+1][j],dp[i][j]);
            add(dp[i+1][j+1],1ll*dp[i][j]*a[i+1]%mod);
        }
    }
    inv=modpow(n,mod-2,mod);
    rep(i,0,n){
        //printf("i:%d dpni:%d\n",i,dp[n][i]);
        if(i==0)f[i]=1;
        else f[i]=1ll*f[i-1]*inv%mod*(k+1-i)%mod;
        add(ans,1ll*dp[n][n-i]*f[i]%mod);
    }
    printf("%d\n",ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/14748125814)
