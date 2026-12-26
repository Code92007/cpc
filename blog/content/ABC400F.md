### 题目

![原文配图](https://picx.zhimg.com/v2-2488b05f7b8d8a39badf4d703f6172f8_r.jpg?source=d16d100b)

### 思路来源

gpt

### 题解

相对比较套路的区间dp，但是转移稍微变形了一下，

见到环状，先想着给数组复制成两倍，不然会非常难写，

dplr表示[l,r]都合法的最小代价，

1. 对于l要么是单独改，只染长度为1的区间

2. 要么是和区间内颜色相同的位置p<=r一起改，

但因为先后顺序的问题，此时[l+1,p-1]之间的代价要被重新额外加入，

枚举区间[l,r]内的位置，找到颜色相同的p进行计算即可，

然后还需枚举k，裂成min(dp[l][k]+dp[k+1][r])，

然后发现可以枚举的p和枚举的k可以放在一起，前半部分单独染色，后半部分递归考虑

这个是常规的区间dp不会出现的地方，

复杂度n^3

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
typedef long long ll;
#define sci(a) scanf("%d",&(a))
#define ptlle(a) printf("%lld\n",a)
const int N=803;
int n,c[N],x[N];
ll dp[N][N];
void upd(ll &x,ll y){
    x=min(x,y);
}
int main(){
    sci(n);
    rep(i,1,n){
        sci(c[i]);
        c[i+n]=c[i];
    }
    rep(i,1,n)sci(x[i]);
    rep(len,1,n){
        rep(l,1,2*n-len+1){
            int r=l+len-1;
            dp[l][r]=dp[l+1][r]+1+x[c[l]];
            rep(k,l+1,r){
                if(c[k]==c[l]){
                    upd(dp[l][r],dp[l+1][k-1]+dp[k][r]+k-l);
                }
            }
        }
    }
    ll ans=dp[1][n];
    rep(i,2,n){
        upd(ans,dp[i][i+n-1]);
    }
    ptlle(ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2103316264798119277)
