#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=205,mod=1e9+7,inv2=(mod+1)/2;
//dp[i][j]表示距离大的数还有i步 小的数还有j步时先走到大的数的概率
int n,u,v,dep[N],dp[N][N],ans;
vector<int>e[N],now[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void dfs(int u,int fa,int anc){
	dep[u]=dep[fa]+1;
	now[u].pb(u);
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u,anc);
		for(auto &x:now[v]){
			for(auto &y:now[u]){
				int a=dep[x]-dep[u],b=dep[y]-dep[u];
				if(x>y){
					ans=(ans+dp[a][b])%mod;
				}
				else{
					ans=(ans+dp[b][a])%mod;
				}
			}
		}
		for(auto &x:now[v]){
			now[u].push_back(x);
		}
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].pb(v);e[v].pb(u);
	}
	for(int i=1;i<=n;++i){
		dp[0][i]=1;
	}
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			dp[i][j]=1ll*(dp[i-1][j]+dp[i][j-1])%mod*inv2%mod;
		}
	}
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			now[j].clear();
		}
		dfs(i,0,i);
	}
	ans=1ll*ans*modpow(n,mod-2,mod)%mod;
	printf("%d\n",ans);
	return 0;
}
