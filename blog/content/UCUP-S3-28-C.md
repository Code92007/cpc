### 题目

![原文配图](https://picx.zhimg.com/v2-f977a3b395c50c06f5ad151db904101b_r.jpg?source=d16d100b)

2\*n(n<=500)的网格图，网格每条边有个权值，可以沿网格边走，

m(m<=1e3)个额外限制(i,j,c)，如果路径中既走了(1,i)->(1,i+1)，也走了(2,j)->(2,j+1)，则有额外代价c

现在需要从(1,1)走到(2,n)，总代价最小，输出总代价

### 思路来源

homama代码+qingyu题解

### 题解

这道题是这场ucup的签到题，难绷，爆零了，补一下

省选题当签到，不愧是毛子营

想到最小割，但是不会建图，感觉这种模型也是第一次见

被称之为切糕模型，因为有个洛谷p3227的最小割题叫切糕

完全想不到要这么建图，但是和最小割的性质确实能对应上

![原文配图](https://pic1.zhimg.com/v2-803cc193919695cf94e199fbf2edf8bc_r.jpg?source=d16d100b)

（1，i）和（1，i+1）的输入序列是a，

（2，i）和（2，i+1）的输入序列是b，

（1，i）和（2，i）的输入序列是c，

建图方法：

每一列抽象成一个点，代码里对应点[2,n]，超级源点s=1，超级汇点t=n+1

1. s连i，流量ai，其中ai是第一行指向这个点的边权，即(1,i)->(1,i+1)权值为w时，s连i+1所在点，流量为w

2. i连t，流量bi，bi是第二行的，同上，也是指向

3. i和i+1连双向边，流量ci；超级源点s连n，流量cn；2连超级汇点t，流量c1。

4. 若干条限制输入是（i，j，v），连边j+1→i+1，流量v

一些说明：

1. 割掉哪条边代表走哪条边
2. 和s连通认为下一步走第二行，和t连通认为下一步走第一行
3. 额外代价如何生效：限制是同时走a2和b4的时候有额外代价v，连边5->3

如果v没有算在代价里，s→5→3→t这条路径存在，那么s和t还是连通的，与割矛盾

而s→5→3→t保留了a4和b2，说明此时a2和b4已经被割掉，

再以代价v割掉5->3才能算割（s和t在两个集合内），也就是路径走的是a2和b4

4. 其他的说明大概在图里了，感觉充满了强行理解，但总之是能起到每条路径都表示出来、限制也生效的效果…

### 代码

```cpp
#include<bits/stdc++.h>
#include<vector>
#include<map>
#include<array>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
#define SZ(x) (int)(x.size())
const int N=505,M=5e3+10,INF=0x3f3f3f3f;
int n,m,u,v,w,a[N],b[N],c[N],level[N],head[N],cnt;
int ss,ee;
struct edge{int v,nex;ll w;}e[M];
void init(){
	cnt=0;
	memset(head,-1,sizeof head);
}
void add(int u,int v,ll w){
	e[cnt].v=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void add2(int u,int v,ll w,bool op){
	add(u,v,w);
	add(v,u,op?0:w);
}
bool bfs(int s,int t){
	queue<int>q;
	memset(level,0,sizeof level);
	level[s]=1;
	q.push(s);
	while(!q.empty()){
		int x=q.front();
		q.pop();
		if(x==t)return 1;
		for(int u=head[x];~u;u=e[u].nex){
			int v=e[u].v;ll w=e[u].w;
			if(!level[v]&&w){
				level[v]=level[x]+1;
				q.push(v);
			}
		}
	}
	return 0;
}
ll dfs(int u,ll maxf,int t){
	if(u==t)return maxf;
	ll ret=0;
	for(int i=head[u];~i;i=e[i].nex){
		int v=e[i].v;ll w=e[i].w;
		if(level[u]+1==level[v]&&w){
			ll MIN=min(maxf-ret,w);
			w=dfs(v,MIN,t);
			e[i].w-=w;
			e[i^1].w+=w;
			ret+=w;
			if(ret==maxf)break;
		}
	}
	if(!ret)level[u]=-1;
	return ret;
}
ll Dinic(int s,int t){
	ll ans=0;
	while(bfs(s,t))
	ans+=dfs(s,INF,t);
	return ans;
}
int main(){
	init();
	scanf("%d%d",&n,&m);
	ss=1,ee=n+1;
	rep(i,1,n-1)scanf("%d",&a[i]);
	rep(i,1,n)scanf("%d",&c[i]);
	rep(i,1,n-1)scanf("%d",&b[i]);
	rep(i,2,n){
		add2(ss,i,a[i-1],1);
		add2(i,ee,b[i-1],1);
	}
	rep(i,2,n-1){
		add2(i,i+1,c[i],0);
	}
	add2(ss,n,c[n],1);
	add2(2,ee,c[1],1);
	rep(i,1,m){
		scanf("%d%d%d",&u,&v,&w);
		u++;v++;
		add2(v,u,w,1);
	}
	printf("%lld\n",Dinic(ss,ee));
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/21080741587)
