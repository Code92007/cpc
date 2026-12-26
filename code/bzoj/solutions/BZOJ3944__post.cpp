#include<iostream>
#include<cstdio>
#include<cstring>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=3e6+10;
bool ok[maxn];
int prime[maxn],mu[maxn],cnt;
ll phi[maxn];
int T,n;
map<int,ll>sphi;
map<int,int>smu;
void sieve()
{
    phi[1]=mu[1]=1;
    for(ll i=2;i<maxn;++i)
    {
        if(!ok[i])
        {
            prime[cnt++]=i;
            phi[i]=i-1;
            mu[i]=-1;
        }
        for(int j=0;j<cnt;++j)
        {
            ll k=i*prime[j];
            if(k>=maxn)break;
            ok[k]=1;
            if(i%prime[j]==0)
            {
                phi[k]=phi[i]*prime[j];
                mu[k]=0;
                break;
            }
            else
            {
             phi[k]=phi[i]*(prime[j]-1);
             mu[k]=-mu[i];
            }
        }
    }
    for(int i=2;i<maxn;++i)
    {
        phi[i]+=phi[i-1];
        mu[i]+=mu[i-1];
    }
}
ll djsphi(int n)
{
    if(n<maxn)return phi[n];
    if(sphi.count(n))return sphi[n];
    ll ans=1ll*n*(1ll*n+1)/2;
    for(int l=2,r;l<=n;l=r+1)
    {
        r=n/(n/l);
        ans=ans-(r-l+1)*djsphi(n/l);
        if(r==n)break;
    }
    return sphi[n]=ans;
}
int djsmu(int n)
{
    if(n<maxn)return mu[n];
    if(smu.count(n))return smu[n];
    int ans=1;
    for(int l=2,r;l<=n;l=r+1)
    {
        r=n/(n/l);
        ans=ans-(r-l+1)*djsmu(n/l);
        if(r==n)break;
    }
    return smu[n]=ans;
}
int main()
{
    sieve();
    scanf("%d",&T);
    while(T--)
    {
        scanf("%d",&n);
        printf("%lld %d\n",djsphi(n),djsmu(n));
    }
    return 0;
}
