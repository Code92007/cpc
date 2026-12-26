#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxm=20;
int dp[(1<<maxm)+5];
int n,m,k,a[105];
int v;
int main()
{
	memset(dp,0x3f,sizeof dp);
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;++i)
	{
		int pos=0;
		for(int j=1;j<=k;++j)
		{
			scanf("%d",&v);//v (1-m)
			v--;//(状压dp,v必减1)
			pos|=(1<<v);
		}
		a[i]=pos;
	}
	dp[0]=0;
	for(int i=1;i<=n;++i)
	{
		for(int j=(1<<m)-1;j>=0;--j)
		dp[j|a[i]]=min(dp[j|a[i]],dp[j]+1);
	}
	printf("%d\n",dp[(1<<m)-1]);
	return 0;
}
