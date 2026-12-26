#include<iostream>
#include<cstdio>
#include<cstring>
const int maxn=1e7+3e6+10;
const int mod=1e9+7;
typedef long long ll;
bool ok[maxn];
int prime[maxn],cnt;
int n;
ll ans[maxn];
ll modpow(ll x,ll n)
{
	ll res=1;
	for(;n;x=x*x%mod,n/=2)
	if(n&1)res=res*x%mod;
	return res;
}
void sieve(int n)
{
    ans[1]=1;
	for(ll i=2;i<=n;++i)
	{
		if(!ok[i])
		{
			prime[cnt++]=i;
			ans[i]=modpow(i,n);
		}
		for(int j=0;j<cnt;++j)
		{
			if(i*prime[j]>n)break;
			ok[i*prime[j]]=1;
			ans[i*prime[j]]=ans[i]*ans[prime[j]]%mod;
			if(i%prime[j]==0)break;
		}
	}
}
ll solve(int n)
{
	ll res=0;
	for(int i=1;i<=n;++i)
	res^=ans[i];
	return res;
}
int main()
{
	scanf("%d",&n);
	sieve(n);
	printf("%lld\n",solve(n));
	return 0;
}
