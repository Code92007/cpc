 #include<iostream>
#include<string>
#include<queue>
#include<map>
#include<set>
#include<vector>
#include<algorithm>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=510;
int dp[maxn][maxn],a[maxn][maxn];
int n,m,q;
int main()
{
	scanf("%d%d%d",&n,&m,&q);
	while(m--)
	{
		int l,r;
		scanf("%d%d",&l,&r);
		a[l][r]++;
	}
	for(int l=n;l>=1;l--)
	{
		for(int r=1;r<=n;++r)
		{
			dp[l][r]=dp[l+1][r]+dp[l][r-1]-dp[l+1][r-1]+a[l][r];
		}
	}
	while(q--)
	{
		int l,r;
		scanf("%d%d",&l,&r);
		printf("%d\n",dp[l][r]);
	}
    return 0;
}
