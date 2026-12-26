#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
const int mod=998244353;
//dp[i] 以i开头的方案数
int n,a[N],c[N][N],dp[N];
int sum;
int main()
{
	scanf("%d",&n);
	for(int i=0;i<=n;++i)
	{
		c[i][0]=c[i][i]=1;
		for(int j=1;j<i;++j)
		c[i][j]=(c[i-1][j]+c[i-1][j-1])%mod;
	}
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	dp[n+1]=1;
	for(int i=n;i>=1;--i)
	{
		if(a[i]<=0)continue;
		for(int j=i+a[i]+1;j<=n+1;++j)//枚举下一段的位置
		(dp[i]+=1ll*c[j-1-i][a[i]]*dp[j]%mod)%=mod;
	}
	for(int i=1;i<=n;++i)
	(sum+=dp[i])%=mod;
	printf("%d\n",sum);
	return 0;
}
