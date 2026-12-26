#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int N=105,INF=1e7;
int n,m,u,v,w,dp[N][N],mp[N][N],pre[N][N];
vector<int>res;
bool upd(int &x,int y)
{
	if(x>y)
	{
		x=y;
		return 1;
	}
	return 0;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		for(int i=1;i<=n;++i)
		{
			for(int j=i+1;j<=n;++j)
			{
				mp[i][j]=mp[j][i]=INF;
				dp[i][j]=dp[j][i]=mp[i][j];
				pre[i][j]=i;pre[j][i]=j;
			}
		}
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			mp[u][v]=mp[v][u]=min(mp[u][v],w);
			dp[u][v]=dp[v][u]=mp[u][v];
		}
		int ans=INF;
		for(int k=1;k<=n;++k)
		{
			for(int i=1;i<k;++i)
			{
				for(int j=i+1;j<k;++j)
				{
					if(upd(ans,mp[k][i]+dp[i][j]+mp[j][k]))
					{
						res.clear();
						for(int x=j;x!=i;x=pre[i][x])
							res.push_back(x);
						res.push_back(i);
						res.push_back(k);
					}
				}
			}
			for(int i=1;i<=n;++i)
			{
				for(int j=1;j<=n;++j)
				{
					if(upd(dp[i][j],dp[i][k]+dp[k][j]))
					{
						pre[i][j]=pre[k][j];
					}
				}
			}
		}
		if(ans==INF)
		{
			puts("No solution.");
			continue;
		}
		else
		{
			int sz=res.size();
			for(int i=0;i<sz;++i)
				printf("%d%c",res[i]," \n"[i==sz-1]);
		}
	}
	return 0;
}
