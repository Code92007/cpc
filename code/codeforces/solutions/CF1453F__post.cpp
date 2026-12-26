#include<bits/stdc++.h>
using namespace std;
const int N=3e3+10,INF=0x3f3f3f3f;
int t,n,dp[N][N],a[N];
int del[N][N],now[N][N];
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		dp[0][0]=0;
		for(int i=0;i<n;++i){
			scanf("%d",&a[i]);
			for(int j=0;j<i;++j){
				del[j][i]=0;
			}
		}
		for(int i=0;i<n;++i){
			del[i][i]=0;
			if(i)dp[i][i]=INF;
			for(int j=i-1;j>=0;--j){
				del[j][i]=del[j+1][i]+(j+a[j]>=i);
				dp[i][j]=INF;
			}
			for(int j=i;j<n;++j){
				now[i][j]=INF;
			}
		}
		for(int i=1;i<n;++i){
			if(a[0]<i)break;
			dp[i][0]=min(dp[i][0],del[1][i]);
			now[i][a[0]]=min(now[i][a[0]],dp[i][0]);
			for(int j=a[0]+1;j<n;++j){
				now[i][j]=min(now[i][j-1],now[i][j]);
			}
		}
		for(int i=2;i<n;++i){
			for(int j=1;j<i;++j){
				if(j+a[j]<i)continue;
				//dp[i][j]=min(dp[i][j],min(dp[j][k<i && k+a[k]<i])+del[j+1][i]);
				dp[i][j]=min(dp[i][j],now[j][i-1]+del[j+1][i]);
				now[i][j+a[j]]=min(now[i][j+a[j]],dp[i][j]);
			}
			for(int j=i+1;j<n;++j){
				now[i][j]=min(now[i][j-1],now[i][j]);
			}
		}
		int ans=INF;
		for(int i=n-2;i>=0;--i){
			ans=min(ans,dp[n-1][i]);
		}
		printf("%d\n",ans);
	}
	return 0;
}
