#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=52,M=4*N,mod=998244353;
//dp[i][j]代表当前选了i个数 所有的数都选自离散化后小于等于第j个区间的方案数
int n,cnt;
ll inv2,x[M],dp[N][M],sum[N][M],l[N],r[N];
ll modpow(ll x,ll n)
{
	ll res=1;
	for(;n;n>>=1,x=1ll*x*x%mod)
	if(n&1)res=1ll*res*x%mod;
	return res;
}
ll inv(ll x)
{
	return modpow(x,mod-2);
}
int main()
{
	inv2=inv(2);
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%lld",&l[i]);
		x[++cnt]=l[i];
	}
	for(int i=1;i<=n;++i)
	{
		scanf("%lld",&r[i]);r[i]++;
		x[++cnt]=r[i];
	}
	sort(x+1,x+cnt+1);
	cnt=unique(x+1,x+cnt+1)-(x+1);
	for(int i=1;i<=n;++i)
	{
		l[i]=lower_bound(x+1,x+cnt+1,l[i])-x;
		r[i]=lower_bound(x+1,x+cnt+1,r[i])-x;
	}
	for(int j=0;j<=cnt;++j)
	{
		dp[0][j]=1;
		sum[0][j]=0;
	}
	for(int i=1;i<=n;++i)
	{
		for(int j=l[i];j<r[i];++j)
		{
			ll C=1;
			for(int k=i;k;--k)
			{
				if(!(l[k]<=j&&j<r[k]))break;
				ll num=i-k+1;
				ll range=(x[j+1]-x[j])%mod;//标号 区间对应左端点 第j个区间的范围[x[j],x[j+1])
				ll ave=(x[j+1]-1+x[j])%mod*inv2%mod;
				C=1ll*C*(range+num-1)%mod*inv(num)%mod;
				dp[i][j]=(dp[i][j]+1ll*dp[k-1][j-1]*C%mod)%mod;//[k,i]这一段都选第j个区间的值构成增序列
				sum[i][j]=((sum[i][j]+1ll*sum[k-1][j-1]*C%mod)%mod+1ll*dp[k-1][j-1]*C%mod*ave%mod*num%mod)%mod;
				//相当于range个数中选num个构成非严格增序列(即组合可重问题)
				//答案是C(range+num-1,num) 注意到num不断+1
				//C(n,k)=C(n-1,k-1)*n/k
			}
		}
		for(int j=1;j<=cnt;++j)
		{
			dp[i][j]=(dp[i][j]+dp[i][j-1])%mod;
			sum[i][j]=(sum[i][j]+sum[i][j-1])%mod;
		}
	}
	printf("%lld\n",sum[n][cnt]);
	return 0;
}
