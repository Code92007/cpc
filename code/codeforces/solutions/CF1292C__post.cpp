#include<bits/stdc++.h>
using namespace std;
const int N=3e3+10;
typedef long long ll;
int n,u,v;
ll dp[N][N],ans;
int sz[N][N],par[N][N];
vector<int>e[N];
//dp[x][y]代表x-y链上的最大值
//sz[x][y]代表以x为根时y的子树大小
//fa[x][y]代表以x为根时y的父亲
void dfs(int u,int fa,int rt)
{
	sz[rt][u]=1;
	par[rt][u]=fa;
	for(int i=0;i<e[u].size();++i)
	{
		int v=e[u][i];
		if(v==fa)continue;
		dfs(v,u,rt);
		sz[rt][u]+=sz[rt][v];
	}
}
ll solve(int x,int y)
{
	if(x==y)return 0;
	if(~dp[x][y])return dp[x][y];
	dp[x][y]=sz[x][y]*sz[y][x]+max(solve(x,par[x][y]),solve(par[y][x],y));
	return dp[x][y];
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<n;++i)
	{
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;++i)
	{
		dfs(i,-1,i);
	}
	memset(dp,-1,sizeof dp);
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=n;++j)
		{
			ans=max(ans,solve(i,j));
		}
	}
	printf("%lld\n",ans);
	return 0;
}
