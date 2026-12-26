#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10,mod=1e9+7;
int n,u,v,b,c,sum;
int dp[N][N][2],a[N],tmp[N][2];
int ans[N],p[N],sz[N];
vector<int>e[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void add(int &x,int y){
	x=(x+y)%mod;
}
void dfs(int u,int fa){
	a[u]=1ll*a[u]*sum%mod;
	dp[u][1][0]=p[u];
	dp[u][1][1]=a[u];
	sz[u]=1;
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		for(int i=1;i<=sz[u]+sz[v];++i){
			tmp[i][0]=tmp[i][1]=0;
		}
		for(int i=1;i<=sz[u];++i){
			for(int j=0;j<=sz[v];++j){
				add(tmp[i+j][0],1ll*dp[u][i][0]*dp[v][j][0]%mod);
				add(tmp[i+j][1],1ll*dp[u][i][1]*dp[v][j][0]%mod);
				if(j)add(tmp[i+j][1],1ll*dp[u][i][0]*dp[v][j][1]%mod);
			}
		}
		for(int i=1;i<=sz[u]+sz[v];++i){
			dp[u][i][0]=tmp[i][0];
			dp[u][i][1]=tmp[i][1];
		}
		sz[u]+=sz[v];
	}
	for(int i=1;i<=sz[u];++i){
		add(ans[i],1ll*(1-p[fa]+mod)%mod*dp[u][i][1]%mod);
	}
	dp[u][0][0]=(1-p[u]+mod)%mod;
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;++i){
		scanf("%d%d%d",&a[i],&b,&c);
		sum=(sum+a[i])%mod;
		p[i]=1ll*b*modpow(c,mod-2,mod)%mod;
	}
	sum=modpow(sum,mod-2,mod);
	dfs(1,0);
	for(int i=1;i<=n;++i){
		printf("%d\n",ans[i]);
	}
	return 0;
}
