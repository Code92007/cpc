#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
int dp[105][105][15];//点(i,j)及左下角部分,亮度为k的点的数量
int num[105][105][15];
int n,q,c;
int x,y,s;
int t,x1,y1,x2,y2;
int ans;
int main()
{
	scanf("%d%d%d",&n,&q,&c);
	for(int i=1;i<=n;++i)
	{
	    scanf("%d%d%d",&x,&y,&s);
	    num[x][y][s]++;
    }
    for(int i=0;i<=c;++i)
	{
		for(int x=1;x<=100;++x)
		{
			for(int y=1;y<=100;++y)
			dp[x][y][i]=dp[x-1][y][i]+dp[x][y-1][i]-dp[x-1][y-1][i]+num[x][y][i];
		}
	}
	for(int i=1;i<=q;++i)
	{
	 scanf("%d%d%d%d%d",&t,&x1,&y1,&x2,&y2);
	 ans=0;
	 for(int j=0;j<=c;++j)
	 {
	 	int now=(t+j)%(c+1);//亮度为j实际变成亮度为t
		int num=dp[x2][y2][j]-dp[x1-1][y2][j]-dp[x2][y1-1][j]+dp[x1-1][y1-1][j];
		ans+=now*num;
	 }
	 printf("%d\n",ans);
    }
	return 0;
}
