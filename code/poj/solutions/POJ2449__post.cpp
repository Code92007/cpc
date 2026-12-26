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
#define pii pair<int,int>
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
int n,m,s,t,k;
int head[1005],cnt,rehead[1005],qq[5005];
bool vis[1005];
int dis[1005];
struct edge{int to,nex,w;}e[100005],re[100005];
struct node
{
   int g;//当前已走
   int f;//总
   int id;//节点号
   node(int a,int b,int c):g(a),f(b),id(c){
   }
};
bool operator>(node a,node b)
{
	if(a.f!=b.f)return a.f>b.f;
	return a.g>b.g;
}
priority_queue<pii,vector<pii>,greater<pii> >q;
priority_queue<node,vector<node>,greater<node> >p;
void init()
{
	mem(head,-1);
	cnt=0;
	mem(rehead,-1);
	mem(vis,0);
}
void add(int u,int v,int w)
{
	e[cnt].to=v;//u->v
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt;
	re[cnt].to=u;//v->u
	re[cnt].w=w;
	re[cnt].nex=rehead[v];
	rehead[v]=cnt++;
}

void spfa(int src)
{
    for(int i = 1; i <= n; i++) dis[i] = INF;
    mem(vis,0);
    int h = 0, t = 1;
    qq[0] = src;
    dis[src] = 0;
    while(h < t)
    {
        int u = qq[h++];
        vis[u] = 0;
        for(int i = rehead[u] ; i != -1; i = re[i].nex)
        {
            int v = re[i].to;
            int w = re[i].w;
            if(dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if(!vis[v])
                {
                    qq[t++] = v;
                    vis[v] = 1;
                }
            }
        }
    }
}
int astar(int s,int t)
{
	int num=0;
	if(s==t)k++;//注意这里，我们把s->s视作为0的最短路
	if(dis[s]==INF)return -1;
	while(!p.empty())p.pop();
	p.push(node(0,dis[s],s));//以t为视角的距离
	while(!p.empty())
	{
		node tmp=p.top();
		p.pop();
		int g=tmp.g,f=tmp.f,u=tmp.id;
		if(u==t)
		{
		 num++;
		 if(num==k)return g;
	    }
		for(int j=head[u];~j;j=e[j].nex)
		{
			int v=e[j].to,w=e[j].w;
			p.push(node(g+w,g+w+dis[v],v));
		}
	}
	return -1;
}
int main()
{
    while(~scanf("%d%d",&n,&m))
    {
    init();
    rep(i,0,m-1)
    {
    	int u,v,w;
    	scanf("%d%d%d",&u,&v,&w);
    	add(u,v,w);
    }
    scanf("%d%d%d",&s,&t,&k);
    spfa(t);//对终点dijkstra
	printf("%d\n",astar(s,t));
    }
	return 0;
}
