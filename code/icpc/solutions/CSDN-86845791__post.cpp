#include<iostream>
#include<cstdio>
#include<cmath>
typedef long long ll;
using namespace std;
//用位运算处理必备前驱
ll dp[1<<21],pre[21],a[21],b[21],ans;
int n;
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
		scanf("%lld%lld",&a[i],&b[i]);
		int num;
		scanf("%d",&num);
		for(int j=0;j<num;++j)
		{
			int pos;
			scanf("%d",&pos);
			pos--;
			pre[i]|=(1<<pos);
		}
	}
	for(int i=0;i<(1<<n);++i)
	{
		if(i&&!dp[i])continue;//都没有状态转移到该状态,说明状态非法
		int t=__builtin_popcount(i);//已经过去了t秒,做了t个题,该t+1秒了
		for(int j=0;j<n;++j)
		{
			if((pre[j]&i)!=pre[j])continue;//pre[j]含于i才可以 pre[j]|i==i是其等价写法
			if(!(i&(1<<j)))//没有j 加上j这个状态
			{
				dp[i|(1<<j)]=max(dp[i|(1<<j)],dp[i]+(t+1)*a[j]+b[j]);
				ans=max(ans,dp[i|(1<<j)]);
			}
		}
		//printf("%d:%lld\n",i,dp[i]);
	}
	printf("%lld\n",ans);
	return 0;
}
