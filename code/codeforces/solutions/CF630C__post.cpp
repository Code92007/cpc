#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
ll a[60];
void init()
{
	for(int i=1;i<60;++i)
	{
		a[i]=1LL<<i; //注意一定要用LL
	}
	for(int i=2;i<60;++i)
	{
		a[i]+=a[i-1];
	}
}
int main()
{
	init();
	int n;
	scanf("%d",&n);
	printf("%lld\n",a[n]);
	return 0;
}
