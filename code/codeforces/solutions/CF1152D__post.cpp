#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int maxn=1e3+5;
int n;
ll dp[maxn][maxn][2];
ll dfs(int l,int r,int op)//op==1或op==0代表当前边选不选
{
	//注意到当前使用的左右括号相同时,后继是相同的,无后效性
	if(~dp[l][r][op])return dp[l][r][op];
	ll ans=0;
	if(l<n)ans=(ans+dfs(l+1,r,!op)+!op)%mod;//放左括号
	if(l>r)ans=(ans+dfs(l,r+1,!op)+!op)%mod;//放右括号
	return dp[l][r][op]=ans;
}
int main()
{
	scanf("%d",&n);
	memset(dp,-1,sizeof dp);
	printf("%lld\n",(dfs(1,0,1)+1)%mod);
	return 0;
}
