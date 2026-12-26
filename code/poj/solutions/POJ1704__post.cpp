#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e3+5;
int T,n,a[maxn];
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d",&n);
		for(int i=0;i<n;++i)
		scanf("%d",&a[i]);
		if(n&1)a[n++]=0;
		sort(a,a+n);
		int ans=0;
		for(int i=0;i<n;i+=2)
		{
			ans^=(a[i+1]-a[i]-1);
		}
		puts(ans?"Georgia will win":"Bob will win");
	}
	return 0;
}
