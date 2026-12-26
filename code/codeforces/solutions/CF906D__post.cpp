#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=3e6+10;
const int N=1e5+10;
bool ok[maxn];
int prime[maxn],phi[maxn],cnt;
int n,m,q,l,r,w[N];
map<int,int>p;
void sieve()
{
    phi[1]=1;
	for(ll i=2;i<maxn;++i)
	{
		if(!ok[i])
		{
			prime[cnt++]=i;
			phi[i]=i-1;
		}
		for(int j=0;j<cnt;++j)
		{
			if(i*prime[j]>=maxn)break;
			ok[i*prime[j]]=1;
			if(i%prime[j]==0)
			{
				phi[i*prime[j]]=phi[i]*prime[j];//prime[j]是i的因子 prime[j]的素因子项包含在i的素因子项里
				break;
			}
			else phi[i*prime[j]]=phi[i]*(prime[j]-1);//prime[j]与i互质 phi[i*prime[j]=phi[i]*phi[prime[j]]
		}
	}
}
int getphi(int x)
{
	if(x<maxn)return phi[x];
	if(p.count(x))return p[x];
	int ans=x;
	for(int i=0;i<cnt;++i)
	{
		if(1ll*prime[i]*prime[i]>x)break;
		if(x%prime[i]==0)ans=ans/prime[i]*(prime[i]-1);
		while(x%prime[i]==0)x/=prime[i];
	}
	if(x>1)ans=ans/x*(x-1);
	return p[x]=ans;
}
ll Mod(ll x,int mod)
{
	return x<mod?x:x%mod+mod;
}
ll modpow(ll x,ll n,int mod)
{
	ll ans=1;
	for(;n;n/=2,x=Mod(x*x,mod))
	if(n&1)ans=Mod(ans*x,mod);
	return ans;
}
ll f(int l,int r,int mod)//
{
	if(l==r||mod==1)return Mod(w[l],mod);
	return modpow(w[l],f(l+1,r,getphi(mod)),mod);
}
int main()
{
	sieve();
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)
	scanf("%d",&w[i]);
	scanf("%d",&q);
	while(q--)
	{
		scanf("%d%d",&l,&r);
		printf("%I64d\n",f(l,r,m)%m);
	}
	return 0;
}
