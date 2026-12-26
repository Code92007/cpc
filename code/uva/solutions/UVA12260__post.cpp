#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
struct node
{
	int p,j;
}e[N];
bool operator<(node a,node b)
{
	return a.p>b.p||(a.p==b.p&&a.j<b.j);
}
int t,n,k;
int sum,dp[N][N],cost[N][N];
char s[10];
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d",&n);
		scanf("%s",s);
		if(s[0]=='P')k=1;
		else k=0;
		sum=0;
		for(int i=1;i<=n;++i)
		{
			scanf("%d%d",&e[i].p,&e[i].j);
			sum+=e[i].p;
		}
		sort(e+1,e+n+1);
		memset(dp,0,sizeof dp);
		memset(cost,0,sizeof cost);
		for(int i=1;i<=n-k;++i)
		{
			for(int j=1;j<=(i+1)/2;++j)
			{
				if(dp[i-1][j]>dp[i-1][j-1]+e[i+k].j)
				dp[i][j]=dp[i-1][j],cost[i][j]=cost[i-1][j];
				else if(dp[i-1][j]==dp[i-1][j-1]+e[i+k].j)
				dp[i][j]=dp[i-1][j],cost[i][j]=min(cost[i-1][j],cost[i-1][j-1]+e[i+k].p);
				else dp[i][j]=dp[i-1][j-1]+e[i+k].j,cost[i][j]=cost[i-1][j-1]+e[i+k].p;
			}
		}
		printf("%d %d\n",sum-cost[n-k][(n-k+1)/2],dp[n-k][(n-k+1)/2]);
	}
	return 0;
}
