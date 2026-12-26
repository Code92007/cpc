#include <iostream>
#include <algorithm>
#include <string>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <bitset>
#include <functional>
typedef long long ll;
const ll INF=9999999999999999;
const int mod=1e9+7;
const double eps=1e-7;
const int maxn=2000005;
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
struct edge
{
	int nex,to,w;
}e[maxn];
int head[maxn],cnt,tot,n,m,ans[maxn],num;
ll dis1[maxn],disn[maxn];//1节点跑一遍dijkstra,n节点跑一遍
priority_queue<pli,vector<pli>,greater<pli> >q;
bool vis[maxn];
void init(int n)
{
	while(q.size())q.pop();
	mem(head,-1);
	mem(ans,0);
	mem(e,0);
	rep(i,0,maxn-1)
	{
		dis1[i]=INF;
		disn[i]=INF;
	}
	num=0;//ans的个数
	cnt=0;//边标号
	tot=n;//虚拟节点初始标号
}
void add(int u,int v,int w)
{
	e[cnt].to=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void dijkstra(ll dis[],int u)
{
  while(q.size())q.pop();
  mem(vis,0);
  for(int i=head[u];~i;i=e[i].nex)
  {
  	int v=e[i].to;
	ll w=e[i].w;
  	dis[v]=w;
  	q.push(pli(dis[v],v));
  }
  dis[u]=0;vis[u]=1;
  while(!q.empty())
  {
  	pli tmp=q.top();
  	ll fir=tmp.first;
	int sec=tmp.second;
  	q.pop();
  	if(vis[sec])continue;
  	vis[sec]=1;
  	for(int i=head[sec];~i;i=e[i].nex)
  	{
  		int v=e[i].to;
		ll w=e[i].w;
  		if(dis[v]>dis[sec]+w)
  		{
  			dis[v]=dis[sec]+w;
  			q.push(pli(dis[v],v));
  		}
  	}
  }
}
int main()
{
   int t;
   sci(t);
   rep(k,1,t)
   {
   	sci(n),sci(m);
   	init(n);
   	int t,s;
   	rep(i,0,m-1)
   	{
   		sci(t),sci(s);
   		rep(j,0,s-1)
   		{
   			int u;
			sci(u);u--;
			add(u,tot,t);
			add(tot,u,0);
   		}
   		tot++;//虚拟节点
   	}
   	printf("Case #%d: ",k);
   	dijkstra(dis1,0);
   	if(dis1[n-1]==INF)
   	{
   		puts("Evil John");
   		continue;
   	}
   	dijkstra(disn,n-1);
        ll res=INF;
     	rep(i,0,n-1)
        {
   	ll deed=max(dis1[i],disn[i]);
   	res=min(res,deed);
        }
        printf("%lld\n",res);
        rep(i,0,n-1)
     	{
   	ll tmp=max(dis1[i],disn[i]);
        if(tmp==res)ans[num++]=i+1;
    	}
        printf("%lld",ans[0]);
     	rep(i,1,num-1)printf(" %lld",ans[i]);
    	puts("");
   }
   return 0;
}
