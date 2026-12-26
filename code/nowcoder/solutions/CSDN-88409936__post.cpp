#include<iostream>
#include<cstdio>
#include<cstring>
const int maxn=1e6+10;
typedef long long ll;
bool ok[maxn];
int prime[maxn],phi[maxn],cnt;
int n;
ll ans[maxn];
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
void solve()
{
	for(ll i=1;i<=n;++i)
	{
		for(int j=i;j<=n;j+=i)
		{
			if(i==1)ans[j]++;
			else ans[j]+=phi[i]*i/2;
		}
	}
	for(int i=1;i<=n;++i)
	printf("%lld\n",ans[i]);
}
int main()
{
	sieve();
	scanf("%d",&n);
	solve();
	return 0;
}
