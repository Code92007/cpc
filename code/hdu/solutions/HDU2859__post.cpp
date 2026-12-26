#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
using namespace std;
const int N=1e3+10;
char s[N][N];
int n,dp[N][N];
//复杂度在最坏情况下O(n^3)
//1e3个全a字母 计算量约在3e8 单组样例可以接受
//计算次数最坏情况下约为(2*n-1)*1+(2*(n-1)-1)*2+...+(2*1-1)*n
//敢写敢过 榜上一片过时 先冲一发朴素想法
int main()
{
	while(~scanf("%d",&n)&&n)
	{
		for(int i=0;i<n;++i)
			scanf("%s",s[i]);
		int ans=1;
		//从右上角起 向左dp 向下dp
		for(int i=0;i<n;++i)
		{
			for(int j=n-1;j>=0;--j)
			{
				dp[i][j]=1;
				if(i==0||j==n-1)continue;
				int mx=dp[i-1][j+1];
				//暴力比较[i][j] 该列内该位置以上 和 该行内该位置以右
				for(int k=1;k<=mx;++k)
				{
					if(s[i-k][j]==s[i][j+k])dp[i][j]++;
					else break;
				}
				ans=max(ans,dp[i][j]);
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
