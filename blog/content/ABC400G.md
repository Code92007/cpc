### 题目

![原文配图](https://picx.zhimg.com/v2-3fa888a9b8f29f0d7856430dcaf6c318_r.jpg?source=d16d100b)

### 思路来源

错解不优idea

[JPRS Programming Contest 2026#1 (AtCoder Beginner Contest 442) G. Lightweight Knapsack（小权重经典背包问题）](https://zhuanlan.zhihu.com/p/1998567026386556285)

群友的口胡

gpt反例

### 题解

是几个经典题的X合一，但是不熟练的话，很容易想不出来

**先想想k=n/2、只有两维时怎么做，尝试简化问题**

首先想到的是**错解不优**，

**就是把原约束max(xi+xj,yi+yj)，弱化成允许选偶数个xi、偶数个yi，**

所有情况下取max，是能覆盖到原约束的最优解的，只是不知道怎么划分的而已

然后每个数要么选x要么选y，

那可以dp[0/1/2/3]表示前面的数都选了的时候，剩一个x/剩一个y/剩一个x且剩一个y，

每次要么加一位没有的，要么消一位已经有的，最后答案是dp[0]

这个可以开成dp[8]做三维，但是k<n/2就不会了

中间想到过只有两维选k<n/2是否能反悔贪心，

假设都选的是x，然后翻成y，但是两个两个反悔不了，就放弃了

然后在群友的点拨下把剩下一半补上了

**先按max(x,y,z)排降序，贪心，先把前2k个取上**，

但是此时可能会出现y选了奇数个，z选了奇数个，需要各弃掉1个，再选更小的x的两个的情况

举例：

k=2，三元组为 (100,0,0),(100,0,0),(0,100,0),(0,0,100),(99,0,0),(98,0,0),(0,2,2)

前2k是(100,0,0),(100,0,0),(0,100,0),(0,0,100)，

此时需要弃掉(0,100,0),(0,0,100)，选(99,0,0),(98,0,0)

因为xyz本质对称，所以，不在前2k个的x最大、y最大、z最大的还需要各取两个，参与这个过程

**整体思路就是大范围贪心、小范围背包，**

先把2k个都贪心上，然后对于临界处的几个用背包微调，

当然因为参与微调的只有几个，爆搜也可以

这里采用[之前这个题](https://zhuanlan.zhihu.com/p/1998567026386556285)学习的Starsilk的写法，用回退背包+背包微调

1.对于前面已经选的2k个，枚举是回退掉选的这个数，逆向背包，还是不退掉这个数仅换维，

由于有个数不变的情况，所以开了个辅助数组

2. 对于后面没选的n-2k个，枚举选这个数的哪维，正向背包

是更通用的写法，就避免了一大堆复杂的讨论

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10,K=4;
int t,n,k,a[N][3],mx[N],op[N],id[N];
void upd(ll &x,ll y){
    x=max(x,y);
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;++i){
            mx[i]=0;
            id[i]=i;
            for(int j=0;j<3;++j){
                scanf("%d",&a[i][j]);
                mx[i]=max(mx[i],a[i][j]);
                if(mx[i]==a[i][j])op[i]=1<<j;
            }
        }
        sort(id+1,id+n+1,[&](int x,int y){
            return mx[x]>mx[y];
        });
        vector<vector<ll>>f(K,vector<ll>(8,-1e18));
        int b=0,m=2*k;
        ll sum=0;
        for(int i=1;i<=m;++i){
            int p=id[i];
            b^=op[p];
            sum+=mx[p];
        }
        f[K-1][b]=sum;
        for(int i=1;i<=m;++i){
            int p=id[i];
            auto g=f;
            for(int j=0;j<K;++j){
                for(int k=0;k<8;++k){
                    if(f[j][k]<0)continue;
                    if(j-1>=0)upd(g[j-1][k^op[p]],f[j][k]-mx[p]);
                    for(int l:{0,1,2}){
                        upd(g[j][k^op[p]^(1<<l)],f[j][k]-mx[p]+a[p][l]);
                    }
                }
            }
            f=g;
        }
        for(int i=m+1;i<=n;++i){
            int p=id[i];
            for(int j=K-2;j>=0;--j){
                for(int k=0;k<8;++k){
                    if(f[j][k]<0)continue;
                    for(int l:{0,1,2}){
                        upd(f[j+1][k^(1<<l)],f[j][k]+a[p][l]);
                    }
                }
            }
        }
        printf("%lld\n",f[K-1][0]);
    }
    return 0;
}
```

### 补充

一开始正向背包部分写了个假的，ac53wa9，

是因为后半部分只考虑了最大属性，后面改成三维都试试就对了

![原文配图](https://picx.zhimg.com/v2-5ea06553f12546f5fa6ffaa3b8990dc5_r.jpg?source=d16d100b)

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2103328616713024540)
