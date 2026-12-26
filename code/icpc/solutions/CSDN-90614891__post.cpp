#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int maxn=1e6+10;
int t;
ll n,k;
ll m,dp[maxn][3];
ll modmul(ll x,ll n,ll mod)
{
	x%=mod;n%=mod;
	ll res=0;
	for(;n;n/=2)
	{
		if(n&1)
		{
		 res+=x;
		 if(res>=mod)res-=mod;
	    }
		x+=x;
		if(x>=mod)x-=mod;
	}
	return res;
}
ll modpow(ll x,ll n,ll mod)
{
	ll res=1;
	for(;n;n/=2)
	{
		if(n&1)res=modmul(res,x,mod);
		x=modmul(x,x,mod);
	}
	return res;
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%lld%lld",&n,&k);
		m=modpow(2,k,mod);
		dp[1][0]=m;dp[1][1]=0;dp[1][2]=0;
		dp[2][0]=m;dp[2][1]=0;dp[2][2]=modmul(m,m-2,mod);
		for(int i=3;i<=n;++i)
		{
			dp[i][0]=(dp[i-1][0]+dp[i-1][2])%mod;
			dp[i][1]=(dp[i-1][1]+dp[i-1][2])%mod;
			dp[i][2]=(dp[i-1][0]*(m-2)%mod+dp[i-1][1]*(m-2)%mod+dp[i-1][2]*(m-3)%mod)%mod;
		}
		printf("%lld\n",(dp[n][0]+dp[n][2])%mod);
	}
	return 0;
}
