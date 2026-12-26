### 题目

![原文配图](https://picx.zhimg.com/v2-45481fc33a9d91a355d6298a3e993a76_r.jpg?source=d16d100b)

给一个长为n(n<=10)的小写字母串，

和一个长度为m全是?的未知串，填满未知串有26的m次方种可能性，

问所有情况下，分别按k=0,1,...,n输出，

这些可能的串和输入串的最长公共子序列长度恰好为k的方案数，

答案对998244353取模

### 思路来源

官方题解

### 题解

一开始想着是dp[i][j][k]表示未知串前i，已知串前j，lcs最大是k的方案数，发现没法转移，

例如??和abc，第一个字母填abc都有贡献，但是贡献的位置不一样，

并且一种确定的串如果有多种方案使得lcs=k的话，应该只有第一次达到k的lcs被唯一计数

于是重新考虑什么是不变的量，考虑求lcs的过程，

如果第i个字符和第j个字符相等，dp[i][j]=dp[i-1][j-1]+1，

如果不等，dp[i][j]=max(dp[i-1][j],dp[i][j-1])

这两个式子，可以推导出0<=dp[i][j]-dp[i][j-1]<=1，也就是相邻项最多差1

那么，对于dp[i]这一行来说，要么和上一项相等，要么等于上一项+1，其差分数组只有2的n次方种情况

n=10，所以考虑把lcs这个dp数组的差分数组，用01串整个状压下来，

每次确定一个?填什么的时候暴力去更新这个dp数组

由原来的dp数组转移到新的dp数组，实际就是dp[i-1]转移到dp[i]的过程

在转移的时候枚举最后一个字母填什么， 从而有lcs的两种转移

最后对差分数组求前缀和得到最后一项，实际就是1的个数，

不妨为x，则这种方案是对lcs=x的方案有贡献的

### 代码

```cpp
#include<vector>
#include<map>
#include<array>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
const int N=11,M=105,K=(1<<10)+5,mod=998244353;
int n,m,ans[K];
char s[N];
void add(int &x,int y){
    x=(x+y)%mod;
}
void sol(){
    int up=1<<n;
    vector<int>dp(up,0);
    dp[0]=1;
    rep(i,1,m){
        auto ndp=dp;
        fill(ndp.begin(),ndp.end(),0);
        rep(k,0,up-1){
            if(!dp[k])continue;
            vector<int>f(n+1,0);
            rep(l,0,n-1){
                f[l+1]=f[l]+(k>>l&1);
            }
            rep(j,0,25){
                auto g=f;
                rep(l,0,n-1){//dp[i][j]=max(dp[i-1][j],dp[i][j-1],dp[i-1][j-1]+1) 状压dp[i-1]
                    int w=s[l]-'a';
                    g[l+1]=max(g[l+1],f[l]+(j==w));//dp[i][j]=dp[i-1][j-1]+1
                    g[l+1]=max(g[l+1],g[l]);//dp[i][j]=max(dp[i-1][j],dp[i][j-1])
                }
                int s=0;
                rep(l,0,n-1){
                    int v=g[l+1]-g[l];
                    if(v)s|=(1<<l);
                }
                //printf("k:%d s:%d dp:%d\n",k,s,dp[k]);
                add(ndp[s],dp[k]);
            }
        }
        dp=ndp;
    }
    rep(i,0,up-1){
        add(ans[__builtin_popcount(i)],dp[i]);
    }
    rep(i,0,n){
        printf("%d%c",ans[i]," \n"[i==n]);
    }
}
int main(){
    scanf("%d%d%s",&n,&m,s);
    sol();
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/21079011670)
