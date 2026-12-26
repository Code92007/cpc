#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,int> pii;
const ll INF=2e18;
const int N=1e6,M=2e6;
//minn==1e3*500+1e3 1e3条共链地铁1e3虚点 minm=1e3*500*2 1e3条链完全重合 +1e3*500*2 1e3个虚点每个连500个点
using namespace std;
int n,m,s,t;
int a,b,c,last,v;
int head[N],cnt;
ll dis[N];
bool vis[N];
struct edge{int to,nex;ll w;}e[M];
priority_queue<pii,vector<pii>,greater<pii> >q;
void init()
{
	cnt=0;
	for(int i=0;i<N;++i)
	{
		dis[i]=INF;
		head[i]=-1;
	}
}
void add(int u,int v,ll w)
{
	e[cnt].to=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void dijkstra(int u)
{
	while(!q.empty())q.pop();
	memset(vis,0,sizeof vis);
	for(int j=head[u];~j;j=e[j].nex)
	{
		int v=e[j].to;
		ll w=e[j].w;
		dis[v]=w;
		q.push(pii(dis[v],v));
	}
	dis[u]=0;vis[u]=1;
	while(!q.empty())
	{
		pii tmp=q.top();
		q.pop();
		int pos=tmp.second;
		ll d=tmp.first;
		if(vis[pos])continue;
		vis[pos]=1;
		for(int i=head[pos];~i;i=e[i].nex)
		{
			int v=e[i].to;
			ll w=e[i].w;
		    if(dis[v]>dis[pos]+w)
		    {
		    dis[v]=dis[pos]+w;
		    q.push(pii(dis[v],v));
		    }
		}
    }
}
int main()
{
	scanf("%d%d%d%d",&n,&m,&s,&t);
	init();
	for(int i=0;i<m;++i)
	{
		scanf("%d%d%d",&a,&b,&c);
		last=-1;
		for(int j=0;j<c;++j)
		{
			scanf("%d",&v);
			if(~last)
			{
				add(i*n+last,i*n+v,b);
				add(i*n+v,i*n+last,b);
			}
			//进虚点不需要花费 离开虚点相当于起步
			add(i*n+v,m*n+v,0);
			add(m*n+v,i*n+v,a);
			last=v;
		}
	}
	dijkstra(m*n+s);//从虚点出发
	if(dis[m*n+t]==INF)dis[m*n+t]=-1;
	printf("%lld\n",dis[m*n+t]);
	return 0;
}
