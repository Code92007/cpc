#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<queue>
#include<algorithm>
using namespace std;
typedef long long ll;
int t,p,n;
int s[25],dp[(1<<20)+10];
int a,b,out,all;
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d%d",&p,&n);
		out=0;all=1<<p;
		for(int i=0;i<all;++i)dp[i]=0;
		for(int i=1;i<=p;++i)s[i]=0;
		for(int i=1;i<=n;++i)
		{
			scanf("%d%d",&a,&b);
			s[a]|=(1<<(b-1));
		}
		dp[0]=all-1;out=p;
		for(int i=1;i<all;++i)
		{
			int pos=__builtin_ffs(i);//第一个1是从右数第几位
			dp[i]=dp[i^(1<<(pos-1))]&s[pos];
		    out=max(__builtin_popcount(dp[i])+__builtin_popcount(i),out);
		}
		printf("%d\n",out);
	}
	return 0;
}
