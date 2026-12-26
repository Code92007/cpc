#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
ll modpow(ll x,ll n,ll mod)
{
	ll ans=1;
	for(;n;n/=2,x=x*x%mod)
	if(n&1)ans=ans*x%mod;
	return ans;
}
ll a,b,n,v;
int main()
{
	scanf("%lld%lld%lld",&a,&b,&n);
	v=b*1000;
	printf("%lld\n",a%v*modpow(10,n+2,v)%v/b);
	return 0;
}
