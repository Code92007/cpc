#include<iostream>
#include<algorithm>
#include<cstring>
using namespace std;
const int N=1e4+5,M=1<<5;
int n,k,a[N][5],dp[N][M],mx[5];
int cal()
{
	int ans=0;
	if(k>=5)
	{
		for(int i=0;i<5;++i)
		ans+=mx[i];
		return ans;
	}
	int up=1<<5,sum=0;
	for(int i=0;i<up;++i){
		for(int j=0;j<n;++j){
			sum=0;
			for(int l=0;l<5;++l){
				if(i>>l&1)sum+=a[j][l];
			}
			dp[1][i]=max(dp[1][i],sum);
			ans=max(ans,dp[1][i]);
		}
	}
	for(int i=2;i<=k;++i){
		for(int j=0;j<up;++j){
			for(int l=0;l<up;++l){
				if(j&l)continue;
				dp[i][j|l]=max(dp[i][j|l],dp[i-1][j]+dp[1][l]);
				ans=max(ans,dp[i][j|l]);
			}
		}
	}
	return ans;
}
int main()
{
	scanf("%d%d",&n,&k);
	for(int i=0;i<n;++i){
		for(int j=0;j<5;++j){
			scanf("%d",&a[i][j]);
			mx[j]=max(mx[j],a[i][j]);
		}
	}
	printf("%d\n",cal());
	return 0;
}
