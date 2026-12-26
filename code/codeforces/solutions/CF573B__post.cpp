#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int n,dp[maxn],ans;
int main()
{
	scanf("%d",&n);
	dp[0]=dp[n+1]=0;//便于让1和n只用一次就消失
	//每个长条消失所用次数不会超过它的高度
	for(int i=1;i<=n;++i)
	scanf("%d",&dp[i]);
	for(int i=1;i<=n;++i)
	dp[i]=min(dp[i],dp[i-1]+1);
	for(int i=n;i>=1;--i)
	dp[i]=min(dp[i],dp[i+1]+1);
	for(int i=1;i<=n;++i)
	ans=max(ans,dp[i]);
	printf("%d\n",ans);
	return 0;
}
