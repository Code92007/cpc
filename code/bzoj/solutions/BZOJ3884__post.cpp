#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
typedef long long ll;
const int maxn=1e7+10;
bool ok[maxn];
int prime[maxn],phi[maxn],cnt;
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
int modpow(int x,int n,int mod)
{
	int ans=1;
	for(;n;n/=2,x=1ll*x*x%mod)
	if(n&1)ans=1ll*ans*x%mod;
	return ans;
}
int f(int x)//f(d)=g(mod d)=2^g(mod d)
//=2^(g mod phi(d) +phi(d))(mod d)=2^(f(phi(d)+phi(d))(mod d)
{
	if(x==1)return 0;
	return modpow(2,f(phi[x])+phi[x],x);
}
int t,p;
int main()
{
	sieve();
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d",&p);
		printf("%d\n",f(p));
	}
	return 0;
}
