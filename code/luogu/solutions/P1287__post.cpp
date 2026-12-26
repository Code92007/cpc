#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=10;
int n,r,fac[N],dp[N][N];
int main(){
	scanf("%d%d",&n,&r);
	dp[0][0]=fac[0]=1;
	for(int i=1;i<=n;++i){
		fac[i]=fac[i-1]*i;
		for(int j=1;j<=min(i,r);++j){
			dp[i][j]=dp[i-1][j-1]+j*(dp[i-1][j]);
		}
	}
	printf("%d\n",dp[n][r]*fac[r]);
	return 0;
}
