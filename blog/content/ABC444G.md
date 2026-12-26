### 题目

![原文配图](https://picx.zhimg.com/v2-ad28272d95190ee7ae65c416f137ba2c_r.jpg?source=d16d100b)

### 思路来源

官方题解+deepseek

[【官方双语】隐藏在素数规律中的π\_哔哩哔哩\_bilibili](https://www.bilibili.com/video/av12131743/)

[[组队训练]#5-ICPC2019南京E.Observation-球上整点计数&bzoj1041圆上整点计数](https://zhuanlan.zhihu.com/p/490551419)

[Welcome - Luogu Spilopelia](https://www.luogu.com.cn/problem/solution/P2508)

### 官方题解

![原文配图](https://pic1.zhimg.com/v2-c124cd7dac1655c40d8b83beaf7d6401_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-4ff971ed3e3cf3a94f0abeef81bf92b5_r.jpg?source=d16d100b)

![原文配图](https://pic1.zhimg.com/v2-a48989e03214987af72c23e91d032c5b_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-3765a7f31e322858b09df8341d92b950_r.jpg?source=d16d100b)

### 题解

之前做过弱化版，也就是洛谷P2508圆上的整点，但当时是用初等数论方法过的，

这次才接触了复平面域的高斯素数的概念，

这个题补了很久，大概花了1h看懂了高斯素数相关理论，

花了1h写好代码之后，一直调不出来错，一开始是在p=2的时候会重复计数，

后来发现循环节的逻辑写错了，调了2h多终于调过了，写一下中间的心路历程

### 做法简述

### 1. 方程变形

从最初方程：

$$\left( X - \frac{A}{C} \right)^2 + \left( Y - \frac{B}{C} \right)^2 = \frac{N}{C^2}$$

乘 $C^2$ 得：

$$(CX - A)^2 + (CY - B)^2 = N$$

设：

$$X' = CX - A, \quad Y' = CY - B$$

那么 $X', Y'$ 是整数。方程是：

$$X'^2 + Y'^2 = N$$

并且：

$$X = \frac{X' + A}{C}, \quad Y = \frac{Y' + B}{C}$$

为了 $X, Y$ 是整数，必须有：

$$X' \equiv -A \pmod{C}, \quad Y' \equiv -B \pmod{C}$$

### 2. 高斯整数

高斯整数 $g = X' + iY'$，其中 $i = \sqrt{-1}$。

方程 $X'^2 + Y'^2 = N$ 就是：

$$g\bar{g} = CN$$

同余条件：

$$X' \equiv -A \pmod{C}, \quad Y' \equiv -B \pmod{C}$$

可以合并为：

$$g \equiv -A - iB \pmod{C}$$

不难发现 $g$ 和 $(X',Y')$ 一一对应，也就是和 $(X,Y)$ 一一对应，

将求格点数，转化为求合法的 $g$ 的解的方案数

### 3. 有理素数分解成高斯整数时的性质

**（1）p=2**

有唯一的分解方式 $2=(1+i)(1-i)$ ，

$*i,*(-1),*(-i),*1$ 这四种操作可以看成是，分别逆时针旋转90、180、270、360度后得到的点

而 $1+i$ 和 $1-i$ 本身可以看成复平面点 $(1,1)$$(1,-1)$ ，

二者恰好相差90度， $(1-i)*i=(1+i)$

并且 $(1+i)^4=(1-i)^4$ ，

所以，初始不管怎么取 $g=(1+i)^z(1-i)^{e-z}$ ，三次旋转之后，平面上都只有四个不同的点

贡献是4。

**（2）p为模4余1的质数**

对于模 4 余 1 的质数 $p = \pi \bar{\pi}$（两个不同的高斯质数），

构造 $g$ 时我们可以选择把 $\pi$ 的 $k$ 个给 $g$、$a_p - k$ 个给 $\bar{\pi}$，有 $a_p + 1$ 种分配方式。

换句话说，有唯一的分解方式满足 $p=x^2+y^2=(x+yi)(x-yi)$ ，分解成两个不可再分的高斯素数

对于 $p^e$ ，可以取 $g=(x+yi)^z(x-yi)^{e-z}$ ，此时 $z$ 可以取 $[0,e]$ ，共 $e+1$ 种取值，

并且旋转之后，不会有两种方案是重复的（否则能类似p=2反解出x=y），

所以贡献是 $4 \prod (e+1)$ 。

**（3）p为模4余3的质数**

一方面，对任意整数 $n$：

- 如果 $n$ 是偶数，$n^2 \equiv 0 \pmod{4}$
- 如果 $n$ 是奇数，$n^2 \equiv 1 \pmod{4}$

所以两个平方数之和模 4 的可能值为：

$$0 + 0 = 0, \quad 0 + 1 = 1, \quad 1 + 0 = 1, \quad 1 + 1 = 2$$

也就是 $X^2 + Y^2$ 模 4 只能是 0, 1, 2, 不能是 3。

另一方面，设 $p \equiv 3 \pmod{4}$ 是质数，

在高斯整数环 $\mathbb{Z}[i]$ 中，这样的 $p$ 是高斯质数（不能分解为两个非平凡高斯整数的乘积）。

换句话说，在 $\mathbb{Z}[i]$ 中，如果 $p$ 整除 $X^2 + Y^2 = (X + Yi)(X - Yi)$，

由于 $p$ 是高斯质数，根据唯一分解定理，$p$ 必须整除 $X + Yi$ 或 $X - Yi$。

但是 $p$ 整除一个高斯整数 $X + Yi$ 意味着 $p \mid X$ 且 $p \mid Y$（因为 $p$ 是实数质数且整除实部和虚部）。

于是 $p^2$ 整除 $X^2 + Y^2$。

这表明如果想能分解成有解的情况的话，p的幂次e必须是偶数，

也就是，如果e的幂次是奇数，答案是0，否则贡献是1。

此时，要满足 $g\bar{g} = N$ 且 $N$ 含有 $q^{a_q}$，那么 $q$ 必须同时整除 $g$ 和 $\bar{g}$，并且指数相同。

因此 $g$ 中 $q$ 的指数必须是 $a_q / 2$，并且 $\bar{g}$ 中也是 $a_q / 2$，这样：

$$q^{a_q} = q^{a_q / 2} \cdot q^{a_q / 2}$$

### 4. 高斯素数分解

在p为模4余1的质数中，由于p不超过100，直接暴力找一对(x,y)即可，无需使用二次剩余

### 5. dp求解

dp[i][j]表示实部当前对c取余结果为i、虚部当前对c取余结果为j的方案数，

换句话说，在C\*C的域内，当前点是(i,j)的方案数，

对于坐标轴旋转得到的4个点的情况，可以直接在dp初始时置（1,0）（0,1）（-1,0）（0,-1）四个点值为1，

在p=2和p%4=3的时候，转移都是唯一的，可以直接暴力转移，

但是在p%4=1的时候，因为要遍历[0,e]，而e高达1e18，暴力转移不可取，

所以需要找出循环节，统计出来每种高斯整数分别有多少种，加快转移

由于 $F_{k}=π^k*\bar{π}^{E-k}(mod \ C)$ 至多也只有 $C*C$ 种不同取值，

$F_{k+1} = F_k \cdot \alpha \pmod{C}$ ，所以 $C*C$ 步必有循环节，但是注意这种循环节可能是 $\rho$ 字型的

### 6. $\rho$ 字型循环节

在有限状态空间 $S = (\mathbb{Z}/C\mathbb{Z})^2$（大小为 $C^2$）中，序列必然满足：

一旦某个状态重复出现，之后的状态完全重复之前的行为，不可能分叉。

因此，可能的模式只有两种：

- **纯周期**：从 $k = 0$ 就进入循环（即 $F_0$ 在循环内）。
- **纯尾后纯循环**：前 $t$ 个状态不重复，然后进入长度为 $L$ 的循环，且循环不与前面相交（除了进入点）。

后者的状态序列：$A \to B \to C \to D \to E \to C \to D \to E \to C \to \dots$

这里 $A, B$ 不在循环中，是“尾”，$C$ 是循环起点。

在 $F_k$ 序列中，如果 $F_0$ 不在循环内，就会出现 $\rho$ 字型。

因为递推函数 $f(z) = z \cdot \alpha$ 是可逆的吗？

如果 $\alpha$ 在模 $C$ 下可逆（即存在 $\beta$ 使 $\alpha \beta \equiv 1 \pmod{C}$），

那么 $f$ 是可逆的，此时一旦状态重复，整个序列就是纯周期（无尾）。

如果 $\alpha$ 不可逆（即乘以 $\alpha$ 不是双射），那么可能多个不同状态映射到同一个状态，从而产生 $\rho$ 字型。

例如，取 $C = 4, \alpha = (2, 0) \pmod{2 \mod 4}$。

在实数域 $\mathbb{R}$ 下，乘以 $2: 0 \to 0, 1 \to 2, 2 \to 0, 3 \to 2$，不是单射，可能产生 $p$ 型。

实际转移时，就会出现 $1\rightarrow2\rightarrow0\rightarrow0\rightarrow0$ 的情况

### 7. 完整做法

状态数 $O(C^2)$ ，转移循环节 $O(C^2)$ ，100以内质数25个，记 $p=25$ ，则复杂度 $O(p*C^4)$

先判断p%4=3时，是否存在e%2=1，存在则答案为0

p=2时，代码中直接用 $(1-i)^e$ 做转移，实际上任取一个都可以

p%4=3时，用 $p^{e/2}$ 做转移

p%4=1时，先找到高斯分解对应的 $(x,y)$ ，

对于e不超过10000（实际C\*C就可以）的，直接暴力转移，

超过10000的，一定存在循环节，对于没进入循环节时的部分，直接暴力转移，

进入循环节后，统计每个的出现次数，将后面的加速转移

最后，dp[(-A)%C][(-B)%C]就是所求

### 代码

```cpp
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
typedef pair<int,int> Complex;
typedef array<int,3> A;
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
const int N=105,C=55,S=2505,mod=998244353;
int a,b,c,m,p[N],las[C][C];
map<P,bool>used;
Complex step[S];
Complex dir[4]={Complex(1,0),Complex(0,1),Complex(-1,0),Complex(0,-1)};
ll e[N];
//(a+bi)*(c+di)
//ac-bd+(bc+ad)i
Complex mul(Complex A,Complex B,int m){  // m是模数
    int a=A.fi,b=A.se,c=B.fi,d=B.se;
    int x=(1ll*a*c%m - 1ll*b*d%m) % m;
    int y=(1ll*b*c%m + 1ll*a*d%m) % m;
    return Complex((x+m)%m, (y+m)%m);
}
Complex modpow(Complex x,ll n,int mod){
    Complex res=Complex(1,0);
    for(;n;n/=2,x=mul(x,x,mod)){
        if(n&1)res=mul(res,x,mod);
    }
    return res;
}
int modpow(int x,ll n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
void add(int &x,int y){
    x=(x+y)%mod;
}
int sol(){
    rep(i,1,m){
        if(p[i]%4==3 && e[i]%2==1)return 0;
    }
    int rx=((-a)%c+c)%c,ry=((-b)%c+c)%c;
    //printf("rx:%d ry:%d\n",rx,ry);
    vector<vector<int> >f(c,vector<int>(c,0));
    rep(k,0,3){//直接初始时，考虑*i的四个方向
        int x=(dir[k].fi%c+c)%c,y=(dir[k].se%c+c)%c;
        add(f[x%c][y%c],1);
    }
    rep(i,1,m){
        vector<vector<int> >g(c,vector<int>(c,0));
        if(p[i]%4==3){
            Complex cur=modpow(Complex(p[i],0),e[i]/2,c);
            rep(u,0,c-1){
                rep(v,0,c-1){
                    Complex w=mul(Complex(u,v),cur,c);
                    add(g[w.fi][w.se],f[u][v]);
                    //printf("u:%d v:%d w:(%d,%d) dp:%d\n",u,v,w.fi,w.se,g[w.fi][w.se]);
                }
            }
        }
        else{
            int x,y;
            if(p[i]==2){
                x=1,y=1;
                Complex cur = modpow(Complex(1,-1), e[i], c);
                rep(u,0,c-1){
                    rep(v,0,c-1){
                        if(!f[u][v]) continue;
                        Complex w = mul(Complex(u,v), cur, c);
                        add(g[w.fi][w.se], f[u][v]);
                    }
                }
            }
            else if(p[i]%4==1){
                rep(j,1,p[i]){
                    rep(z,1,p[i]){
                        if(j*j+z*z==p[i]){
                            x=j;
                            y=z;
                        }
                    }
                }
                //printf("i:%d x:%d y:%d\n",i,x,y);
                if(e[i]<=10000){
                    rep(j,0,e[i]){
                        Complex l=modpow(Complex(x,y),j,c);
                        Complex r=modpow(Complex(x,-y),e[i]-j,c);
                        Complex cur=mul(l,r,c);
                        //printf("k:%d j:%d x:%d y:%d\n",k,j,x,y);
                        rep(u,0,c-1){
                            rep(v,0,c-1){
                                Complex w=mul(Complex(u,v),cur,c);
                                add(g[w.fi][w.se],f[u][v]);
                                //printf("u:%d v:%d w:(%d,%d) dp:%d\n",u,v,w.fi,w.se,g[w.fi][w.se]);
                            }
                        }
                    }
                }
                else{//p字型循环节
                    rep(u,0,c-1){
                        rep(v,0,c-1){
                            las[u][v]=-1;
                        }
                    }
                    rep(j,0,e[i]){
                        Complex l=modpow(Complex(x,y),j,c);
                        Complex r=modpow(Complex(x,-y),e[i]-j,c);
                        Complex cur=mul(l,r,c);
                        int &pre=las[cur.fi][cur.se];
                        if(~pre){
                            int cyc=j-pre;
                            ll val=e[i]-j;
                            step[j]=step[pre];
                            rep(s,pre,j-1){
                                int id=s-pre;
                                rep(u,0,c-1){
                                    rep(v,0,c-1){
                                        Complex w=mul(Complex(u,v),step[s],c);
                                        //ll cnt = (val/cyc) + (id < (val%cyc) ? 1 : 0);  // < 而不是 <=
                                        ll cnt=(val/cyc)+(id<=(val%cyc));
                                        add(g[w.fi][w.se],1ll*cnt%mod*f[u][v]%mod);
                                    }
                                }
                            }
                            break;
                        }
                        else{
                            pre=j;
                            step[j]=cur;
                            rep(u,0,c-1){
                                rep(v,0,c-1){
                                    Complex w=mul(Complex(u,v),cur,c);
                                    add(g[w.fi][w.se],f[u][v]);
                                }
                            }
                        }
                    }
                }
            }
        }
        f.swap(g);
        // rep(u,0,c-1){
        //     rep(v,0,c-1){
        //         printf("i:%d dp[(%d,%d)]:%d\n",i,u,v,f[u][v]);
        //     }
        // }
    }
    return f[rx][ry];
}
int main(){
    sci(a),sci(b),sci(c),sci(m);
    rep(i,1,m){
        scanf("%d%lld",&p[i],&e[i]);
    }
    printf("%d\n",sol());
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2003965783416525150)
