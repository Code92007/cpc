## 题意

每组给定正整数 $N,A$，求 $\sum_{i=1}^{N}\lfloor i\sqrt A\rfloor$ 对 $998244353$ 取模的结果。

第一行是测试组数 $T$，接下来每组读入 $N,A$，输出一行答案。

$1\le T\le 2\times10^5$，$1\le N,A\le10^9$。

### 思路来源

gpt

### 题解

### 图1 把一个取整值看成一列点

取 $N=5,A=2$。先看第 5 项。$5\sqrt2\approx7.07$，在第 5 列从下往上数，正整数高度 $1,2,\ldots,7$ 都在橙色直线下方。所以 $\lfloor5\sqrt2\rfloor=7$，就是这一列的点数。其余各列也一样。

![原文配图](https://picx.zhimg.com/v2-e62622ce38c8d12bd5b1d904cd790f41_r.jpg?source=d16d100b)

图里为什么还画了一条蓝线？因为 $\sqrt2=1+(\sqrt2-1)$。第 $i$ 列从高度 $1$ 到 $i$ 的点一定能取到，把它们涂成蓝色，五列便能一次算出 $1+2+3+4+5=15$ 个蓝点。只剩蓝线上方的橙点要数。

现在把第 $i$ 列的橙点都**向下移动 $i$ 格**。例如第 5 列的两个橙点原来在高度 6、7，下移 5 格后就在高度 1、2。第 3、4 列的橙点也各自落在高度 1。每一列只是上下平移，橙点的数量没变，但它们现在共用同一条底边了。原来第 $i$ 列的上边界是 $i\sqrt2$，下移后变成 $i(\sqrt2-1)$。

### 图 2　横着看，为什么会出现倒数？

记 $r=\sqrt2-1\approx0.4142$。下移以后最高的橙点在第 2 行。给这两行都补足 5 个位置，橙色实点是要数的点，空圈是补进去的位置。

![原文配图](https://picx.zhimg.com/v2-4bce77b198ab3f6d22049caea6bd6514_r.jpg?source=d16d100b)

**用手沿着第 1 行从左往右走。** 这一行的高度是 1，斜线在横坐标 $1/r\approx2.41$ 的地方穿过它。所以第 1、2 列的线都太低，这两个位置是空圈。从第 3 列起，线已经够高，第 3、4、5 列是橙点。

第 2 行的高度是 2，交点在 $2/r\approx4.83$，所以前 4 列是空圈，第 5 列是橙点。两行合起来有 $5\times2=10$ 个位置，拿掉 $2+4=6$ 个空圈，剩下 **4 个橙点**。加回图 1 的 15 个蓝点，原题的答案就是 **19**。

再看刚才减掉的 $2+4$。它恰好是 $\lfloor 1/r\rfloor+\lfloor 2/r\rfloor$。这和题目开头的求和形式一模一样，只是斜率换成了 $1/r$，求和长度从 5 变成了 2。**递归算的，就是图 2 的空圈数。**

### 把这个例子写成递推式

设 $F(n,x)=\sum_{i=1}^n\lfloor ix\rfloor$，把斜率拆成整数部分 $k=\lfloor x\rfloor$ 和小数部分 $r=x-k$。图 1 的蓝点在第 $i$ 列有 $ki$ 个，总共 $k\,n(n+1)/2$ 个。令 $m=\lfloor nr\rfloor$，它就是橙点的最高行号。

若 $m=0$，橙点已经数完，直接返回蓝点数。这也包括 $A$ 是完全平方数的情形。其余情况下，$r$ 是无理数，第 $j$ 行的交点 $j/r$ 一定落在两列之间，交点左侧恰有 $\lfloor j/r\rfloor$ 个空圈。把图 2 的数法写出来就是

$$F(n,x)= \underbrace{k\frac{n(n+1)}2}_{\text{图 1 的蓝点}} +\underbrace{nm}_{\text{图 2 的所有位置}} -\underbrace{F(m,1/r)}_{\text{图 2 的空圈}}.$$

若 $r\le1/2$，下一层长度 $m\le n/2$。若 $r>1/2$，下一层斜率 $1/r$ 的整数部分是 1，再往下一层的长度至多是 $nr(1/r-1)=n(1-r)<n/2$。所以最多两层长度就减半，每组时间和递归栈空间都是 $O(\log N)$。

### 代码如何精确计算斜率

函数 `f(n,p,q)` 表示当前斜率 $x=(\sqrt A+p)/q$，初始时 $p=0,q=1$。拆完整数部分后令 $b=kq-p$，则

$$r=\frac{\sqrt A-b}{q},\qquad \frac1r=\frac{q}{\sqrt A-b}=\frac{\sqrt A+b}{(A-b^2)/q}.$$

因此递归时把 $p$ 换成 $b$，把 $q$ 换成 $(A-b^2)/q$ 即可。这个除法是整除的：初始时 $q=1$，而每次 $b\equiv-p\pmod q$，所以只要 $q$ 整除 $A-p^2$，它也整除 $A-b^2$。新分母作为 $A-b^2$ 的因子，又满足下一轮需要的条件。

代码里的两个取整量都可以用整数除法得到。记 $s=\lfloor\sqrt A\rfloor$，则 $k=(s+p)\mathbin{\mathrm{div}}q$。同理，先算出 `root(n)` $=\lfloor n\sqrt A\rfloor$，就有 $m=(\mathrm{root}(n)-nb)\mathbin{\mathrm{div}}q$。原因是把分子中不足 1 的小数部分丢掉，再除以正整数 $q$，不会改变向下取整的值。

`root(n)` 先用浮点数估计 $t$，再用整数平方校正到 $t^2\le An^2<(t+1)^2$。平方比较和总和使用 `__int128`，最后输出时取模。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
const int mod=998244353;
ll a,s;
double rt;
ll root(ll n){
    ll t=(ll)(n*rt);
    i128 v=(i128)a*n*n;
    while((i128)t*t>v){
        --t;
    }
    while((i128)(t+1)*(t+1)<=v){
        ++t;
    }
    return t;
}
// 当前斜率为 (sqrt(a)+p)/q
i128 f(ll n,ll p,ll q){
    ll k=(s+p)/q;
    ll b=k*q-p;
    ll m=(root(n)-n*b)/q;
    i128 ans=(i128)k*n*(n+1)/2;
    if(!m)return ans;
    return ans+n*m-f(m,b,(a-b*b)/q);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        ll n;
        scanf("%lld%lld",&n,&a);
        rt=sqrt((double)a);
        s=root(1);
        printf("%lld\n",(ll)(f(n,0,1)%mod));
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2115224445270938598)
