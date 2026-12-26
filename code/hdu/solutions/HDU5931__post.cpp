#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int T;
ll D,A,g[4];
ll t,ans;
int main()
{
	scanf("%d",&T);
	for(int cas=1;cas<=T;cas++)
	{
		ans=4e18;
		scanf("%lld%lld",&D,&A);
		for(int i=1;i<=3;++i)
		scanf("%lld",&g[i]);
		for(ll v=1;v<=D;++v)
		ans=min(ans,v*g[2]+min((A*D+v-1)/v*g[1],(g[1]+g[3])*A));
		printf("Case #%d: %lld\n",cas,ans);
	}
	return 0;
}
