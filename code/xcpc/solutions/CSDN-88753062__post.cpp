#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<map>
using namespace std;
typedef long long ll;
ll l,r,ans;
int T;
void build(ll l,ll r)
{
	if(r>ans||l<1)return;//最小的r
	if(l==1)
	{
		ans=min(ans,r);
		return;
	}
	if(l-1<r-l+1)return;//[1,l-1][l,r]
	//(l+r+2)/2 (l+r+1)/2
	ll L1=2*l-r-2,L2=2*l-r-1;
	if((L1+r)/2+1==l&&L1<l)build(L1,r);
	if((L2+r)/2+1==l&&L2<l)build(L2,r);
	//(l+r)/2 (l+r-1)/2
	ll R1=2*r-l,R2=2*r-l+1;
	if((l+R1)/2==r&&R1>r)build(l,R1);
	if((l+R2)/2==r&&R2>r)build(l,R2);
}
int main()
{
    scanf("%d",&T);
    while(T--)
    {
    ans=2e9+1;
    scanf("%lld%lld",&l,&r);
	build(l,r);
    printf("%lld\n",ans==2e9+1?-1:ans);
    }
	return 0;
}
