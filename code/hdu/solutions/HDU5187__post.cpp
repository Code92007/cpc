#include <iostream>
#include <cstdio>
#include <cstring>
#include <map>
using namespace std;
typedef long long ll;
ll mul(ll x,ll n,ll mod)
{
	ll res=0;
	while(n)
	{
		if(n&1)res=(res+x);
		if(res>=mod)res%=mod;
		x=x+x;
		if(x>=mod)x%=mod;
		n/=2;
	}
	return res;
}
ll modpow(ll x,ll n,ll mod)
{
	ll res=1;
	while(n)
	{
		if(n&1)res=mul(res,x,mod);
		if(res>=mod)res%=mod;
		x=mul(x,x,mod);
		if(x>=mod)x%=mod;
		n/=2;
	}
	return res;
}
ll n,p;
ll solve(ll n,ll p)
{
	if(n==1)
	{
		if(p==1)return 0;
		else return 1;
	}
	else
	{
		ll res=1;
		res=modpow(2,n,p)-2;
		return (res+p)%p;
	}
}
int main()
{
	while(~scanf("%lld%lld",&n,&p))
	{
		printf("%lld\n",solve(n,p));
	}
	return 0;
}
