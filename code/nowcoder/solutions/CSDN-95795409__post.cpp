#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int N=105;
ll modpow(ll x,ll n,ll mod)
{
    ll res=1;
    for(;n;n/=2,x=x*x%mod)
        if(n&1)res=res*x%mod;
    return res;
}
ll dp[N],ans;
int n,a,b;
int main()
{
    scanf("%d%d%d",&n,&a,&b);
    dp[1]=modpow(a,mod-2,mod);
    ans+=dp[1];
    b=((1-a-b)%mod+mod)%mod;
    for(int i=2;i<n;++i)
    {
        dp[i]=(1+1ll*b*dp[i-1]%mod)*dp[1]%mod;
        (ans+=dp[i])%=mod;
    }
    printf("%lld\n",ans);
    return 0;
}
