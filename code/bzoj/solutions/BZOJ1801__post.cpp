#include<bits/stdc++.h>
using namespace std;
const int N=105,mod=9999973;
int n,m,ans,fac[N],finv[N],dp[N][N][N];
int C(int n,int m){
	if(n<0 || m<0 || n<m)return 0;
	return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
void init(){
	fac[0]=finv[0]=fac[1]=finv[1]=1;
	for(int i=2;i<N;++i){
		fac[i]=1ll*fac[i-1]*i%mod;
		finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
	}
	for(int i=2;i<N;++i){
		finv[i]=1ll*finv[i-1]*finv[i]%mod;
	}
}
int dfs(int col,int one,int two){
	if(one<0 || two<0)return 0;
	if(one+2*two>2*col)return 0;
	if(!col)return 1;
	int &ans=dp[col][one][two];
	if(~ans)return ans;
	ans=0;
	ans=(ans+dfs(col-1,one,two))%mod;//0
	ans=(ans+1ll*one*dfs(col-1,one-1,two)%mod)%mod;//1
	ans=(ans+1ll*two*dfs(col-1,one+1,two-1)%mod)%mod;//1
	ans=(ans+1ll*one*two%mod*dfs(col-1,one,two-1)%mod)%mod;//2
	ans=(ans+1ll*C(one,2)*dfs(col-1,one-2,two)%mod)%mod;//2
	ans=(ans+1ll*C(two,2)*dfs(col-1,one+2,two-2)%mod)%mod;//2
	return ans;
}
int main(){
	init();
	memset(dp,-1,sizeof dp);
	scanf("%d%d",&n,&m);
	for(int i=0;i<=n;++i){//1
		for(int j=0;i+j<=n;++j){//2
			if(i+2*j<=2*m){
				ans=(ans+1ll*C(n,i+j)*C(i+j,j)%mod*dfs(m,i,j)%mod)%mod;
			}
		}
	}
	printf("%d\n",ans);
	return 0;
}
