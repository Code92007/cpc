#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
int T;
ll n,a;
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%lld%lld",&n,&a);
		if(n==1)printf("%lld %lld",1ll,a+1);
		else if(n==2)//技巧:奇偶与a*a/2和a*a/4有关，考虑a==3或a==4，凑出3 4 5即可
		{
			if(a&1)printf("%lld %lld\n",a*a/2,a*a/2+1);
			else printf("%lld %lld\n",a*a/4-1,a*a/4+1);
		}
		else puts("-1 -1");//n==0||n>=3
	}
	return 0;
}
