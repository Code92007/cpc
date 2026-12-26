### 题目

![原文配图](https://picx.zhimg.com/v2-a1e3e2743e0f3f8ab69f7da52a21a93a_r.jpg?source=d16d100b)

### 思路来源

官方题解

### 题解

![原文配图](https://pica.zhimg.com/v2-c1f6c8807b225d65b733f1b3bd7c15dc_r.jpg?source=d16d100b)

![原文配图](https://pic1.zhimg.com/v2-1c63fd69905ae37908a39a33432d2d00_r.jpg?source=d16d100b)

题解已经说得很详细了，美中不足的就是，只告诉我为什么是对的，没有告诉我怎么想到

我感觉我也想不到这个结论，感觉可能和逆序对有关，但没想到是这个式子

### 代码

```cpp
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
#include<map>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
struct BitPre{ // 求前缀和(可改为max等)
	int n,tr[N];
	void init(int _n){
		n=_n;
		memset(tr,0,(n+1)*sizeof(*tr));
	}
	void add(int x,int v){
		for(int i=x;i<=n;i+=i&-i)
		tr[i]+=v;
	}
	int sum(int x){
		int ans=0;
		for(int i=x;i;i-=i&-i)
		ans+=tr[i];
		return ans;
	}
}tr;
int n,p[N];
ll ans;
int main(){
    sci(n);
    rep(i,1,n){
        sci(p[i]);
    	if(p[i]<i)ans+=i-p[i];
    }
	ans*=2;
    tr.init(n);
	rep(i,1,n){
        ans-=i-1-tr.sum(p[i]);
        tr.add(p[i],1);
	}
    ptlle(ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2062352464238612672)
