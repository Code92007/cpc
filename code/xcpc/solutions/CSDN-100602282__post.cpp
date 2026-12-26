#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
typedef long long ll;
const int mod=1e9;
const int M=15;
const int N=51;
int T,n,m,mx,up;
//dp[i][j]:到第i个数 以j结尾的方案数
int c[N],dp[N][1<<M],sum[1<<M],ans;
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		ans=0;
		memset(dp,0,sizeof dp);
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i)
		scanf("%d",&c[i]);
		up=(1<<m);mx=(1<<m)-1;
		for(int j=0;j<up;++j)
		{
			if(j%c[1]==0)continue;
			dp[1][j]=1;
			sum[j]=1;
		}
		for(int i=2;i<=n;++i)
		{
			for(int j=0;j<up;++j)
			{
				sum[j]=dp[i-1][j];
			}
			for(int j=0;j<m;++j)//k是k的所有子集的前缀和
			{
				for(int k=0;k<up;++k)
				if(k&(1<<j))sum[k]=(sum[k]+sum[k^(1<<j)])%mod;
			}
			for(int j=0;j<up;++j)
			{
				dp[i][j]=sum[mx^j];
				if(j%c[i]==0)dp[i][j]=0;
			}
			memset(sum,0,sizeof sum);
		}
		for(int j=0;j<up;++j)
		{
			ans=(ans+dp[n][j])%mod;
		}
		printf("%d\n",ans);
	}
	return 0;
}
