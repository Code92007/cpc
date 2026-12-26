### 题目

![原文配图](https://picx.zhimg.com/v2-353102639388c1621d41f7e2123ad6bb_r.jpg?source=d16d100b)

### 思路来源

[tiger2005](https://www.zhihu.com/question/1953083007440250728/answer/1953148963365561420)

[学习笔记/DP：wqs 二分概述](https://www.cnblogs.com/godmoo/p/18999521)

原题链接：<https://codeforces.com/contest/802/problem/O>

### 题解

![原文配图](https://picx.zhimg.com/v2-aa6043092126e04e958c8f697169cb9d_720w.jpg?source=d16d100b)

这个题相比cf原题，就是把限制x=m时输出f(x)，改成了限制f(x)<=m时输出x，其他是一模一样的

懒得画图了，直接从思路来源wqs二分的博客里摘了一张图

如果记f(x)为出题+验题总共x道题的最小代价，f(x)构成了一个下凸包折线，如图所示

具体凸性证明可以参考思路来源tiger2005提到的部分

然后考虑wqs二分，二分斜率k时，固定斜率为k对凸壳做一条切线，切线交y轴于某一点，

记切线为y=kx+b，则与y轴的交点即为(0,b)，求出b后，加回kx即可求得折线上的点

先令每个曲线上的点的f(x)减去kx，也就是对应每新出一道题代价减去k，

这样实际等效于，在联立y=f(x)和y=kx+b时，将其转换为联立y=f(x)-kx和y=b

根据贪心求得的最小截距b，一定是切线交y轴的点，

可以对应画一下图，

记固定斜率为k的直线与折线相交时，其与y轴的交点(0,b')，

固定斜率为k的直线与折线相切时，其与y轴的交点(0,b)，一定有b'>=b

所以，最小的截距b一定是切线时对应的截距

求出b后，加回kx，即为切点f(x)，其中x是出题数，f(x)是最小代价

求出切点(x,f(x))后，如果f(x)<=m则往右二分，否则往左二分

对于二分的斜率k，与折线上相邻两端点构成的直线的斜率相同时，

也就是直线重合的情形，此时这一条折线对应的b是相同的，

但是由于f(x)=kx+b，钦定选x小的那一个时，f(x)更小，选起来更优

这样做的时候，如果最后答案恰好是所有题都选，也就是答案是折线上的最后一个点

那么此时，你二分的斜率得至少比最大斜率要大，

才能切到最后一个点（不然在直线重合的时候，会选到倒数第二个点）

所以，需要对二分上界r加1，对应代码中的mx1+mx2+1

然后考虑怎么贪心，求得固定斜率下的b值，需要反悔贪心，

加入第i天之后，对应两种操作，

1. 要么是验题人将之前的某次验题放在今天进行，也就是反悔贪心，

维护一个已选验题代价大根堆，被反悔弃掉的不会再后面再被选了

2. 要么是出题人选择在前i天中选择没有出题的一天出题，然后验题人在第i天验题

那么维护一个未选出题小根堆（注意出题代价是提前减过k的），选出最小代价的出，在第i天验

比较二者代价，哪个小取哪个，

相同时让x尽可能小，也就是选第一种，反悔验题操作的决策

### 代码（update on 2025.10.08）

代码是在官网还没出的时候写的

在评论区的提醒下，

去官网交了一发，原来的代码确实wa了

想了想发现是没考虑多点共线的情况，

比如，a、b、c三点共线，a合法，c不合法，

此时直线斜率是ac直线的斜率，

原来的代码会直接输出位于左下的点，即a点，

但是b点也有可能是答案，得判一下剩余代价还够不够

在这条斜率为k的直线上，每多选一个，总代价增加k

代码已更新

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,ll> P;
const int N=5e5+10;
int n,a[N],b[N],c[N],mx1,mx2;
ll m;
priority_queue<int,vector<int>,greater<int> >qa; // 还没出的题
priority_queue<int>qb; // 已经验的题
P cal(int k){
    int x=0;
    ll gx=0;
    while(!qa.empty())qa.pop();
    while(!qb.empty())qb.pop();
    for(int i=1;i<=n;++i){
        c[i]=a[i]-k;
        qa.push(c[i]);
        ll cost1=(qb.empty()?0:b[i]-qb.top());
        ll cost2=qa.top()+b[i];
        if(min(cost1,cost2)<0){
            if(cost1<=cost2){//反悔贪心，换成更小的验题，gx相等时出题数更少更优
                qb.pop();
                qb.push(b[i]);
                gx+=cost1;
            }
            else{//新增一题，出题+验题
                qa.pop();
                qb.push(b[i]);
                x++;
                gx+=cost2;
            }
        }
    }
    //printf("k:%d x:%d fx:%lld\n",k,x,gx+1ll*k*x);
    return P(x,gx+1ll*k*x);
}
int main(){
    scanf("%d%lld",&n,&m);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        mx1=max(mx1,a[i]);
    }
    for(int i=1;i<=n;++i){
        scanf("%d",&b[i]);
        mx2=max(mx2,b[i]);
    }
    int l=0,r=mx1+mx2+1;
    while(l<=r){
        int mid=(r-l)/2+l;
        if(cal(mid).second>m)r=mid-1;
        else l=mid+1;
    }
    int ans=cal(r).first;
    if(ans>0 && ans<n){
        ans+=(m-cal(r).second)/r;
    }
    printf("%d\n",ans);
    return 0;
}
/*
-4 -3
3  2

-4 -4
3  3
*/
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/1956313109221343654)
