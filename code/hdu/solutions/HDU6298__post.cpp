#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
int t;
ll n,ans;
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%lld",&n);
		ans=-1;
		//if(n%6==0)ans=n/2*n/3*n/6; 注意到mod 6==0一定mod 3==0
		if(n%4==0)ans=n/2*n/4*n/4;
		if(n%3==0)ans=n/3*n/3*n/3;
		printf("%lld\n",ans);
	}
	return 0;
}
