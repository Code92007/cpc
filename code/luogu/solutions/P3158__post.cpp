#include<bits/stdc++.h>
using namespace std;
const int N=31,M=13,up=705,mod=1e9+9;
int n,m,c,a[M],ans,fac[N*N],finv[N*N];
int dp[M][N][N],f[N][N][up],sum[N][N][N][up],num;
int C(int n,int m){
	if(n<0 || m<0 || n<m)return 0;
	return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
void init(){
	fac[0]=finv[0]=fac[1]=finv[1]=1;
	for(int i=2;i<N*N;++i){
		fac[i]=1ll*fac[i-1]*i%mod;
		finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
	}
	for(int i=2;i<N*N;++i){
		finv[i]=1ll*finv[i-1]*finv[i]%mod;
	}
}
int dfs(int x,int row,int col){
	if(!x)return 1;
	if(!row || !col)return 0;
	int &ans=dp[x][row][col];
	if(~ans)return ans;
	ans=0;
	for(int i=1;i<=row;++i){
		for(int j=1;j<=col;++j){
			ans=(ans+1ll*C(row,i)*C(col,j)%mod*f[x][i][j]%mod*dfs(x-1,row-i,col-j)%mod)%mod;
		}
	}
	return ans;
}
int main(){
	init();
	memset(dp,-1,sizeof dp);
	scanf("%d%d%d",&n,&m,&c);
	for(int i=1;i<=c;++i){
		scanf("%d",&a[i]);
	}
	for(int i=1;i<=c;++i){
		for(int j=1;j<=n;++j){
			for(int k=1;k<=m;++k){
				f[i][j][k]=C(j*k,a[i]);
				for(int u=1;u<=j;++u){
					for(int v=1;v<=k;++v){
						if(u==j && v==k)continue;
						f[i][j][k]=(f[i][j][k]+mod-1ll*C(j,u)*C(k,v)%mod*f[i][u][v]%mod)%mod;
					}
				}
			}
		}
	}
	printf("%d\n",dfs(c,n,m));
	return 0;
}
