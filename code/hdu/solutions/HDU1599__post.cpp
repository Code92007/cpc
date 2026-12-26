#include<bits/stdc++.h>
using namespace std;
const int N=105,INF=1e7;
int n,m,u,v,w,dp[N][N],mp[N][N];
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
					ans=min(ans,mp[k][i]+dp[i][j]+mp[j][k]);
				}
			}
			for(int i=1;i<=n;++i)
			{
				for(int j=1;j<=n;++j)
				{
					dp[i][j]=min(dp[i][j],dp[i][k]+dp[k][j]);
				}
			}
		}
		if(ans==INF)puts("It's impossible.");
		else printf("%d\n",ans);
	}
	return 0;
}
