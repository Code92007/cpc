#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int t,k,n,a[5005];
int dp[1005][5005];//dp[i][j]:只考虑前i个人前j根筷子的最小代价
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d%d",&k,&n);
		for(int i=n;i>=1;--i)
		scanf("%d",&a[i]);
		memset(dp,0,sizeof dp);
		for(int i=1;i<=k+8;++i)
		{
			dp[i][3*i]=dp[i-1][3*i-2]+(a[3*i]-a[3*i-1])*(a[3*i]-a[3*i-1]);
			for(int j=3*i+1;j<=n;++j)
			dp[i][j]=min(dp[i][j-1],dp[i-1][j-2]+(a[j]-a[j-1])*(a[j]-a[j-1]));
		}
		printf("%d\n",dp[k+8][n]);
	}
	return 0;
}
