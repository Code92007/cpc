#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
ll n,m,K1,K2;
int T;
ll modpow(ll x,ll n,ll mod)
{
    ll res=1;
    for(;n;x=x*x%mod,n/=2)
    if(n&1)res=res*x%mod;
    return res;
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
    scanf("%lld%lld%lld%lld",&m,&n,&K1,&K2);
    m=m*modpow(10,K1-1,n)%n;
    for(int i=K1;i<=K2;++i)
    {
        m=m*10;
        printf("%lld",m/n);
        m=m%n;
    }
    puts("");
    }
    return 0;
}
