### [题目](https://ac.nowcoder.com/acm/contest/128674/B)

![原文配图](https://picx.zhimg.com/v2-be5bdbdb68717d684f74620b064407cd_r.jpg?source=d16d100b)

### 思路来源

官方题解（实际上大家的做法都是一样的）

### 题解

注意到 $x,1,x+1,2,x+2,3,x+3,4...$ 是合法的，

并且每两个数同步进行+1操作，可以两两配对，

所以取 $x=\frac{n}{2}+1$ ，就能解决 $n$ 是偶数的情形

对于 $n$ 是奇数，可以先求出 $n-1$ ($n-1$ 是偶数）的解，然后将 $n$ 放到末尾即可

因为 $\frac{(1+(n-1))*(n-1)}{2}=n*\frac{n-1}{2}$ ，所以此时前缀和肯定是 $n$ 的倍数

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
const int N=5e5+10;
int t,n;
vector<int>ans;
void sol(int n){
    rep(i,1,n/2){
        ans.pb(n/2+i);
        ans.pb(i);
    }
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        ans.clear();
        if(n&1)sol(n-1),ans.pb(n);
        else sol(n);
        puts("YES");
        for(auto &v:ans){
            printf("%d ",v);
        }
        puts("");
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2006913292984149497)
