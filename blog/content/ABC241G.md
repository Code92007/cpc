## 题目

有 $N$ 名选手进行单循环赛，每两名选手恰好比赛一次，每场比赛必定有一名胜者和一名败者，没有平局。

目前已经进行了 $M$ 场比赛。每条记录给出 $W_i,L_i$，表示选手 $W_i$ 战胜了选手 $L_i$。

可以任意安排剩余比赛的结果。求哪些选手有可能在比赛结束后，胜场数**严格大于其他所有选手**，成为唯一冠军。

按照编号从小到大输出；如果没有符合条件的选手，输出空行。

数据范围：

- $2\le N\le 50$。
- $0\le M\le \dfrac{N(N-1)}2$。
- 每对选手最多有一条已结束比赛的记录。

### 思路来源

gpt

### 题解

### 1. 枚举冠军，假设他的剩余比赛全部获胜

枚举选手 $i$，判断他能否成为唯一冠军。

如果存在一种方案使 $i$ 成为唯一冠军，那么将他在未结束比赛中的败场全部改成胜场后，他的胜场只会增加，其他人的胜场只会减少。因此，他仍然是唯一冠军。

所以，可以直接假设 $i$ 在剩余比赛中全部获胜。

设 $\operatorname{lose}[j]$ 为选手 $j$ 已经输掉的场数。选手 $i$ 在上述假设下的最终胜场数为：

$$W=N-1-\operatorname{lose}[i].$$

为了让 $i$ 成为唯一冠军，其他所有选手的最终胜场数都必须不超过 $W-1$。

若 $W=0$，直接排除 $i$。因为 $N\ge 2$，至少有一场比赛，其胜者的最终胜场数至少为 $1$。

这里要区分两个量：

- $\operatorname{win}[j]$：选手 $j$ **已经获得**的胜场数。
- $N-1-\operatorname{lose}[j]$：选手 $j$ **最多可能获得**的最终胜场数。

如果某个 $j\ne i$ 已经满足 $\operatorname{win}[j]\ge W$，那么 $i$ 一定不能成为唯一冠军。但是，不能因为 $j$ 的“最多可能胜场”达到 $W$ 就排除 $i$，因为剩余比赛可以安排成 $j$ 输。

### 2. 把胜场分配转化为最大流

每场比赛恰好产生一个胜场。我们用一单位流量表示一个胜场，并限制每名选手能够获得的胜场数。

```text
源点 S → 选手点 → 比赛点 → 汇点 T
```

对于胜者已经确定的比赛，可以省略比赛点，直接从对应的选手点向汇点连边。

设 $P_j$ 表示选手 $j$。定义他的最终胜场上限：

$$\operatorname{cap}[j]= \begin{cases} W,&j=i,\\ \min\bigl(N-1-\operatorname{lose}[j],W-1\bigr),&j\ne i. \end{cases}$$

其中，$N-1-\operatorname{lose}[j]$ 是选手 $j$ 自身的胜场上限，$W-1$ 是唯一冠军条件要求的上限。

### 选手的胜场上限

对每名选手 $j$，连边：

$$S\rightarrow P_j,\qquad \text{容量为 }\operatorname{cap}[j].$$

从 $S$ 流入 $P_j$ 的流量，就表示选手 $j$ 的最终胜场数。

### 已经结束的比赛

对于已知选手 $u$ 战胜选手 $v$ 的比赛，连边：

$$P_u\rightarrow T,\qquad \text{容量为 }1.$$

这个胜场只能分配给已经确定的胜者 $u$。

### 候选人参与的未结束比赛

对于选手 $i$ 参与的每一场未结束比赛，按照“剩余全胜”的假设，连边：

$$P_i\rightarrow T,\qquad \text{容量为 }1.$$

这场比赛的胜场必须分配给 $i$。

### 其他未结束比赛

对于两名选手 $u,v$ 之间尚未结束、且双方都不是 $i$ 的比赛，新建比赛点 $G_{u,v}$，连边：

$$P_u\rightarrow G_{u,v},\qquad \text{容量为 }1,$$

$$P_v\rightarrow G_{u,v},\qquad \text{容量为 }1,$$

$$G_{u,v}\rightarrow T,\qquad \text{容量为 }1.$$

比赛点向汇点最多流出一单位流量；当这条边满流时，就表示这场比赛恰好选择了一名胜者。流量从 $P_u$ 进入，就表示 $u$ 获胜；从 $P_v$ 进入，就表示 $v$ 获胜。

### 3. 最大流为什么要达到总比赛数

记总比赛数为：

$$C=\frac{N(N-1)}2.$$

上述建图为**每一场比赛**都保留了一条容量为 $1$ 的入汇边：胜者确定的比赛直接连向 $T$，胜者未定的比赛则由比赛点连向 $T$。

因此，所有入汇边的容量之和恰好为 $C$。

当最大流等于 $C$ 时，这些边全部满流，也就意味着每场比赛都分配到了一个胜场。选手点受源点容量限制，保证其他人的最终胜场数都不超过 $W-1$。

同时，选手 $i$ 的已获胜场加上他的全部未赛场次恰好是 $W$，它们都通过 $P_i\rightarrow T$ 的边被固定下来，所以选手 $i$ 最终恰好获得 $W$ 场胜利。

于是：

$$\boxed{\operatorname{maxflow}(S,T)=C\iff i\text{ 可以成为唯一冠军}}$$

这也解释了原代码为什么判断最大流是否等于 $N(N-1)/2$，而不是只和未结束比赛的场数比较：

**原代码把已经结束的比赛也放进了网络。**

### 4. 与“源点 → 比赛 → 选手 → 汇点”的关系

也可以按照另一种方向建图：先固定选手 $i$ 的剩余比赛全部获胜，只给其他未结束比赛建立比赛点。

设这些比赛共有 $X$ 场，其他选手 $j$ 当前已有 $\operatorname{win}[j]$ 个胜场，则他至多还能赢：

$$\operatorname{up}[j]=W-1-\operatorname{win}[j].$$

若某个上限为负，直接判定不可行。否则连边：

- $S\rightarrow G_{u,v}$，容量为 $1$。
- $G_{u,v}\rightarrow P_u$、$G_{u,v}\rightarrow P_v$，容量均为 $1$。
- $P_j\rightarrow T$，容量为 $\operatorname{up}[j]$。

此时判断最大流是否等于 $X$。这个模型只分配剩余胜场，因此选手容量需要扣掉已经获得的胜场。

两种建图都正确。下面的代码保留前一种，也就是原代码的建模方式。

### 5. 正确性证明

固定当前枚举的选手 $i$，并设 $W=N-1-\operatorname{lose}[i]$。

**必要性。** 如果 $i$ 能成为唯一冠军，根据第 1 节的结论，可以令他在剩余比赛中全部获胜，最终得到 $W$ 个胜场。此时其他选手的胜场数至多为 $W-1$，也不会超过其自身的最多可能胜场。对于每场比赛，从源点经过它的胜者点，再经过对应的入汇边流入汇点，就得到一个大小为 $C$ 的合法流。

**充分性。** 如果存在大小为 $C$ 的流，因为所有容量都是整数，Dinic 得到的流也是整数。所有入汇边都满流，因此每场尚未确定胜者的比赛，都恰好从两名选手中的一人获得一单位流量，可以据此确定比赛结果。已结束比赛的胜者保持不变，$i$ 的剩余比赛全部获胜。选手 $i$ 最终获得 $W$ 个胜场，其他人至多获得 $W-1$ 个胜场，所以 $i$ 是唯一冠军。

综上，最大流判定充要。枚举所有选手后，即可得到全部答案。

### 6. 复杂度分析

每次建图的点数、边数均为 $O(N^2)$，最大流值不超过 $C=O(N^2)$。

原代码通过 `level[u]=-1` 剪去同一轮分层图中已经无法增广的节点。按整容量下至多 $O(N^2)$ 次有效增广、每次至多扫描 $O(N^2)$ 条边作保守估计，一次最大流为 $O(N^4)$，枚举所有选手后的最大流总耗时为 $O(N^5)$。这是一个较松的上界。

网络本身需要 $O(N^2)$ 空间。原代码还使用了固定大小的 `vis[maxn][maxn]` 数组，因此实现的空间占用为 $O(\mathrm{maxn}^2+\mathrm{maxm})$；每次枚举清空 `vis`，另需计入总计 $O(N\cdot\mathrm{maxn}^2)$ 的初始化时间。

### 代码

```cpp
#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<map>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int maxn=2600;
const int maxm=10*maxn;
int level[maxn],ans[maxn],c;
int head[maxn],cnt;
bool vis[maxn][maxn];
int t,n,m,now[maxn];
int ss,ee;
struct node{int u,v;}f[maxm];
struct edge{int v,nex;ll w;}e[maxm];
vector<int>res;
void init()
{
    cnt=0;
    memset(head,-1,sizeof head);
}
void add(int u,int v,ll w)
{
    e[cnt].v=v;
    e[cnt].w=w;
    e[cnt].nex=head[u];
    head[u]=cnt++;
}
void add2(int u,int v,ll w,bool op)//是否为有向图
{
    add(u,v,w);
    add(v,u,op?0:w);
}
bool bfs(int s,int t)
{
    queue<int>q;
    memset(level,0,sizeof level);
    level[s]=1;
    q.push(s);
    while(!q.empty())
    {
        int x=q.front();
        q.pop();
        if(x==t)return 1;
        for(int u=head[x];~u;u=e[u].nex)
        {
            int v=e[u].v;ll w=e[u].w;
            if(!level[v]&&w)
            {
                level[v]=level[x]+1;
                q.push(v);
            }
        }
    }
    return 0;
}
ll dfs(int u,ll maxf,int t)
{
    if(u==t)return maxf;
    ll ret=0;
    for(int i=head[u];~i;i=e[i].nex)
    {
        int v=e[i].v;ll w=e[i].w;
        if(level[u]+1==level[v]&&w)
        {
            ll MIN=min(maxf-ret,w);
            w=dfs(v,MIN,t);
            e[i].w-=w;
            e[i^1].w+=w;
            ret+=w;
            if(ret==maxf)break;
        }
    }
    if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
    return ret;
}
ll Dinic(int s,int t)
{
    ll ans=0;
    while(bfs(s,t))
        ans+=dfs(s,INF,t);
    return ans;
}
int main()
{
    scanf("%d%d",&n,&m);
    ss=n*n+n+1;ee=n*n+n+2;
    for(int j=1;j<=m;++j)
    {
        scanf("%d%d",&f[j].u,&f[j].v);
    }
    for(int i=1;i<=n;++i)
    {
        init();
        memset(vis,0,sizeof vis);
        for(int j=1;j<=n;++j)
        {
            now[j]=n-1;
        }
        for(int j=1;j<=m;++j)
        {
            add2(n*n+f[j].u,ee,1,1);
            //printf("n*n+f[j].u->ee:(%d,%d)\n",f[j].u,ee);
            vis[min(f[j].u,f[j].v)][max(f[j].u,f[j].v)]=1;
            now[f[j].v]--;
        }
        if(!now[i])continue;
        for(int j=1;j<=n;++j)
        {
            if(j!=i)now[j]=min(now[j],now[i]-1);
            if(!now[j])continue;
            add2(ss,n*n+j,now[j],1);
            //printf("ss->n*n+j:(%d,%d)\n",ss,j);
            //printf("i:%d j:%d now:%d\n",i,j,now[j]);
        }
        for(int j=1;j<=n;++j){
            if(j==i){
                for(int k=j+1;k<=n;++k){
                    if(!vis[j][k]){
                        add2(n*n+j,ee,1,1);
                    }
                }
            }
            else{
                for(int k=j+1;k<=n;++k){
                    if(!vis[j][k]){
                        if(k==i){
                            add2(n*n+k,ee,1,1);
                        }
                        else{
                            add2(n*n+j,(j-1)*n+k,1,1);
                            add2(n*n+k,(j-1)*n+k,1,1);
                            add2((j-1)*n+k,ee,1,1);
                        }
                    }
                }
            }
        }
        ll ans=Dinic(ss,ee);
        //printf("i:%d ans:%lld\n",i,ans);
        if(ans==n*(n-1)/2)res.push_back(i);
    }
    int sz=res.size();
    for(int i=0;i<sz;++i){
        printf("%d%c",res[i]," \n"[i==sz-1]);
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2099641838504252461)
