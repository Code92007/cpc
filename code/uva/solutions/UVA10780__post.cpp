#include <iostream>
#include <cstdio>
#include <cstring>
#include <map>
const int maxn=3e3+10;
using namespace std;
typedef long long ll;
int t;
map<ll,ll>q;
map<ll,ll>fac(ll n)
{
	map<ll,ll>res;
	for(ll i=2;i*i<=n;++i)
	{
	    while(n%i==0)
		{
			++res[i];
			n/=i;
		}
	}
	if(n!=1)res[n]=1;
	return res;
}
int main()
{
	scanf("%d",&t);
	for(int k=1;k<=t;++k)
	{
		ll n,m,cnt=0;
		ll ans=1e18;
		q.clear();
		scanf("%lld%lld",&m,&n);
		q=fac(m);
		for(map<ll,ll>::iterator it=q.begin();it!=q.end();++it)
		{
			ll t=it->first,num=it->second,tmp=0;
			for(ll i=t;i<=n;i*=t)tmp+=n/i;
			tmp/=num;
			ans=min(ans,tmp);
		}
	    printf("Case %d:\n",k);
	    if(ans)printf("%lld\n",ans);
	    else puts("Impossible to divide");
	}
	return 0;
}
