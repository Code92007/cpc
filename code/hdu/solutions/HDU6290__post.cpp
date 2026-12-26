#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<cmath>
using namespace std;
const int maxn=1e5+10;
const int maxm=2e5+10;
typedef long long ll;
typedef pair<ll,int> P;
struct edge
{
  	int v,nex;
	ll a,b;
}e[maxm];
priority_queue<P,vector<P>,greater<P> >q;
int t,n,m,head[maxn],cnt;
ll dis[maxn];
bool vis[maxn];
void init(int n)
{
	while(!q.empty())q.pop();
	memset(head,-1,sizeof head);
	memset(vis,0,sizeof vis);
	cnt=0;
	for(int i=1;i<=n;++i)
	dis[i]=2e18;
}
void add(int u,int v,ll a,ll b)
{
	e[cnt].v=v;
	e[cnt].nex=head[u];
	e[cnt].a=a;
	e[cnt].b=b;
	head[u]=cnt++;
}
void dijkstra(int s)
{
	dis[s]=1;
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
			int v=e[i].v;
			ll a=e[i].a,b=e[i].b;
			if(log2((dis[u]+a*1.0)/dis[u])<b)continue;
			if(dis[v]>dis[u]+a)
			{
			 dis[v]=dis[u]+a;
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
		init(n);
		while(m--)
		{
			int u,v;ll a,b;
			scanf("%d%d%lld%lld",&u,&v,&a,&b);
			add(u,v,a,b);
		}
		dijkstra(1);
		if(dis[n]==2e18)puts("-1");
		else printf("%lld\n",(ll)(log2(dis[n])));
	}
	return 0;
}
