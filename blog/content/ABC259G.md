### 题目

![原文配图](https://pica.zhimg.com/v2-921151c4a7dd5dc7addbb2f06304d549_r.jpg?source=d16d100b)

### 思路来源

乱搞ac

### 题解

**第一种**

考虑最小割，超级源点S、行点i、列点j、超级汇点T，

行i和列j都不选、只选i、只选j、ij都选这四种情况需要和切i-j、切S-i、切j-T对应，

其中，aij为负对ij不能都选的限制，必须放在ij这条边上，

aij为负划给一边的时候，不能两个都选，

所以只能是ij划给S认为是选j没选i，划给T认为是选i没选j，

所以有S-i代表选i的损失（负代价之和的绝对值），T-j代表选j的损失，

但是此时割掉ij无法区分ij全选还是全没选，

所以ij之间需要建有向边，

aij为正连边i->j代价aij，割掉aij时，S->i联通、j->T联通表示ij都不选损失掉的正代价，

aij为负连边j->i代价INF，割掉aij时，有反向流量i->j，此时S->j联通i->T联通表示ij都选，

但因为代价INF所以割不掉，最后答案是全局正代价和-最小割

**第二种**

这题有对偶的建法，也就是行i划给S表示选i、列j划给T表示选j，

这样最小割本身就限制了i、j不会放一起选，

所以S-i需要表示选i行得到的收益，j-T表示选j列得到的收益，

割掉i-j时的aij为正表示同时选i、j时aij被加了两遍应该减掉一遍，

aij为负仍然设置为INF表示不可割

最后答案是正行代价和+正列代价和-最小割

先认为行都选、列都选，因为有一些多算了要减掉

**那要么这行不选了，要么这列不选了，要么这个格子不选了**

这样会好理解很多，不过和第一种也是等价的

### 代码1（第一种建图）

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
const ll INF=1e14,N=210,M=2*N*N+10;
int level[N],head[N],cnt;
int n,m,a[N][N],ss,ee;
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
	if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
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
    ll psum=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            scanf("%d",&a[i][j]);
            if(a[i][j]>0)psum+=a[i][j];
        }
    }
    ss=n+m+1,ee=n+m+2;
    for(int i=1;i<=n;++i){
        ll nsum=0;
        for(int j=1;j<=m;++j){
            if(a[i][j]<0)nsum+=abs(a[i][j]);
        }
        add2(ss,i,nsum,1);
    }
    for(int j=1;j<=m;++j){
        ll nsum=0;
        for(int i=1;i<=n;++i){
            if(a[i][j]<0)nsum+=abs(a[i][j]);
        }
        add2(n+j,ee,nsum,1);
    }
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            if(a[i][j]>=0){
                add2(i,n+j,a[i][j],1);
            }
            else{
                add2(n+j,i,INF,1);
            }
        }
    }
    printf("%lld\n",psum-Dinic(ss,ee));
    return 0;
}
/*
考虑最小割，超级源点S行点i列点j超级汇点T，
行i和列j都不选、只选i、只选j、ij都选这四种情况需要和切i-j、切S-i、切j-T对应，
其中aij为负对ij不能都选的限制必须放在ij这条边上，
aij为负划给一边的时候不能两个都选，
所以只能是ij划给S认为是选j没选i，划给T认为是选i没选j，
所以有S-i代表选i的损失（负代价之和的绝对值），T-j代表选j的损失，
但是此时割掉ij无法区分ij全选还是全没选，
所以ij之间需要建有向边，
aij为正连边i->j代价aij，割掉aijS->i联通j->T联通表示ij都不选损失掉的正代价，
aij为负连边j->i代价INF，割掉aij时有反向流量i->j此时s->j联通i->t联通表示ij都选，
但因为代价INF所以割不掉，最后答案是全局正代价和-最小割
*/
```

### 代码2（第二种建图）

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
const ll INF=1e14,N=210,M=2*N*N+10;
int level[N],head[N],cnt;
int n,m,a[N][N],ss,ee;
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
	if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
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
    ll psum=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            scanf("%d",&a[i][j]);
        }
    }
    ss=n+m+1,ee=n+m+2;
    for(int i=1;i<=n;++i){
        ll sum=0;
        for(int j=1;j<=m;++j){
        	sum+=a[i][j];
        }
        if(sum>=0){
		psum+=sum;
		add2(ss,i,sum,1);
	}
    }
    for(int j=1;j<=m;++j){
        ll sum=0;
        for(int i=1;i<=n;++i){
    		sum+=a[i][j];
        }
        if(sum>=0){
		psum+=sum;
		add2(n+j,ee,sum,1);
	}
    }
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            if(a[i][j]>=0){
                add2(i,n+j,a[i][j],1);
            }
            else{
                add2(i,n+j,INF,1);
            }
        }
    }
    printf("%lld\n",psum-Dinic(ss,ee));
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2104035553956073621)
