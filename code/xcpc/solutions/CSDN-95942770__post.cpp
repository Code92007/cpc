#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int N=1e5+10;
char s[N];
int len;
ll n;
ll modpow(ll x,ll n,ll mod)
{
    ll res=1;
    for(;n;n/=2,x=x*x%mod)
        if(n&1)res=res*x%mod;
    return res;
}
int main()
{
    while(~scanf("%s",s))
    {
    	n=0;
    	len=strlen(s);
    	for(int i=0;i<len;++i)
    	n=(n*10+s[i]-'0')%(mod-1);
    	printf("%lld\n",(modpow(4,n-1,mod)+modpow(2,n-1,mod))%mod);
    }
    return 0;
}
