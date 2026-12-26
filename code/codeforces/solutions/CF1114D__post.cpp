#include<iostream>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<vector>
#include<algorithm>
#include<map>
using namespace std;
const int maxn=5e3+10;
const int INF=0x3f3f3f3f;
//dp[l][r][0]:[l,r]最小合并次数,且最终颜色为a[l]
//dp[l][r][1]:[l,r]最小合并次数,且最终颜色为a[r]
//得开一维记录当前区间的颜色 显然与端点相同 这点很重要
int dp[maxn][maxn][2],a[maxn];
int n;
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	scanf("%d",&a[i]);
	for(int i=0;i<n;++i)
	{
		for(int j=0;j<n;++j)
		{
			for(int k=0;k<2;++k)
			{
				if(i!=j)dp[i][j][k]=INF;
			    else dp[i][j][k]=0;
			}
		}
	}
	//对于某个给定区间[l,r],尝试左扩一个,再尝试右扩一个
	//dp[l][r][1]=min(dp[l][r-1][0]+(a[l]!=a[r]),dp[l][r-1][1]+(a[r-1]!=a[r])) 变成r的颜色
	//dp[l][r][0]=min(dp[l+1][r][0]+(a[l]!=a[l+1]),dp[l+1][r][1]+(a[l]!=a[r])) 变成l的颜色
	for(int len=2;len<=n;++len)
	{
		for(int l=0;l+len-1<n;++l)
		{
			int r=l+len-1;
			dp[l][r][1]=min(dp[l][r-1][0]+(a[l]!=a[r]),dp[l][r-1][1]+(a[r-1]!=a[r]));
			dp[l][r][0]=min(dp[l+1][r][0]+(a[l]!=a[l+1]),dp[l+1][r][1]+(a[l]!=a[r]));
		}
	}
	printf("%d\n",min(dp[0][n-1][0],dp[0][n-1][1]));
	return 0;
}
