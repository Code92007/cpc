#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
const int maxn=1e5;//同时也是偏移量 offset
const int INF=0x3f3f3f3f;
int ans,n,a,b;
int now,last;//滚动数组
int low,high;
int dp[2][2*maxn+5];
//dp[i][j]=max(dp[i-1][j-a]+b,dp[i-1][j]);
//本次选择 是对第i个数的选择
//max的都需要初始化最小值
int main()
{
	scanf("%d",&n);
	now=0;last=1;
	for(int i=0;i<2;++i)
	{
		for(int j=-1000*n;j<=1000*n;++j)
		dp[i][j+maxn]=-INF;
	}
	dp[now][maxn]=0;
	for(int i=0;i<n;++i)
	{
		scanf("%d%d",&a,&b);
		swap(now,last);//下一轮
		for(int j=-1000*n;j<=1000*n;++j)
		dp[now][j+maxn]=dp[last][j+maxn];
		low=max(-1000*n,-1000*n-a),high=min(1000*n,1000*n-a);
		for(int j=low;j<=high;++j)
		dp[now][j+a+maxn]=max(dp[now][j+a+maxn],dp[last][j+maxn]+b);
	}
	ans=-INF;
	for(int j=0;j<=1000*n;++j)
	if(dp[now][j+maxn]>=0)ans=max(ans,dp[now][j+maxn]+j);
	printf("%d\n",ans);
	return 0;
}
