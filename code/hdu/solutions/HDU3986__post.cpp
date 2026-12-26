#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<cmath>
using namespace std;
const int maxn=1e3+10;
const int maxm=1e5+10;
typedef long long ll;
typedef pair<ll,int> P;
struct edge
{
	int id;
  	int v,nex;
	ll w;
	bool ok;//有没有被删
}e[maxm];
priority_queue<P,vector<P>,greater<P> >q;
int t,n,m,head[maxn],cnt;
int pre[maxn],E[maxn];
ll dis[maxn];
ll res;
bool vis[maxn];
void init1()
{
	//memset(pre,0,sizeof pre); 总是从1出发,所以pre[1]==0恒成立
	memset(head,-1,sizeof head);
	cnt=0;
}
void init2(int n)
{
	while(!q.empty())q.pop();
	memset(vis,0,sizeof vis);
	for(int i=1;i<=n;++i)
	dis[i]=2e18;
}
void add(int u,int v,ll w,bool ok)
{
	e[cnt].id=cnt;
	e[cnt].v=v;
	e[cnt].nex=head[u];
	e[cnt].w=w;
	e[cnt].ok=ok;
	head[u]=cnt++;
}
void dijkstra(int s,int op)
{
	dis[s]=0;
	q.push(P(dis[s],s));
	while(!q.empty())
	{
		P tmp=q.top();
		q.pop();
		ll level=tmp.first;
		int u=tmp.second;
		if(vis[u])continue;
		vis[u]=1;
		for(int i=head[u];~i;i=e[i].nex)
		{
			int v=e[i].v,id=e[i].id;
			ll w=e[i].w;
			bool ok=e[i].ok;
			if(!ok)continue;
			if(dis[v]>dis[u]+w)
			{
			 dis[v]=dis[u]+w;
			 if(op)pre[v]=u,E[v]=id;
			 q.push(P(dis[v],v));
		    }
		}
	}
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d%d",&n,&m);
		init1();init2(n);
		while(m--)
		{
			int u,v;ll w;
			scanf("%d%d%lld",&u,&v,&w);
			add(u,v,w,1);
			add(v,u,w,1);
		}
		dijkstra(1,1);
		if(dis[n]==2e18)
		{
			puts("-1");
			continue;
		}
		res=dis[n];
		for(int u=n;u;u=pre[u])
		{
			int Edge=E[u];
			e[Edge].ok=0;
			e[Edge^1].ok=0;
			init2(n);
			dijkstra(1,0);
			res=max(res,dis[n]);
			e[Edge].ok=1;
			e[Edge^1].ok=1;
		}
		printf("%lld\n",res==2e18?-1:res);
	}
	return 0;
}
