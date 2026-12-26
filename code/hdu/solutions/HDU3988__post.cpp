#include <iostream>
#include <cstdio>
#include <cstring>
#include <map>
const int maxn=1e7+10;
const int maxm=1e5+10;
using namespace std;
typedef long long ll;
bool notprime[maxn];
ll cnt,prime[maxm];
int t;
void init()
{
	for(ll i=2;i<maxn;++i)
	{
		if(notprime[i])continue;
		prime[cnt++]=i;
		for(ll j=i*i;j<maxn;j+=i)//i*i可能爆int
		notprime[j]=1;
	}
}
map<ll,ll>q;
map<ll,ll>fac(ll n)
{
	map<ll,ll>res;
	for(int i=0;i<cnt;++i)
	{
		if(prime[i]>n)break;
	    while(n%prime[i]==0)
		{
			++res[prime[i]];
			n/=prime[i];
		}
	}
	if(n!=1)res[n]=1;
	return res;
}
int main()
{
	init();
	scanf("%d",&t);
	for(int k=1;k<=t;++k)
	{
		ll n,m,cnt=0;
		ll ans=2e18;
		q.clear();
		scanf("%lld%lld",&n,&m);
		printf("Case %d: ",k);
		if(m==1)
		{
			puts("inf");
			continue;
		}
		q=fac(m);
		for(map<ll,ll>::iterator it=q.begin();it!=q.end();++it)
		{
			ll t=it->first,num=it->second,tmp=0;
			ll nn=n;
			while(nn>0)
			{
				tmp+=nn/t;
				nn/=t;
			}
			tmp/=num;
			ans=min(ans,tmp);
		}
	    printf("%lld\n",ans);//0也输出0
	}
	return 0;
}
