#include <bits/stdc++.h>
using namespace std;
const int N=1e4+10;
const int INF=0x3f3f3f3f;
const int K=2e4;
int n,k,dp[K+10],ans;
int a[55],b[55],c[55];
int main()
{
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	for(int i=1;i<=n;++i)
	scanf("%d",&b[i]);
	for(int i=1;i<=n;++i)
	scanf("%d",&c[i]);
	ans=INF;
	memset(dp,INF,sizeof dp);
	dp[0]=0;
	for(int i=1;i<=n;++i)
	{
		for(int j=K;j>=a[i]-1;--j)
		{
			dp[j]=min(dp[j],dp[j-(a[i]-1)]+c[i]);
		}
	}
	for(int i=k;i<=K;++i)
	ans=min(ans,dp[i]);
	memset(dp,INF,sizeof dp);
	dp[0]=0;
	for(int i=1;i<=n;++i)
	{
		for(int j=K;j>=b[i]-1;--j)
		{
			dp[j]=min(dp[j],dp[j-(b[i]-1)]+c[i]);
		}
	}
	for(int i=k;i<=K;++i)
	ans=min(ans,dp[i]);
	memset(dp,INF,sizeof dp);
	dp[0]=0;
	for(int i=1;i<=n;++i)
	{
		for(int j=K;j>=a[i]+b[i];--j)
		{
			dp[j]=min(dp[j],dp[j-(a[i]+b[i])]+c[i]);
		}
	}
	for(int i=2*k-1;i<=K;++i)//保证和为i时 最多的那个>=k
	ans=min(ans,dp[i]);
	printf("%d\n",ans==INF?-1:ans);
	return 0;
}
