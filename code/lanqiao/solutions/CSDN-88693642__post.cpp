#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=1e3+5;
int n;
int a[maxn],sum[maxn];
int pos[maxn][maxn];
ll dp[maxn][maxn];
int main()
{
	while(~scanf("%d",&n))
	{
	for(int i=1;i<=n;++i)
	{
	scanf("%lld",&a[i]);
	sum[i]=sum[i-1]+a[i];
	}
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=n;++j)
		{
			if(i==j)dp[i][j]=0,pos[i][j]=i;
			else dp[i][j]=1e18;
		}
	}
	//l降序 r增序
	for(int l=n;l>=1;--l)
	{
		for(int r=l+1;r<=n;++r)
		{
			ll tmp=1e18,ans;
			for(int k=pos[l][r-1];k<=pos[l+1][r];++k)
			{
				ll res=dp[l][k]+dp[k+1][r]+sum[r]-sum[l-1];
				if(tmp>res)
				{
					tmp=res;
					ans=k;
				}
			}
			dp[l][r]=tmp;
			pos[l][r]=ans;
		}
	}
	printf("%lld\n",dp[1][n]);
    }
	return 0;
}
