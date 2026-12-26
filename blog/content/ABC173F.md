## 题目

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/838a2043e801cc28bce3d13f4ef9fb71.png)

## 思路来源

洛谷题解[AT\_abc173\_f Intervals on Tree 题解 - 洛谷专栏](https://www.luogu.com.cn/article/k74zerd2 "AT_abc173_f Intervals on Tree 题解 - 洛谷专栏")

## 题解

一棵树，考虑加边的过程，加一条边减少一个连通块

那么，逆向这个过程，没删一条边，就多一个连通块

树：点的个数=边的个数+1

森林：点的个数=边的个数+连通块个数

**所以，连通块个数=点的个数-边的个数**

连通块贡献=点的贡献-边的贡献，然后分开统计

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/78c19acbae7e144c93217d028a0c821c.png)

## 代码

```cpp
#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,ans;
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>n;
	for(int i=1;i<=n;i++)
		ans+=i*(n-i+1);
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		ans-=min(x,y)*(n-max(x,y)+1);
	}
	cout<<ans;
}
```

---

作者 小衣同学 · [CSDN 原文](https://blog.csdn.net/Code92007/article/details/138264876)
