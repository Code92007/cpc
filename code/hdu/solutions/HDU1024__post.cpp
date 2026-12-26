#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int INF=0x3f3f3f3f;
const int N=1e6+10;
//dp[i] 选上第i个数 分成当前段数(不妨为k)的最大值
//mx[i] 在[1,i]中 分成上一段数(不妨为k-1)的最大值
int m,n,a[N],dp[N],mx[N],tmp;
int main()
{
	while(~scanf("%d%d",&m,&n))
	{
		for(int i=0;i<=n;++i)
		dp[i]=mx[i]=0;
		for(int i=1;i<=n;++i)
		scanf("%d",&a[i]);
		for(int i=1;i<=m;++i)
		{
			tmp=-INF;
			for(int j=i;j<=n;++j)//至少i个数才能分成i段
			{
				dp[j]=max(dp[j-1],mx[j-1])+a[j];
				mx[j-1]=tmp;//j-1本次用过了 再用mx[j]代表分成k-1段 用mx[j-1]代表分成k段
				tmp=max(tmp,dp[j]);//tmp记录到j的位置 分成k段的最大值
			}
		}
		printf("%d\n",tmp);
	}
	return 0;
}
