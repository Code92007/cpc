#include<bits/stdc++.h>
using namespace std;
const int N=51,mod=1e9+7;
int n,k,dp[N][N][N*N];
void add(int &x,int y){
	x=(x+y)%mod;
}
int main(){
	scanf("%d%d",&n,&k);
	dp[0][0][0]=1;
	//dp[1][1][0]
	for(int i=0;i<n;++i){
		for(int j=0;j<=i;++j){
			for(int l=0;l<=k;++l){
				if(!dp[i][j][l])continue;
				if(l+2*j<=k)add(dp[i+1][j][l+2*j],1ll*(2*j+1)*dp[i][j][l]%mod);
				if(l+2*(j+1)<=k)add(dp[i+1][j+1][l+2*(j+1)],dp[i][j][l]);
				if(j-1>=0 && l+2*(j-1)<=k)add(dp[i+1][j-1][l+2*(j-1)],1ll*(j*j)*dp[i][j][l]%mod);
			}
		}
	}
	printf("%d\n",dp[n][0][k]);
	return 0;
}
