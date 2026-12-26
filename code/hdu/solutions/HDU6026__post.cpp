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
#define pii pair<double,int>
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
int head[1005],cnt,n,in[1005],dis[1005];
char tmp[1005];
bool vis[1005];
struct edge{int to,nex,w;}e[1<<20];
priority_queue<pii,vector<pii>,greater<pii> >q;
void init()
{
	cnt=0;
	mem(dis,INF);
	mem(head,-1);
	mem(vis,0);
	mem(in,0);
}
void add(int u,int v,double w)
{
	e[cnt].to=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void dijkstra(int u)
{
	dis[u]=0;
	q.push(pii(0,0));
	while(!q.empty())
	{
		pii tmp=q.top();
		q.pop();
		int fi=tmp.first,se=tmp.second;
		if(vis[se])continue;
		vis[se]=1;
		for(int i=head[se];~i;i=e[i].nex)
		{
			int v=e[i].to,w=e[i].w;
			if(dis[v]>dis[se]+w)
			{
				dis[v]=dis[se]+w;
				q.push(pii(dis[v],v));
				in[v]=0;
			}
			else if(dis[v]==dis[se]+w)
			{
				in[v]++;
			}
		}
	}
}
int main()
{
    while(~scanf("%d",&n))
    {
    	init();
    	rep(i,0,n-1)
    	{
    		scanf("%s",tmp);
    		rep(j,0,n-1)
    		{
    			if(tmp[j]=='0')continue;
    			else add(i,j,tmp[j]-'0');
    		}
    	}
    	dijkstra(0);
    	ll ans=1;
    	rep(i,1,n-1)
		{
		 ans*=(1+in[i]);
		 if(ans>=mod)ans%=mod;
	    }
    	printf("%lld\n",ans);
    }
	return 0;
}
