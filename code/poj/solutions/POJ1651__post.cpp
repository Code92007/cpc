#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cmath>
#include<algorithm>
typedef long long ll;
using namespace std;
const int maxn=105;
ll dp[maxn][maxn],n,a[maxn];
void solve()
{
	//dp[i][i+1]=0 已经没法合了
	for(int len=3;len<=n;len++)//枚举长度
	{
		for(int i=0;i+len-1<n;++i)//枚举左端点
		{
			dp[i][i+len-1]=1e18;
			for(int k=i+1;k<i+len-1;++k)//枚举中间点
			{//把左区间合的只剩i和k,右区间合的只剩k和i+len-1,再合这三个
				dp[i][i+len-1]=min(dp[i][k]+dp[k][i+len-1]+a[i]*a[k]*a[i+len-1],dp[i][i+len-1]);//划分为子问题 优先把左右区间合了 即剩下两个端点
			}
		}
	}
}
int main()
{
	scanf("%lld",&n);
	for(int i=0;i<n;++i)scanf("%lld",&a[i]);
	solve();
	printf("%lld\n",dp[0][n-1]);
	return 0;
}
