#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <functional>
const int INF=0x3f3f3f3f;
const int maxn=1e5+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<ll,int>
#define pi acos(-1.0)
#define pb push_back
#define mp make_pair
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int n,m,k,head[2000005],cnt;
ll dis[2000005],ans;
bool vis[2000005];
struct edge{int to,nex;ll w;}e[8000005];
priority_queue<pii,vector<pii>,greater<pii> >q;
void init()
{
	for(int i=0;i<2000003;++i)
	dis[i]=8e18;
	ans=8e18;
	cnt=0;
	mem(head,-1);
	mem(vis,0);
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
	for(int j=head[u];~j;j=e[j].nex)
	{
		int v=e[j].to;
		ll w=e[j].w;
		dis[v]=w;
		q.push(pii(dis[v],v));
		//printf("v:%d %lf\n",v,dis[v]);
	}
	dis[u]=0;vis[u]=1;
	while(!q.empty())
	{
		pii tmp=q.top();
		q.pop();
		int pos=tmp.second;
		ll d=tmp.first;
		//printf("pos:%d\n",pos);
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
    int t;
	sci(t);
	while(t--)
	{
		scanf("%d%d%d",&n,&m,&k);
		init();
		int u,v;
		ll w;
		for(int j=1;j<=m;++j)
		{
		scanf("%d%d%lld",&u,&v,&w);
		u--;v--;
		for(int i=0;i<=k;++i)
		{
			add(u+i*n,v+i*n,w);
			if(i-k)//这一层还有上层
			{
				add(u+i*n,v+(i+1)*n,0);
			}
		}
	    }
		dijkstra(0);
		for(int i=0;i<=k;i++)
		ans=min(ans,dis[n-1+i*n]);
		printf("%lld\n",ans);
	}
	return 0;
}
