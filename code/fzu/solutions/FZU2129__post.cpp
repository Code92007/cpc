#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int maxn=1e6+10;
int n,v;
int last[maxn];//last[v]表示v这个值上一次出现的位置
int dp[maxn];//dp[i]表示到[1,i]所有本质不同子序列的个数
int main()
{
	while(~scanf("%d",&n))
	{
	dp[0]=0;
	memset(last,0,sizeof last);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&v);
		if(!last[v])dp[i]=(dp[i-1]*2+1)%mod;
		else dp[i]=((dp[i-1]*2-dp[last[v]-1])%mod+mod)%mod;
		last[v]=i;
	}
	printf("%d\n",dp[n]);
    }
	return 0;
}
