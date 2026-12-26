## 题目

![原文配图](https://pic1.zhimg.com/v2-8a721b0a5409adeb07124d928b9379b2_r.jpg?source=d16d100b)

### 思路来源

gpt

### 题解

几何意义：把每个点移动到同一条**经过原点的直线**上，使移动的曼哈顿距离之和最小。

接下来最关键的两步是：

1. 固定直线后，证明一个点的最小移动代价是多少。
2. 把关于直线斜率的最优化，转化成加权中位数问题。

### 1. 为什么是经过原点的直线？

令移动后的点为

$$(x_i,y_i)=(A_i+c_i,\ B_i+d_i).$$

题目条件就变成

$$x_i y_j=x_j y_i\qquad(\forall i,j).$$

也就是任意两个向量 $(x_i,y_i)$、$(x_j,y_j)$ 的叉积为零。

如果存在一个非零向量，那么其他向量都与它平行，因此所有点都在它所确定的、经过原点的直线上；

如果所有点都变成原点，也同样满足条件。

所以这里必须找一条**经过原点**的直线，不能任意选择截距。

点 $i$ 的移动代价为

$$|c_i|+|d_i|,$$

恰好是曼哈顿距离。

固定直线之后，每个点的移动互不影响，因此可以分别求最小代价，再求和。

### 2. 固定斜率后，为什么代价是 $|B_i-kA_i|$？

先只考虑

$$y=kx,\qquad -1\le k\le 1.$$

暂时把一个点记为 $(a,b)$，把移动向量记为 $(c,d)$。终点在直线上，等价于

$$b+d=k(a+c),$$

即

$$b-ka=kc-d.$$

由三角不等式以及 $|k|\le 1$，得到

$$|b-ka|=|kc-d| \le |k|\,|c|+|d| \le |c|+|d|.$$

这说明：**无论怎么移动，代价都至少是 $|b-ka|$。**

另一方面，只沿竖直方向移动，令

$$c=0,\qquad d=ka-b,$$

就能到达 $(a,ka)$，代价恰好是 $|b-ka|$。

下界能够取到，因此

$$\boxed{\operatorname{dist}_1\bigl((a,b),\ y=kx\bigr)=|b-ka|\quad(|k|\le 1).}$$

例如点 $(2,3)$ 到直线 $y=\frac12x$：竖直移动到 $(2,1)$，代价为 $2$；

上述不等式证明了同时改变横、纵坐标也无法获得更小的代价。

于是，在这一类直线中，我们要求

$$\boxed{\min_{-1\le k\le 1}F(k),\qquad F(k)=\sum_{i=1}^{n}|B_i-kA_i|.}$$

注意这个公式有前提：$|k|\le 1$。

如果 $|k|>1$，只沿水平方向移动就能得到更小的代价 $|B_i-kA_i|/|k|$，所以不能直接把 $F(k)$ 用于所有斜率。

### 3. 较陡的直线、竖直线怎么办？

另一类直线可以写成

$$x=ty,\qquad -1\le t\le 1.$$

完全类似地，一个点移动到这条直线的最小代价是

$$|A_i-tB_i|.$$

所以这部分要求

$$\min_{-1\le t\le 1}\sum_{i=1}^{n}|A_i-tB_i|.$$

这与上一节的式子完全相同，只是交换了 $A_i$ 和 $B_i$。

这两类直线覆盖了所有经过原点的直线：

- 斜率 $|k|\le 1$ 的直线：用 $y=kx$ 表示。
- 斜率 $|k|>1$ 的直线：用 $x=ty$ 表示，其中 $t=1/k$，满足 $|t|<1$。
- 竖直线 $x=0$：对应第二类的 $t=0$。

两类在 $y=x$ 和 $y=-x$ 处有重叠，不影响取最小值。

因此代码整体结构就是：

```text
第一次 cal()：求 min Σ|B_i - kA_i|，其中 k ∈ [-1,1]
交换 A、B
第二次 cal()：求 min Σ|A_i - tB_i|，其中 t ∈ [-1,1]
两次结果取较小值
```

现在只剩下一个问题：如何快速计算 `cal()`？

### 4. 从绝对值之和，到加权中位数

考虑

$$F(k)=\sum_{i=1}^{n}|B_i-kA_i|.$$

对于 $A_i=0$ 的项，代价恒为 $|B_i|$，与 $k$ 无关，直接累计到 `pre`。

对于 $A_i\ne 0$ 的项，有

$$|B_i-kA_i| =|A_i|\left|k-\frac{B_i}{A_i}\right|.$$

令

$$r_i=\frac{B_i}{A_i},\qquad w_i=|A_i|,$$

就得到

$$F(k)=\text{pre}+\sum_{A_i\ne 0}w_i|k-r_i|.$$

这个式子的含义是：

数轴上有若干位置 $r_i$，位置 $r_i$ 的权重为 $w_i$，选一个位置 $k$，使它到所有位置的加权距离之和最小。

普通的距离之和用中位数；这里的距离带有权重，所以用**加权中位数**。

### 为什么加权中位数最优？

先不考虑 $[-1,1]$ 的限制。将 $r_i$ 从小到大排序，设所有权重之和为

$$W=\sum w_i.$$

假设 $k$ 没有落在某个 $r_i$ 上，把 $k$ 向右移动一个足够小的距离 $\varepsilon$：

- 对左边的点，距离增加 $\varepsilon$，代价总共增加 $\varepsilon W_{\text{左}}$。
- 对右边的点，距离减少 $\varepsilon$，代价总共减少 $\varepsilon W_{\text{右}}$。

因此总代价变化为

$$\varepsilon(W_{\text{左}}-W_{\text{右}}) =\varepsilon(2W_{\text{左}}-W).$$

于是：

- 左侧权重小于 $W/2$ 时，向右移动会让代价减小。
- 左侧权重大于 $W/2$ 时，向右移动会让代价增大。
- 左右权重相等时，在相邻折点之间移动，代价不变。

随着 $k$ 右移，左侧权重只会增加，因此函数先减后增，是凸的分段线性函数。

最优位置就在累计权重达到一半的地方。

具体实现：从左往右累计权重，找到第一个满足

$$\boxed{2\times\text{累计权重}\ge W}$$

的位置，这个位置就是一个加权中位数。

如果某个前缀的权重恰好为 $W/2$，最优解可能是一段区间；选择这个前缀末尾的位置仍然正确。

### 一个体现“权重”的例子

取

$$A=(1,1,5),\qquad B=(-1,0,5).$$

对应的位置和权重是：

| 位置 r\_i=B\_i/A\_i | 权重 w\_i=\lvert A\_i\rvert | 前缀权重 |
| --- | --- | --- |
| -1 | 1 | 1 |
| 0 | 1 | 2 |
| 1 | 5 | 7 |

总权重是 $7$，第一次达到一半的位置是 $1$，所以加权中位数为 $1$。

普通中位数是 $0$，但

$$F(0)=1+0+5=6,$$

$$F(1)=2+1+0=3.$$

横坐标绝对值大的点，偏离它对应的斜率时代价变化更快，所以它的权重也更大。

### 5. 为什么求完中位数，再截到 $[-1,1]$？

上一节得到的是没有区间限制时的一个最优位置 $k_0$，而我们需要 $k\in[-1,1]$。

由于 $F(k)$ 是凸函数，将一个全局最优位置截到允许区间，就能得到区间内的最优位置：

$$\boxed{k^*=\max(-1,\min(1,k_0)).}$$

也就是：

- $k_0<-1$：取 $-1$。
- $-1\le k_0\le 1$：取 $k_0$。
- $k_0>1$：取 $1$。

例如 $k_0>1$ 时，整个允许区间都位于这个最优位置的左侧，向它靠近不会使代价增大，所以区间右端点 $1$ 最优。即使最优位置形成一段区间，这个结论仍然成立。

**不能先删掉区间外的 $r_i$，再对剩下的点求中位数。** 区间外的项仍然影响函数的增减方向。

例如

$$A=(1,2),\qquad B=(0,4),$$

两个位置是 $0,2$，权重为 $1,2$。完整的加权中位数为 $2$，截断后取 $1$。实际上，在 $[0,1]$ 上

$$F(k)=|k|+|4-2k|=4-k,$$

确实在 $k=1$ 时最小。如果丢掉位置 $2$，就会错误地选到 $k=0$。

### 6. 为什么使用分数？怎样计算答案？

所有折点都是 $B_i/A_i$，边界是 $-1$ 和 $1$，因此我们选择的最优参数一定可以精确表示成有理数。

设选出的斜率为

$$k=\frac{u}{v},\qquad v>0.$$

那么

$$F(k)=\sum_{i=1}^{n}\left|B_i-\frac uv A_i\right| =\frac{\sum_{i=1}^{n}|vB_i-uA_i|}{v}.$$

对于 $A_i=0$ 的项，分子里的贡献为 $v|B_i|$，所以代码也可以写成

$$p=v\cdot\text{pre} +\sum_{A_i\ne 0}|vB_i-uA_i|, \qquad q=v.$$

返回 $(p,q)$，就表示答案 $p/q$。两次 `cal()` 的结果通过交叉相乘比较，最后统一约分。

当分子为 $0$ 时，$\gcd(0,q)=q$，约分后自然得到 `0 1`。

### 7. 正确性证明

**引理 1：** 对于 $|k|\le 1$，点 $(A_i,B_i)$ 到直线 $y=kx$ 的最小曼哈顿距离为 $|B_i-kA_i|$。

由第 2 节的不等式，任何移动的代价都不小于这个值；只沿竖直方向移动可以达到这个值，因此成立。

**引理 2：** `cal()` 找到的加权中位数，是 $\sum_i|B_i-kA_i|$ 在整个实数轴上的一个最小值点。

去掉 $A_i=0$ 对应的常数项后，目标为 $\sum_i w_i|k-r_i|$。从左到右累计权重第一次达到总权重一半的位置，其严格左侧、严格右侧的权重都不超过总权重的一半，故函数在这里左侧导数不大于零、右侧导数不小于零。函数是凸的，因此这里是全局最小值点。

**引理 3：** 将这个中位数截到 $[-1,1]$ 后，得到该区间内的最优参数。

若中位数在区间内，结论直接成立；若在区间外，由凸性可知向最优位置靠近不会增加代价，因此离它最近的区间端点最优。

**定理：** 算法输出题目要求的最小代价。

由前三个引理，第一次 `cal()` 得到所有 $y=kx$、$|k|\le 1$ 的最优代价。交换坐标后的第二次 `cal()` 得到所有 $x=ty$、$|t|\le 1$ 的最优代价。这两类覆盖所有经过原点的直线，因此两次结果的较小值就是全局最优值。

算法选出的参数是有理数；沿竖直或水平方向构造的移动量也都是有理数，因此这个最优值确实可以在题目允许的操作范围内达到。最后约分得到题目要求的唯一表示。

### 8. 数据范围与整数类型

题目中 $n\le 2\times 10^5$、$|A_i|,|B_i|\le 10^6$。

- 总权重不超过 $2\times 10^{11}$，使用 ll。
- 截断后的斜率 $u/v$ 满足 $|u|\le v\le 10^6$，因此每项 $|vB_i-uA_i|\le 2\times 10^{12}$。
- 累计分子不超过 $4\times 10^{17}$，在 ll 范围内。
- 但是比较两个代价分数时，需要计算“累计分子 × 另一个分母”，可能超过 ll，所以 cmp() 使用 \_\_int128。

不要因为答案数值本身不大，就把分数交叉相乘也写成 ll。

### 9. 复杂度与边界情况

每次 cal() 排序一次，随后线性扫描。总共调用两次，因此：

$$\boxed{\text{时间复杂度 }O(n\log n),\qquad\text{空间复杂度 }O(n).}$$

这份实现也自然覆盖以下情况：

- 全部点都是原点：输出 0 1。
- 当前所有横坐标都为零：当前 cal() 返回常数代价；交换坐标后可以找到竖直线对应的零代价。
- 负横坐标、负斜率：分母统一为正，权重使用绝对值。
- 多个点具有相同斜率：它们的权重共同参与累计，无需额外合并。
- 加权中位数不唯一：取累计权重第一次达到一半的位置即可。
- 最优参数位于区间外：截到 $-1$ 或 $1$。

理解这道题时，可以把下面这条推导链串起来：

1. 叉积为零，所以所有点要移到同一条经过原点的直线上。
2. 对 $|k|\le 1$，固定斜率的代价是 $\sum_i|B_i-kA_i|$。
3. 将 $A_i=0$ 的项作为常数，其余项写成 $|A_i|\left|k-B_i/A_i\right|$。
4. 选加权中位数，再截断到 $[-1,1]$。

最后交换一次横、纵坐标，所有方向的直线就都考虑到了。

### 代码

这份代码的 cal() 是按 $|k|\le 1$ 写的，与上述题解一致，所以只用讨论两种情况

```cpp
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef pair<ll,ll> P;
#define fi first
#define se second
#define pb push_back
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))

const int N=2e5+10;
int n;
ll a[N],b[N];

ll gcd(ll x,ll y){
    return !y?x:gcd(y,x%y);
}

// 将分母变成正数，并约分；调用时 q 非零。
P frac(ll p,ll q){
    if(q<0)p=-p,q=-q;
    ll g=gcd(abs(p),q);
    return P(p/g,q/g);
}

bool cmp(P x,P y){
    return (__int128)x.fi*y.se<(__int128)y.fi*x.se;
}

void upd(P &x,P y){
    if(cmp(y,x))x=y;
}

// 求 k∈[-1,1] 时，Σ|b[i]-k*a[i]| 的最小值。
P cal(){
    ll pre=0;
    vector<pair<P,ll>> v;
    v.reserve(n);

    rep(i,1,n){
        if(!a[i])pre+=abs(b[i]);
        else v.pb({frac(b[i],a[i]),abs(a[i])});
    }

    if(!SZ(v))return P(pre,1);

    sort(v.begin(),v.end(),[&](const pair<P,ll> &x,const pair<P,ll> &y){
        return cmp(x.fi,y.fi);
    });

    ll tot=0,now=0;
    for(auto &z:v){
      tot+=z.se;
    }

    int w=0;
    rep(i,0,SZ(v)-1){
        now+=v[i].se;
        if(2ll*now>=tot){
            w=i;
            break;
        }
    }

    P tar=v[w].fi;
    if(cmp(tar,P(-1,1)))tar=P(-1,1);
    if(cmp(P(1,1),tar))tar=P(1,1);

    ll p=pre*tar.se,q=tar.se;
    rep(i,1,n){
        if(!a[i])continue;
        p+=abs(b[i]*q-a[i]*tar.fi);
    }

    return P(p,q);
}

int main(){
    sci(n);
    rep(i,1,n)scanf("%lld",&a[i]);
    rep(i,1,n)scanf("%lld",&b[i]);

    P ans=cal();
    rep(i,1,n)swap(a[i],b[i]);
    upd(ans,cal());

    ll g=gcd(ans.fi,ans.se);
    ans.fi/=g,ans.se/=g;
    printf("%lld %lld\n",ans.fi,ans.se);
    return 0;
}
```

### 代码2

这份代码的 cal() 是按 $0 \le k\le 1$ 写的，所以要讨论四种情况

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
const int N=2e5+10;
int n;
ll a[N],b[N];
ll gcd(ll x,ll y){
    return !y?x:gcd(y,x%y);
}
bool upd(P &x,P y){
    if((__int128)x.fi*y.se>(__int128)y.fi*x.se){
        x=y;
        return 1;
    }
    return 0;
}
P cal(){
    vector<int>id;
    rep(i,1,n){
        if(a[i]) id.pb(i); // 收集所有 A_i != 0 的点，坚决不删！
    }
    if(!SZ(id)) return P(1e18, 1); // 全是 A_i=0，交给 k=0/∞ 处理

    sort(id.begin(), id.end(), [&](int x, int y){
        return (long double)b[x] / a[x] < (long double)b[y] / a[y];
    });

    ll tot = 0, now = 0;
    for(auto &v : id) tot += llabs(a[v]);

    int w = -1;
    for(auto &v : id){
        now += llabs(a[v]);
        if(2ll * now >= tot){
            w = v; break;
        }
    }

    if(w == -1) return P(1e18, 1);

    // 关键：如果算出的中位数斜率不在 [0,1] 内，说明区间最优解在边界，直接交给外层 k=0/1 处理
    if (b[w] * a[w] < 0 || llabs(b[w]) > llabs(a[w])) {
        return P(1e18, 1);
    }

    // 计算距离 p/q，这里 q 一定是 llabs(a[w])（因为中位数在 [0,1] 内，|b[w]| <= |a[w]|）
    ll p = 0, q = llabs(a[w]);
    P tmp = P(b[w], a[w]);
    rep(i, 1, n){
        ll z = 1ll * b[i] * tmp.se - 1ll * tmp.fi * a[i];
        if(z < 0) z = -z;
        p += z;
    }
    ll g = gcd(p, q);
    return P(p/g, q/g);
}
int main(){
    sci(n);
    rep(i,1,n)scanf("%lld",&a[i]);
    rep(i,1,n)scanf("%lld",&b[i]);
    P ans=cal();
    ll sa=0,sb=0,s1=0,s2=0;
    rep(i,1,n){
        sa+=llabs(a[i]);
        sb+=llabs(b[i]);
        s1+=llabs(b[i]-a[i]);
        s2+=llabs(b[i]+a[i]);
    }
    upd(ans,P(s1,1)); // k=1
    upd(ans,P(s2,1)); // k=-1
    upd(ans,P(sa,1)); // k=∞
    upd(ans,P(sb,1)); // k=0
    rep(i,1,n)b[i]=-b[i];
    upd(ans,cal());
    rep(i,1,n)swap(a[i],b[i]);
    upd(ans,cal());
    rep(i,1,n)b[i]=-b[i];
    upd(ans,cal());
    if(ans.fi==0)ans.se=1;
    printf("%lld %lld\n",ans.fi,ans.se);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2092775465253594150)
