#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
char s[105];
int T,len;
ll dp[105][105];
ll dfs(ll l,ll r)
{
	if(l>=r)return 1;
	if(~dp[l][r])return dp[l][r];
	dp[l][r]=1;
	int lsum=0,rsum=0;
	for(int i=l;i<r;i++)
	{
		rsum=0;
		lsum+=s[i]-'0';
		for(int j=r;j>i;j--)
		{
			rsum+=s[j]-'0';
			if(lsum==rsum)dp[l][r]+=dfs(i+1,j-1);
			if(dp[l][r]>=mod)dp[l][r]%=mod;
		}
	}
	return dp[l][r]%mod;
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		memset(dp,-1,sizeof dp);
		scanf("%s",s+1);
		len=strlen(s+1);
		printf("%I64d\n",dfs(1,len));
	}
	return 0;
}
