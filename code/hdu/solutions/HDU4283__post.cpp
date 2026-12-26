#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=105;
int t,n,a[N],sum[N],dp[N][N];
int cal(int l,int r){
	if(l>r)return 0;
	return sum[r]-sum[l-1];
}
int main(){
	scanf("%d",&t);
	for(int ca=1;ca<=t;++ca){
		scanf("%d",&n);
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			sum[i]=sum[i-1]+a[i];
			dp[i][i]=0;
		}
		for(int len=2;len<=n;++len){
			for(int l=1;l+len-1<=n;++l){
				int r=l+len-1;
				dp[l][r]=dp[l+1][r]+cal(l+1,r);//l是[l,r]这一段第一个出栈的
				for(int k=2;k<=len;++k){//l是[l,r]这一段第几个出栈的,特别地,k==len时最后一个出栈dp[l+k][r]=cal(l+k,r)=0
					dp[l][r]=min(dp[l][r],dp[l+1][l+k-1]+dp[l+k][r]+(k-1)*a[l]+k*cal(l+k,r));//k-1个人位于a[l]前，k个人位于[l+k,r]这段前
				}
			}
		}
		printf("Case #%d: %d\n",ca,dp[1][n]);
	}
	return 0;
}
