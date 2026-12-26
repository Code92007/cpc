#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
const int N=505;
int n,a[N],dp[N][N];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		dp[i][i]=1;
		if(i){
			if(a[i-1]==a[i])dp[i-1][i]=1;
			else dp[i-1][i]=2;
		}
	}
	for(int len=3;len<=n;++len){
		for(int l=1;l+len-1<=n;++l){
			int r=l+len-1;
			dp[l][r]=n;
			for(int k=l;k<r;++k){//枚举划分点 分成两段删
				dp[l][r]=min(dp[l][r],dp[l][k]+dp[k+1][r]);
			}
			if(a[l]==a[r])dp[l][r]=min(dp[l][r],dp[l+1][r-1]);//注意递推关系 在原有回文串外侧补两个字母
			//考虑子区间最后删的回文串一定包含某个端点
			//printf("dp[%d][%d]:%d\n",l,r,dp[l][r]);
		}
	}
	printf("%d\n",dp[1][n]);
	return 0;
}
