## 题目

![原文配图](https://pic1.zhimg.com/v2-20b4a4e39b5cebf7f1adf6c417437d0f_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-2739947e09f3f3322f3bd967df4b557a_r.jpg?source=d16d100b)

## 思路来源

<https://leetcode.cn/discuss/post/3580472/fen-xiang-njie-dian-de-wu-xu-biao-hao-sh-xm9y/>

<https://oi-wiki.org/math/poly/lagrange-inversion/>

[拉格朗日反演学习笔记 - kyEEcccccc - 博客园](https://www.cnblogs.com/kyeecccccc/p/18038381)

[题解 P5900 【无标号无根树计数】](https://www.luogu.com.cn/article/3fnc7s15)

## 题解

可能会涉及大量前置知识，尽量把和此题相关的详细写，不涉及的科普带过。

### 一、无标号有根有序树计数

首先，直接给出结论，本题是**无标号有根有序树计数**。

第一个问题：树是有标号还是无标号的？

以长为 $3$ 的树链为例，有标号，有 $6$ 种，而无标号，只有 $1$ 种

本题中，树上节点是没有标号的

![原文配图](https://pic1.zhimg.com/v2-843b87a03fead0f4b16b826793eb75b4_r.jpg?source=d16d100b)

第二个问题：树是有根的还是无根的？

如果对于一棵固定的树型，切换根之后看成是不同的方案，则为有根树，否则为无根树

在无根树中，以下两种树是同一种方案，因为它们是同构的

本题中，是有根树，如果题目限制的集合为 $\{0,2\}$ ，则左侧是合法方案，右侧是非法方案

![原文配图](https://pic1.zhimg.com/v2-102ee20d0bcf910df7bf30611d33612b_r.jpg?source=d16d100b)

图示中的标号只是为了方便说明，实际从这里往下树都是没有标号的了

第三个问题：对于有根树，兄弟之间是有序的还是无序的？

题目已经已经说有序了，如果无序的话，交换儿子顺序后的方案，将会被视为同一种

如下图，被视为不同的方案

![原文配图](https://pica.zhimg.com/v2-8a3231c4f2b51e3e02bf0e92bb89b289_r.jpg?source=d16d100b)

### 二、树生成函数

对于生成函数 $F(x)=\sum_{n=0}^{INF}f_{n}x^{n}= f_{0}x^{0}+f_{1}x^{1}+...$ ，

令 $x^{i}$ 的系数为树大小为 $i$ 时的方案数，

则在本题中，有 $F(x)=x*\sum_{c∈A}(F(x))^c$ 成立，其中 $A$ 是题目限制的集合

上述式子的组合含义是，对于一棵树，先选一个点作为根，

它的每个子树需要满足和整棵树一样的限制条件，所以仍然是 $F(x)$ ，

选这样的 $c$ 棵子树，挂在根下，并且子树间是有序的，所以不需要除掉顺序

### 三、拉格朗日反演（引理）

设 $F(x)$ 是形式幂级数，满足： $F(x)=x⋅ϕ(F(x))$

其中 $ϕ(t)$ 是另一个形式幂级数，且 $ϕ(0)≠0$ 。

那么对于任意整数 $n≥1$ ，有：

$[x_n]F(x)= \frac{1}{n}[t_{n−1}]ϕ(t)^{n}$

其中 $[x_{n}]F(x)$ 表示 $F(x)$ 中 $x_{n}$ 项的系数。

### 四、应用到本题

在本题中，我们设 $F(x) = \sum_{n \ge 1} f_n x^n$，其中 $f_n$ 是有 $n$ 个节点的 **Silly Tree** 数量。

根据前面的推导，树的组合结构给出方程：

$F(x) = x \cdot \sum_{c \in A} (F(x))^c$

这正是拉格朗日反演的形式：

左边是 $F(x)$

- 右边是 $x$ 乘以 $\phi(F(x))$，其中：

$\phi(t) = \sum_{c \in A} t^c$

注意 $\phi(0) = 1$（因为 $0 \in A$，所以 $t^0 = 1$ 这项存在），满足 $\phi(0) \neq 0$。

因此，我们可以直接应用拉格朗日反演公式：

对于 $n \ge 1$：

$f_n = [x^n] F(x) = \frac{1}{n} [t^{n-1}] \phi(t)^n$

其中 $\phi(t) = \sum_{c \in A} t^c$。

### 五、Coding

四的结论表明，我们需要求 $(\sum_{c \in A} t^c)^n$ 的第 $n-1$ 次项系数，再将结果除以 $n$ 就是答案

**方法一：多项式卷积**

直接构造 $\phi(t) = \sum_{c \in A} t^c$ 的多项式，

初始多项式，令集合里的数在多项式系数为 $1$ ，其余为 $0$

由于取模 $998244353$ ，可以直接用 $NTT$ +多项式快速幂求出原多项式$n$ 次幂对应的多项式，取第 $n-1$项的系数，再除以$n$ 就是答案。

复杂度 $O(n(logn)^2)$

**核心代码**

```cpp
void solve() {
    int n, k;
    std::cin >> n >> k;

    poly f(n + 1);
    for (int i = 0; i < k; i ++) {
        int a; cin >> a;
        f[a] = 1;
    }
    f = f.pow(n);
    cout << inv(n) * f[n - 1] % mod << '\n';
}
```

**方法二：背包**

考虑多项式的组合意义，

就是背包中每次只能放入固定大小（集合中的数）的物品，**有序**地放 $n$ 次

这与完全背包不同，完全背包内部是无序的，而本题多项式是要求顺序的

复杂度 $O(kn^{2})$

**核心代码**

```text
int main() {
    int tc;
    scanf("%d", &tc);
    while (tc--) {
        int n, k;
        scanf("%d %d", &n, &k);
        vector<int> A(k);
        for (int i = 0; i < k; ++i) {
            scanf("%d", &A[i]);
        }
        int S = n - 1;
        vector<int> dp_prev(S + 1, 0);
        vector<int> dp_curr(S + 1, 0);
        dp_prev[0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int s = 0; s <= S; ++s) {
                dp_curr[s] = 0;
                for (int c : A) {
                    if (c <= s) {
                        dp_curr[s] = (dp_curr[s] + dp_prev[s - c]) % MOD;
                    }
                }
            }
            swap(dp_prev, dp_curr);
        }
        int ans = 1LL * dp_prev[S] * inv[n] % MOD;
        printf("%d\n", ans);
    }
    return 0;
}
```

### 写到最后

1. 本题兄弟之间是有序的，所以子树的限制与整棵树的限制是一样的，

如果兄弟之间是无序的，则需要引入 $Euler变换$ ，以去除兄弟之间的顺序

2. 本题中的引理是拉格朗日反演的一般情况推导出来的，二者是等价的：

可以参考：[拉格朗日反演一般式与本题的关系 - 洛谷](https://www.luogu.com.cn/paste/cq2xxstp)

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/1993449125333730729)
