## 题意

给定一棵 $n$ 个点的树，每个点有一个权值 $a_i$。

每次询问给出 $x,k$，临时删除点 $x$ 及其相连的边，对剩下的**每个连通块取内部第 $k$ 小的点权**，将这些值相加。

大小不足 $k$ 的连通块贡献为 $0$。

每次询问相互独立，重复权值按出现次数参与排名。

输入第一行为 $n,q$，第二行为 $n$ 个点权，接下来 $n-1$ 行给出树边，最后 $q$ 行给出询问 $x,k$。

其中 $2\le n,q\le 10^5$，$1\le a_i\le 10^9$，$1\le x,k\le n$。

对于每次询问，输出一行答案。答案可能超过 32 位整数范围，需要使用 `long long`。

### 思路来源

gpt

### 心得

感觉难点主要在于想到，用dfs序合并来解决这类问题，想到这步后，后面的将会非常套路

看到这个题的题解的时候，回想到了[cf1904E](https://blog.csdn.net/Code92007/article/details/134917826)，也是部分删点，也是dfs序、连通块

只不过1904E后半部分是合并多个连通块求直径

而本题是需要针对若干连通块求第k大，

难点主要在其中一种情况，如何将前缀和后缀拼接后求第k大，

但其实根据主席树可加性，用前缀和做差把三棵主席树拼一起就可以了

### 题解

### 连通块对应 DFS 序区间

将树以 $1$ 为根，记 $dfn_u$ 为点 $u$ 的 DFS 序，$sz_u$ 为其子树大小。点 $u$ 的整棵子树对应连续区间

$$I_u=[dfn_u,dfn_u+sz_u-1].$$

删除点 $x$ 后，每个相邻点恰好对应一个连通块：

- 如果相邻点 $v$ 是 $x$ 的儿子，这个连通块就是 $v$ 的子树，对应区间 $I_v$，大小为 $sz_v$。
- 如果相邻点是 $x$ 的父亲，这个连通块就是整棵树去掉 $x$ 的子树，对应区间 $[1,n]\setminus I_x$，大小为 $n-sz_x$。

因此，只要支持 DFS 序区间及其补集的第 $k$ 小，就能求出单个连通块的贡献。

### 主席树求第 k 小

将所有点权离散化，按 DFS 序依次插入主席树。

记 $rt_i$ 表示 DFS 序前 $i$ 个点的权值频次，$rt_0$ 表示空集合。

对于子树对应的区间 $[l,r]$，其权值频次由

$$rt_r-rt_{l-1}$$

表示。

对于整棵树去掉区间 $[l,r]$，其权值频次由

$$rt_n+rt_{l-1}-rt_r$$

表示。这里的加减是对相同值域区间内的出现次数进行加减，不需要实际合并或分裂线段树。

代码将两种情况统一成 `query(x,y,z,k)`，查询频次组合 $x+y-z$ 的第 $k$ 小。

查询子树时传入 $(rt_r,rt_0,rt_{l-1})$，查询补集时传入 $(rt_n,rt_{l-1},rt_r)$。

每次下降时，计算左半值域内的总出现次数 $s$。

如果 $k\le s$，进入左儿子；否则进入右儿子，并令 $k\gets k-s$。

到达叶子后，还原离散化前的权值即可，单次查询复杂度为 $O(\log n)$。

### 询问记忆化与块大小过滤

对于同一个 $x$，相同的 $k$ 对应相同答案。

将询问按 $x$ 分组，再按 $k$ 排序，相同的 $(x,k)$ 只计算一次，后面的询问直接复用结果。

另外，将 $x$ 的所有相邻点按对应连通块大小从大到小排序。

计算一个新的 $k$ 时，依次查询这些块；

遇到第一个大小不足 $k$ 的块，就可以结束枚举，因为后面的块也都没有贡献。

这两步需要同时使用：

记忆化保证同一个 $k$ 不会反复查询同一个块，大小过滤保证块的查询次数不会超过其点数。

### 复杂度

关键是证明：所有询问中，真正执行的第 $k$ 小查询总数为 $O(q+n\log n)$。

在有根树上，将每个点子树最大的儿子称为重儿子，其余儿子称为轻儿子。

这个划分只用于分析，代码不需要进行树链剖分。

对于每个不同的 $(x,k)$，**父亲方向的块和重儿子对应的块各至多查询一次**，因此这两类查询合计为 $O(q)$。

考虑一条连接 $x$ 与轻儿子 $v$ 的边。对应块的大小固定为 $sz_v$，只有 $1\le k\le sz_v$ 时才会查询它。

由于相同 $(x,k)$ 只计算一次，**这个块总共至多被查询 $sz_v$ 次。**

因此，**轻儿子对应块的总查询次数至多为**

$$\sum_{(x,v)\text{ 为轻边}} sz_v.$$

沿根到任意点的路径，每经过一条轻边，子树大小至少减半，因此最多经过 $O(\log n)$ 条轻边。

将上式按每个点属于多少棵轻儿子子树计数，可得轻儿子总查询次数：

$$\sum_{(x,v)\text{ 为轻边}} sz_v=O(n\log n).$$

所以，全部主席树查询耗时为 $O(n\log^2 n+q\log n)$。

每个不同询问还至多额外检查一个大小不足 $k$ 的块，不影响上述界限。

主席树预处理和邻接表排序耗时为 $O(n\log n)$，询问排序耗时为 $O(q\log q)$。

计入这些排序，代码的总时间复杂度为

$$O\bigl(n\log^2 n+q\log(n+q)\bigr),$$

空间复杂度为 $O(n\log n+q)$。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=1e5+10,M=N*22;
int n,q,m,cnt,a[N],b[N],fa[N],sz[N],dfn[N],id[N],rt[N];
ll ans[N];
vector<int> g[N];
vector<P> ask[N];

struct segtree{
    struct node{
        int l,r,ls,rs,sum;
    }e[M];
    int cnt;
    #define l(p) e[p].l
    #define r(p) e[p].r

    int build(int l,int r){
        int p=++cnt;
        l(p)=l,r(p)=r;
        if(l==r)return p;
        int mid=(l+r)/2;
        e[p].ls=build(l,mid);
        e[p].rs=build(mid+1,r);
        return p;
    }

    int update(int p,int x){
        int u=++cnt;
        e[u]=e[p];
        ++e[u].sum;
        if(l(p)==r(p))return u;
        int mid=(l(p)+r(p))/2;
        if(x<=mid)e[u].ls=update(e[p].ls,x);
        else e[u].rs=update(e[p].rs,x);
        return u;
    }

    int query(int x,int y,int z,int k){
        if(l(x)==r(x))return b[l(x)];
        int u=e[x].ls,v=e[y].ls,w=e[z].ls;
        int sum=e[u].sum+e[v].sum-e[w].sum;
        if(k<=sum)return query(u,v,w,k);
        return query(e[x].rs,e[y].rs,e[z].rs,k-sum);
    }
}tr;

int size(int x,int y){
    return fa[y]==x?sz[y]:n-sz[x];
}

void dfs(int u,int p){
    fa[u]=p;
    dfn[u]=++cnt;
    id[cnt]=u;
    sz[u]=1;
    for(int &v:g[u]){
        if(v==p)continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
}

void init(){
    cnt=0;
    dfs(1,0);
    sort(b+1,b+n+1);
    m=unique(b+1,b+n+1)-b-1;
    rt[0]=tr.build(1,m);
    for(int i=1;i<=n;++i){
        int x=lower_bound(b+1,b+m+1,a[id[i]])-b;
        rt[i]=tr.update(rt[i-1],x);
    }
}

void sol(int x){
    sort(g[x].begin(),g[x].end(),[&](int u,int v){
        return size(x,u)>size(x,v);
    });
    sort(ask[x].begin(),ask[x].end());
    int last=0;
    ll res=0;
    for(auto &[k,p]:ask[x]){
        if(k!=last){
            last=k;
            res=0;
            for(int &v:g[x]){
                if(size(x,v)<k)break;
                if(fa[v]==x){
                    int l=dfn[v],r=l+sz[v]-1;
                    res+=tr.query(rt[r],rt[0],rt[l-1],k); // 子树情况，统计[l,r]
                }
                else{
                    int l=dfn[x],r=l+sz[x]-1;
                    res+=tr.query(rt[n],rt[l-1],rt[r],k); // 补集情况，统计[1,n]\[l,r]，即[1,l-1]U[r+1,n]
                }
            }
        }
        ans[p]=res;
    }
}

int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        b[i]=a[i];
    }
    for(int i=1;i<n;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=q;++i){
        int x,k;
        scanf("%d%d",&x,&k);
        ask[x].push_back({k,i});
    }
    init();
    for(int i=1;i<=n;++i){
        if(!ask[i].empty())sol(i);
    }
    for(int i=1;i<=q;++i){
        printf("%lld\n",ans[i]);
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2115641948291847040)
