#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
const int INF=0x3f3f3f3f;
int n,m,T;
int dp[N][N],pre[N][N];
int u,v,w;
int ans,res[N],cnt;
struct node
{
	int u,v,w;
	void read()
	{
		scanf("%d%d%d",&u,&v,&w);
	}
}e[N];
int main()
{
	scanf("%d%d%d",&n,&m,&T);
	for(int i=1;i<=m;++i)
	{
		e[i].read();
	}
	memset(dp,INF,sizeof dp);
	dp[1][1]=0;
	for(int i=2;i<=n;++i)
	{
		for(int j=1;j<=m;++j)
		{
			u=e[j].u;v=e[j].v;w=e[j].w;
			if(dp[v][i]>dp[u][i-1]+w)
			{
				dp[v][i]=dp[u][i-1]+w;
				pre[v][i]=u;
			}
		}
	}
	for(int i=n;i>=1;--i)
	{
		if(dp[n][i]<=T)
		{
			ans=i;
			break;
		}
	}
	printf("%d\n",ans);
	for(int i=n;i!=1;i=pre[i][ans--])
	res[cnt++]=i;
	res[cnt++]=1;
	for(int i=cnt-1;i>=0;--i)
	printf("%d%c",res[i]," \n"[!i]);
	return 0;
}
