#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
using namespace std;
#define fi first
#define se second
typedef pair<int,int> P;
const int INF=0x3f3f3f3f;
const int N=505;
int n,m,p,u,v,w;
int dis[N],in[N];
vector<P>E[N];
bool vis[N];
void add(int u,int v,int w)
{
	E[u].push_back(P(v,w));
}
bool spfa(int s)//a-b>=c,add(b,a,c)
{
	dis[s]=0;
	queue<int>q;
	q.push(s);
	vis[s]=1;in[s]++;//当前在队列中
	while(!q.empty())
	{
		int u=q.front();
		q.pop();
		vis[u]=0;
		for(int i=0;i<E[u].size();++i)
		{
			int v=E[u][i].fi,w=E[u][i].se;
			if(dis[v]>dis[u]+w)
			{
				dis[v]=dis[u]+w;
				if(!vis[v])
				{
					q.push(v);
					vis[v]=1;in[v]++;
					if(in[v]>n)return 1;
				}
			}
		}
	}
	return 0;
}
int main()
{
	int T;
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d%d%d",&n,&m,&p);
		for(int i=1;i<=n;++i)
		{
			dis[i]=INF;
			vis[i]=in[i]=0;
			E[i].clear();
		}
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			add(u,v,w);add(v,u,w);
		}
		for(int i=1;i<=p;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			add(u,v,-w);
		}
		puts(spfa(1)?"YES":"NO");
 	}
	return 0;
}
