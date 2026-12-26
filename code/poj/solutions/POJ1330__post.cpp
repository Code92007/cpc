#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<cmath>
using namespace std;
const int maxn=2e4+10;
vector<int>E[maxn];
int T,n,u,v;
int dfn[2*maxn],tot;//欧拉序
int dep[2*maxn];//各顶点深度
int id[maxn];//各顶点第一次出现下标
int dp[maxn][20];
bool vis[maxn];
void dfs(int u,int fa,int d)
{
	id[u]=++tot;
	dfn[tot]=u;
	dep[tot]=d;
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		if(v==fa)continue;
		dfs(v,u,d+1);
		dfn[++tot]=u;
		dep[tot]=d;
	}
}
void ST()
{
	for(int i=1;i<=tot;++i)
	dp[i][0]=i;//存的是最小值的下标
	for(int len=1;(1<<len)<=tot;++len)
	{
		for(int l=1;l+(1<<len)-1<=tot;++l)
		{
			if(dep[dp[l][len-1]]<dep[dp[l+(1<<(len-1))][len-1]])dp[l][len]=dp[l][len-1];
			else dp[l][len]=dp[l+(1<<(len-1))][len-1];
		}
	}
}
int RMQ(int l,int r)//返回最小值下标
{
	int len=log(r-l+1)/log(2);
	if(dep[dp[l][len]]<dep[dp[r-(1<<len)+1][len]])return dp[l][len];
	else return dp[r-(1<<len)+1][len];
}
int lca(int u,int v)
{
	int mn=min(id[u],id[v]);
	int mx=max(id[u],id[v]);
	return dfn[RMQ(mn,mx)];
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d",&n);
		for(int i=1;i<=n;++i)
		E[i].clear();
		memset(vis,0,sizeof vis);
		memset(id,0,sizeof id);
	    memset(dep,0,sizeof dep);
	    memset(dfn,0,sizeof dfn);
		for(int i=1;i<n;++i)
		{
		    scanf("%d%d",&u,&v);
			E[u].push_back(v);
			vis[v]=1;
		}
		for(int i=1;i<=n;++i)
		{
			if(!vis[i])
			{
				dfs(i,-1,0);
				break;
			}
		}
		ST();
		scanf("%d%d",&u,&v);
		printf("%d\n",lca(u,v));
	}
	return 0;
}
