#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
using namespace std;
const int N=105;
const int M=3005;
struct edge{int u,v;}e[M];
int mp[N][N],dis[N];
int ans,sum[N],tmp,v;
bool used[N][N][N],vis[N],ok;
int n,m;
int bfs(int s,int op)
{
	memset(vis,0,sizeof vis);
	memset(dis,0,sizeof dis);
	queue<int>q;
	q.push(s);
	vis[s]=1;
	while(!q.empty())
	{
		int u=q.front();
		q.pop();
		for(int i=1;i<=n;++i)
		{
			if(vis[i])continue;
			if(!mp[u][i]&&!mp[i][u])continue;//没边
			vis[i]=1;
			if(op==0)used[s][u][i]=used[s][i][u]=1;
			dis[i]=dis[u]+1;
			q.push(i);
		}
	}
	int tot=0;
	for(int i=1;i<=n;++i)
	{
		if(i==s)continue;
	 	if(!dis[i])return -1;//不连通
		tot+=dis[i];
	}
	return tot;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		memset(mp,0,sizeof mp);
		memset(used,0,sizeof used);
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d",&e[i].u,&e[i].v);
			mp[e[i].u][e[i].v]++;
			mp[e[i].v][e[i].u]++;
		}
		ok=1;ans=0;
		for(int i=1;i<=n&&ok;++i)
		{
			sum[i]=bfs(i,0);
			if(sum[i]==-1)ok=0;
			else ans+=sum[i];
		}
		for(int i=1;i<=m;++i)
		{
			mp[e[i].u][e[i].v]--;
			mp[e[i].v][e[i].u]--;
			if(!ok)puts("INF");
			else if(mp[e[i].u][e[i].v])printf("%d\n",ans);
			else
			{
			tmp=ans;
			bool flag=1;
			for(int j=1;j<=n;++j)
			{
				if(used[j][e[i].u][e[i].v])
				{
					tmp-=sum[j];
					int now=bfs(j,1);
					if(now==-1)
					{
						flag=0;
						break;
					}
					tmp+=now;
				}
			}
			if(!flag)puts("INF");
			else printf("%d\n",tmp);
			}
			mp[e[i].u][e[i].v]++;
			mp[e[i].v][e[i].u]++;
		}
	}
	return 0;
}
