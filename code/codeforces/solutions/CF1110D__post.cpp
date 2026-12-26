#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
using namespace std;
const int maxn=1e6+10;
int dp[2][3][3];
int num[maxn],n,m;
int main()
{
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i)
    {
       int x;
	   scanf("%d",&x);
	   num[x]++;
    }
    for(int i=1;i<=m;++i)
    {
           for(int k=0;k<3;++k)
			{
				for(int l=0;l<3;++l)
				{
					dp[(i+1)%2][k][l]=0;
				}
			}
    	for(int j=0;j<3;++j)
		{
			for(int k=0;k<3;++k)
			{
				for(int l=0;l<3;++l)
				{
					if(num[i]<j+k+l)continue;
					dp[(i+1)%2][k][l]=max(dp[i%2][j][k]+(num[i]-j-k-l)/3+l,dp[(i+1)%2][k][l]);
				}
			}
		}
	}
	printf("%d\n",dp[(m+1)%2][0][0]);
	return 0;
}
