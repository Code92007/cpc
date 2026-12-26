#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=1e9+7;
typedef long long ll;
char s[N],t[N];
int dp[N][N],ans;
int main()
{
	scanf("%s%s",s+1,t+1);
	for(int i=1;s[i];++i)
	{
		for(int j=1;t[j];++j)
		{
			if(s[i]==t[j])
			{
				dp[i][j]=dp[i-1][j-1]+1;
				ans=(ans+dp[i][j])%mod;
			}
			dp[i][j]=(dp[i][j]+dp[i][j-1])%mod;
		}
	}
	printf("%d\n",ans);
	return 0;
}
