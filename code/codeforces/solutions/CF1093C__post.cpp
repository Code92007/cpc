#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
typedef long long ll;
const int maxn=2e5+10;
int n;
ll a[maxn],b[maxn/2];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n/2;++i)scanf("%I64d",&b[i]);
	a[1]=0,a[n]=b[1];
	for(int i=2;i<=n/2;++i)
	{
		int r=n-i+1;
		a[i]=a[i-1];
		a[r]=b[i]-a[i];
		if(a[r]>a[r+1])
		{
			a[r]=a[r+1];
			a[i]=b[i]-a[r];
		}
	}
	for(int i=1;i<=n;++i)
	{
		printf("%I64d%c",a[i],i==n?'\n':' ');
	}
	return 0;
}
