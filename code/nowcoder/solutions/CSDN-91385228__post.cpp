#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1<<19;
const int MOD=1e9+7;
const int inv2=(MOD+1)/2;
void FWT_xor(ll *a,int opt)
{
    for(int i=1;i<N;i<<=1)
        for(int p=i<<1,j=0;j<N;j+=p)
            for(int k=0;k<i;++k)
            {
                int X=a[j+k],Y=a[i+j+k];
                a[j+k]=(X+Y)%MOD;a[i+j+k]=(X+MOD-Y)%MOD;
                if(opt==-1)a[j+k]=1ll*a[j+k]*inv2%MOD,a[i+j+k]=1ll*a[i+j+k]*inv2%MOD;
            }
}
ll modpow(ll x,ll n,ll mod)
{
    ll res=1;
    for(;n;n/=2,x=x*x%mod)
    if(n&1)res=res*x%mod;
    return res;
}
int n;
ll a[N],b[N],sum,v;
int l,r;
bool ok(int m)
{
    for(int i=0;i<N;++i)
    b[i]=modpow(a[i],m,MOD);
    FWT_xor(b,-1);
    return b[sum]!=0;
}
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;++i)
    {
        scanf("%lld",&v);
        sum^=v;
        a[v]=1;
    }
    a[0]=1;//至多k个 允许不取即取0
    FWT_xor(a,1);
    l=0;r=19;
    while(l<=r)
    {
        int m=(l+r)/2;
        if(ok(m))r=m-1;
        else l=m+1;
    }
    printf("%d\n",n-l);
    return 0;
}
