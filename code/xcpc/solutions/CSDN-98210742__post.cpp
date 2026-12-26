#include<bits/stdc++.h>
#define OJ
using namespace std;
const int INF=0x3f3f3f3f;
const int N=305;
int t,n,m;
int a[N][N],mx[N],sum[N],v;
int dp[2][N][N],now,ans;
int main()
{
	#ifdef OJ
	freopen("livada2.in","r",stdin);
	freopen("livada2.out","w",stdout);
	#endif
	scanf("%d",&t);
	while(t--)
	{
		memset(dp,-INF,sizeof dp);
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i)
		{
			for(int j=1;j<=m;++j)
			scanf("%d",&a[i][j]);
		}
		now=0;
		ans=-INF;
		for(int i=1;i<=m;++i)
		sum[i]=sum[i-1]+a[1][i];
		for(int l=1;l<=m;++l)
		{
			for(int r=l;r<=m;++r)
			{
				dp[now][l][r]=sum[r]-sum[l-1];
				ans=max(ans,dp[now][l][r]);
			}
		}
		for(int i=2;i<=n;++i)
		{
			now^=1;
			for(int l=1;l<=m;++l)
			{
				mx[l]=-INF;
				sum[l]=sum[l-1]+a[i][l];
				for(int r=l;r<=m;++r)
				dp[now][l][r]=-INF;
			}
			for(int l=1;l<=m;++l)
			{
				v=-INF;
				for(int r=m;r>=l;--r)
				{
					v=max(v,dp[now^1][l][r]);
					mx[r]=max(mx[r],v);
				}
			}
			for(int l=1;l<=m;++l)
			{
				v=0;
				for(int r=l;r<=m;++r)
				{
					v=max(v,mx[r]);
					dp[now][l][r]=max(dp[now][l][r],sum[r]-sum[l-1]+v);
					ans=max(ans,dp[now][l][r]);
				}
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
