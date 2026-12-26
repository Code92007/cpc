### 题目

![原文配图](https://pic1.zhimg.com/v2-2e9aa5c6507de18424b38df04d71f679_r.jpg?source=d16d100b)

### 思路来源

乱搞ac

### 题解

假设当前从 S[i] 开始切一段。 随着段长增加，不同字符的数量只会增加。

因此一定存在一个最长合法长度 L[i]，所有合法长度恰好是：

$$1,2,\ldots,L[i]$$

也就是说，从位置 i 可以转移到：

$$i+1,i+2,\ldots,i+L[i]$$

### 如何计算 `L[i]`

先求：

```text
S[i...] 和 T 的最长公共前缀长度 x
```

- 如果已经比较到字符串末尾，说明完全匹配，`L[i]` 就是最大可比较长度。
- 否则第 `x` 个字符是第一次不同。这个不同可以被允许。
- 跳过它，再求一次最长公共前缀长度 `y`。
- 第二次匹配结束的位置就是第二个不同字符，因此：
- $$L[i]=x+1+y$$  
  最长公共前缀可以通过字符串哈希加二分，在 `O(log |T|)` 内求出。

### DP

对于已经切完的前缀 `S[0..i)`，维护三个值：

- `ways[i]`：切分方案数
- `sum[i]`：所有方案的段数之和
- `square[i]`：所有方案的段数平方和

假设某个方案原来有 `k` 段，添加一段后变成 `k+1`：

$$(k+1)^2=k^2+2k+1$$  
所以从位置 i 转移出去时：

```text
新方案数       = ways[i]
新段数和       = sum[i] + ways[i]
新段数平方和   = square[i] + 2 * sum[i] + ways[i]
```

这些值要同时加到区间：

```text
[i + 1, i + L[i]]
```

使用差分数组即可做到每次 `O(1)` 匤间更新。

最终答案是 `square[n]`。

自己的代码中，整理了一个多哈希的板子，

用的时候需要给两个串拼起来，中间接未出现过的字符，

例如，本题中，w=t+'#'+s。

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,M=2e6+10,MOD=998244353;
char s[N],t[N],w[M];
int n,m,up,f[N],way[N],sum[N],sq[N];
namespace Hash{
    const int K=2;
    const int bs[K]={19260817,19491001};
    const int mod[K]={1000000007,1000000009};
    int hs[K][M],pw[K][M];
    int cal(int k,int l,int r){
        int *val=hs[k],*base=pw[k];
        int w=mod[k];
        return (val[r]-1ll*val[l-1]*base[r-l+1]%w+w)%w;
    }
    void init(char *w,int up){
        for(int k=0;k<K;++k){
            int *val=hs[k],*base=pw[k];
            int B=bs[k],W=mod[k];
            val[0]=base[0]=1;
            for(int i=1;i<=up;++i){
                base[i]=1ll*base[i-1]*B%W;
                val[i]=(1ll*val[i-1]*B+w[i])%W;
            }
        }
    }
    bool same(int x,int y,int len){
        for(int k=0;k<K;++k){
            if(cal(k,x,x+len-1)!=cal(k,y,y+len-1))return 0;
        }
        return 1;
    }
    int lcp(int x,int y){
        if(x>up || y>up)return 0;
        int l=0,r=up-max(x,y)+1;
        while(l<=r){
            int mid=(l+r)/2;
            if(same(x,y,mid))l=mid+1;
            else r=mid-1;
        }
        return r;
    }
}
using namespace Hash;
void add(int &x,int y){
    x+=y;
    if(x>=MOD)x-=MOD;
}
void add(int *a,int l,int r,int v){
    add(a[l],v);
    add(a[r+1],MOD-v);
}
int main(){
    scanf("%s%s",s+1,t+1);
    n=strlen(s+1);
    m=strlen(t+1);
    up=n+m+1;
    sprintf(w+1,"%s#%s",t+1,s+1);
    init(w,up);
    int s0=0,s1=0,s2=0;
    add(way,1,1,1);
    for(int i=1;i<=n+1;++i){
        add(s0,way[i]);
        add(s1,sum[i]);
        add(s2,sq[i]);
        if(i==n+1)break;
        int lim=min(m,n-i+1);
        int st=m+1+i;
        int fir=min(lcp(1,st),lim);
        if(fir==lim)f[i]=lim;
        else{
            int sec=lcp(fir+2,st+fir+1);
            f[i]=min(fir+sec+1,lim);
        }
        int n1=(s0+s1)%MOD;
        int n2=(s2+2ll*s1+s0)%MOD;
        int L=i+1,R=i+f[i];
        add(way,L,R,s0);
        add(sum,L,R,n1);
        add(sq,L,R,n2);
    }
    printf("%d\n",s2);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2082103054128756598)
