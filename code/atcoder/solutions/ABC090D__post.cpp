#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
#include<vector>
typedef long long ll;
ll n,k;
ll solve()
{
	if(!k)return n*n;//a、b任取,余数都大于等于0
	ll ans=0;
	for(int i=1;i<=n-k;++i)
	{
		ll b=k+i;//大于k的数才有余数k
		//[1,b][b+1,2b][(n/b-1)*b+1,n/b*b]每个区间里
		//这样的完整区间有n/b个,看右端点即可
		//%b余数在[k,b-1]内是>=k的,而[k,b=(k+i-1)]长为i
		ans+=(n/b)*i;
		//不完整区间[(n/b)*b+1,n],[k,n%b]
		if(n%b>=k)
		ans+=n%b-k+1;
	}
	return ans;
}
int main()
{
	scanf("%lld%lld",&n,&k);
	printf("%lld\n",solve());
	return 0;
}
