### 题目

![原文配图](https://pica.zhimg.com/v2-0f9a9feee1e1df5887c6d041b571971c_r.jpg?source=d16d100b)

### 思路来源

gemini3.1pro

### 题解

### 1. 题目模型转化与生成函数构造

### 核心思路

要求在长度为 $n$ 的数组 $a$ 中，选出 $k$ 个**不同位置**的元素，使得它们的异或和为 0。

我们构造二元多项式生成函数：

$$P(y, X) = \prod_{i=1}^{n} (1 + yX^{a_i})$$

### 关键点解析

1. **变量含义**：$y$ 的指数代表选出的**元素个数**，$X$ 的指数代表**异或和**。
2. **异或卷积**：由于异或运算的性质，$X^u \cdot X^v = X^{u \oplus v}$。因此，这里的连乘 $\prod$ 本质上是 **异或卷积 (XOR Convolution)**。
3. **如何避免相同位置重复选取？**

- 每个位置 $i$ 对应一个独立的因子 $(1 + yX^{a_i})$。
- 在展开多项式时，对于位置 $i$，你要么选 `1`（代表不选该位置），要么选 `yX^{a_i}`（代表选该位置且仅选一次）。
- 由于每个括号内只有一个该位置的项，数学上强制保证了每个位置最多被选中一次，从而完美契合“不同位置”的限制。

---

### 2. 题目模型转化：为什么构造 $(1 + yX^{a_i})$？

对于数组中的每个元素 $a_i$，我们构造因子 $(1 + yX^{a_i})$。

- **逻辑含义**：多项式乘法在展开时，每个括号里的项面临“选”或“不选”的决策。

- 选 **$1$**：代表不选第 $i$ 个位置的元素。
- 选 **$yX^{a_i}$**：代表选中第 $i$ 个位置的元素。

- **避免重复选取**：因为每个因式 $(1 + yX^{a_i})$ 只包含一个 $yX^{a_i}$ 项，所以展开后得到的任何一个组合，对于同一个下标 $i$ 都不可能选取两次。这在数学上天然去除了“相同位置重复选取”的情况。
- **异或卷积**：题目定义 $X^u \cdot X^v = X^{u \oplus v}$。这说明我们要做的不是普通乘法，而是异或卷积。

### 3. 核心公式推导

### 为什么 $FWT(freq)_j = E_j - O_j$？

根据 XOR FWT 的定义式：

$$FWT(A)_j = \sum_{i=0}^{L-1} A_i \cdot (-1)^{popcount(i \text{ AND } j)}$$

在频率数组 `freq` 中，我们将满足 $popcount(i \text{ AND } j)$ 为偶数的数值出现次数记为 $E_j$，奇数记为 $O_j$。 则系数对应为 $1$ 和 $-1$：

$$FWT(freq)_j = 1 \cdot E_j + (-1) \cdot O_j = E_j - O_j$$

结合总数 $E_j + O_j = n$（数组长度），我们可以轻松解出 $E_j$。

### 4. 为什么第 0 项是所有元素的平均值？

根据 XOR IFWT 的逆变换公式：

$$IFWT(C)_i = \frac{1}{L} \sum_{j=0}^{L-1} C_j \cdot (-1)^{popcount(i \text{ AND } j)}$$

当我们需要求“异或和为 0”的方案数时，即计算 $i=0$ 的项：

$$Ans = IFWT(C)_0 = \frac{1}{L} \sum_{j=0}^{L-1} C_j \cdot (-1)^{popcount(0 \text{ AND } j)}$$

由于任何数与 0 做 AND 运算都是 0，且 $popcount(0) = 0$，故 $(-1)^0 = 1$。

$$Ans = \frac{1}{L} \sum_{j=0}^{L-1} C_j$$

这就是“点值域所有元素之和除以长度”，即**算术平均值**。

### 5. 三种位运算变换公式汇总

### A. 异或变换 (XOR FWT)

对应卷积：$C_k = \sum_{i \oplus j = k} A_i B_j$

- **正变换**：$FWT(A)_j = \sum A_i \cdot (-1)^{popcount(i \text{ AND } j)}$
- **逆变换**：$IFWT(C)_i = \frac{1}{L} \sum C_j \cdot (-1)^{popcount(i \text{ AND } j)}$
- **蝴蝶变换操作**：

- FWT: $(x, y) \to (x+y, x-y)$
- IFWT: $(x, y) \to (\frac{x+y}{2}, \frac{x-y}{2})$

### B. 按位或变换 (OR FWT)

对应卷积：$C_k = \sum_{i \text{ OR } j = k} A_i B_j$（本质是子集和）

- **正变换**：$FWT(A)_j = \sum_{i \subseteq j} A_i$
- **逆变换**：$IFWT(C)_j = \sum_{i \subseteq j} C_i \cdot (-1)^{|j|-|i|}$
- **蝴蝶变换操作**：

- FWT: $(x, y) \to (x, x+y)$
- IFWT: $(x, y) \to (x, y-x)$

### C. 按位与变换 (AND FWT)

对应卷积：$C_k = \sum_{i \text{ AND } j = k} A_i B_j$（本质是超集和）

- **正变换**：$FWT(A)_j = \sum_{j \subseteq i} A_i$
- **逆变换**：$IFWT(C)_j = \sum_{j \subseteq i} C_i \cdot (-1)^{|i|-|j|}$
- **蝴蝶变换操作**：

- FWT: $(x, y) \to (x+y, y)$
- IFWT: $(x, y) \to (x-y, y)$

---

**实现小贴士**： 在模运算下（如 $998244353$），所有的除以 2 都要换成**乘以逆元** `inv2`；减法运算要写成 `(a - b + mod) % mod` 以防止负数出现。

### 代码

```cpp
#include <iostream>
#include <vector>

using namespace std;

const int MOD = 998244353;
const int MAXN = 1000005;

long long fact[MAXN];
long long invFact[MAXN];

// 快速幂
long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

// 求逆元
long long modInverse(long long n) {
    return power(n, MOD - 2);
}

// 预处理阶乘和逆元
void precompute() {
    fact[0] = 1;
    invFact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invFact[MAXN - 1] = modInverse(fact[MAXN - 1]);
    for (int i = MAXN - 2; i >= 1; i--) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }
}

// 组合数 C(n, k)
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

// 快速沃尔什变换 (仅需异或前向变换，不用取模)
void fwt_xor(vector<long long>& a) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                long long u = a[i + j];
                long long v = a[i + len + j];
                a[i + j] = u + v;
                a[i + len + j] = u - v;
            }
        }
    }
}

void solve() {
    int n, k;
    cin >> n >> k;

    int max_a = 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (a[i] > max_a) {
            max_a = a[i];
        }
    }

    // 找到大于 max_a 的最小的 2 的幂次
    int sz = 1;
    while (sz <= max_a) sz <<= 1;

    vector<long long> freq(sz, 0);
    for (int i = 0; i < n; ++i) {
        freq[a[i]]++;
    }

    // 步骤1：对频率数组进行 FWT
    fwt_xor(freq);

    long long total_sum = 0;

    // 步骤2 & 3：计算每个位置的 C_j 并求和
    for (int j = 0; j < sz; ++j) {
        long long E = (n + freq[j]) / 2; // E_j 的数量
        long long C_j = 0;

        for (int m = 0; m <= k; ++m) {
            long long term = nCr(E, m) * nCr(n - E, k - m) % MOD;
            if ((k - m) % 2 != 0) {
                term = (MOD - term) % MOD; // 加上负号
            }
            C_j = (C_j + term) % MOD;
        }
        total_sum = (total_sum + C_j) % MOD;
    }

    // 步骤4：求平均值 (即 IFWT 之后的第 0 项)
    long long ans = total_sum * modInverse(sz) % MOD;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute();

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2031856077952775733)
