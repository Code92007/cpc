#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
ll n,k;
const ll mod=1e9+7;
const int maxn=3e3+50;
ll inv[maxn+1],f[maxn+1];
ll modpow(ll x,ll n,ll mod)
{
    if(n==0)return 1;
    ll p=modpow(x,n/2,mod),ans=p*p;
    if(ans>=mod)ans%=mod;
    if(n&1)ans=ans*x;
    if(ans>=mod)ans%=mod;
    return ans;
}
void init()
{
    f[0]=1;inv[0]=1;
    for(int i=1;i<=maxn;++i)
    {
        f[i]=f[i-1]*i;
        if(f[i]>=mod)f[i]%=mod;
    }
    inv[maxn]=modpow(f[maxn],mod-2,mod);
    for(int i=maxn-1;i>=1;--i)
    {
        inv[i]=inv[i+1]*(i+1);
        if(inv[i]>=mod)inv[i]%=mod;
    }
}
ll C(ll n,ll m)
{
    if(n<m||m<0)return 0;
    return f[n]%mod*inv[n-m]%mod*inv[m]%mod;
}
int main()
{
    ios::sync_with_stdio(0);
    cin>>n>>k;
    init();
    ll ans1=C(2*n,n)%mod*modpow(n+1,mod-2,mod)%mod;
    ll ans2=k%mod*modpow(k-1,n-1,mod)%mod;
    cout<<ans1%mod*ans2%mod<<endl;
    return 0;
}
