#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<cmath>
using namespace std;
const int maxn=1e5+10;
const int maxm=4e5+10;
typedef long long ll;
struct node
{
	ll w;
	int u,fa;
	node(ll ww,int uu,int f):w(ww),u(uu),fa(f){
	}
};
bool operator<(node a,node b)
{
	return a.w>b.w;
}
struct edge
{
  	int v,nex,fa;
}e[maxm];
priority_queue<node>q;
int n,m,head[maxn],cnt;
ll dis[maxn];
bool vis[maxn];
void init(int n)
{
	memset(head,-1,sizeof head);
	memset(vis,0,sizeof vis);
	cnt=0;
	for(int i=1;i<=n;++i)
	dis[i]=2e18;
}
void add(int u,int v,int b)
{
	e[cnt].v=v;
	e[cnt].nex=head[u];
	e[cnt].fa=b;
	head[u]=cnt++;
}
void dijkstra(int s)
{
	dis[s]=0;
	q.push(node(dis[s],s,-1));
	while(!q.empty())
	{
		node tmp=q.top();
		q.pop();
		ll w=tmp.w;
		int u=tmp.u,fa=tmp.fa;
		if(vis[u])continue;
		vis[u]=1;
		for(int i=head[u];~i;i=e[i].nex)
		{
			int v=e[i].v,now=e[i].fa;
			int cost=(fa==now?0:1);
			if(dis[v]>dis[u]+cost)
			{
			 dis[v]=dis[u]+cost;
			 q.push(node(dis[v],v,now));
		    }
		}
	}
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		init(n);
		while(m--)
		{
			int u,v,b;
			scanf("%d%d%d",&u,&v,&b);
			add(u,v,b);
			add(v,u,b);
		}
		dijkstra(1);
		if(dis[n]==2e18)puts("-1");
		else printf("%lld\n",dis[n]);
	}
	return 0;
}
