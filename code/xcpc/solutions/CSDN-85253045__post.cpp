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
const int maxn=1e6+1e5+5;
const int maxm=8e6+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pli pair<ll,int>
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
int cnt,n,head[maxn];
ll dis[maxn];
bool vis[maxn];
struct edge
{
 int to,nex;ll w;
}e[maxm];
void init(int n)
{
	cnt=0;
	mem(head,-1);
	mem(vis,0);
	fill(dis,dis+maxn,8e18);
}
void add(int u,int v,ll w)
{
	e[cnt].w=w;
	e[cnt].to=v;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
priority_queue<pli,vector<pli>,greater<pli> >q;
void dijkstra(int s)
{
	q.push(pli(0,s));
	dis[s]=0;
	while(!q.empty())
	{
		pli tmp=q.top();
		q.pop();
		int u=tmp.second;
		if(vis[u])continue;
		vis[u]=1;
		for(int i=head[u];~i;i=e[i].nex)
		{
			int v=e[i].to;
			ll w=e[i].w;
			if(dis[v]>dis[u]+w)
			{
				dis[v]=dis[u]+w;
				q.push(pli(dis[v],v));
			}
		}
	}
}
int main()
{
	scanf("%d",&n);
	init(n);
	for(int i=1;i<=n+1e5;++i)
	{
		if(i-1>=1)add(i,i-1,1);
		if(2*i<=maxn)add(i,2*i,2);
		if(3*i<=maxn)add(i,3*i,3);
		if(5*i<=maxn)add(i,5*i,5);
		if(7*i<=maxn)add(i,7*i,7);
		if(11*i<=maxn)add(i,11*i,11);
		if(13*i<=maxn)add(i,13*i,13);
	}
	dijkstra(1);
	printf("%lld\n",dis[n]);
	return 0;
}
