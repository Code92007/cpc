#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10,M=18;
int t,n,q,u,v,sz[N],par[N][M],dep[N];
vector<int>e[N];
ll dp[N];
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	par[u][0]=fa;
	for(int i=1;i<M;++i){
		par[u][i]=par[par[u][i-1]][i-1];
	}
	sz[u]=1;
	for(int i=0;i<e[u].size();++i){
		int v=e[u][i];
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		dp[u]+=dp[v]+sz[v];
	}
}
void dfs2(int u,int fa){
	if(u!=1){
		dp[u]=(dp[fa]+n-2*sz[u]);
	}
	for(int i=0;i<e[u].size();++i){
		int v=e[u][i];
		if(v==fa)continue;
		dfs2(v,u);
	}
}
ll cal(int a,int b){
	if(dep[a]<dep[b]){
		swap(a,b);
	}
	int la=a,lb=b;
	int d=0,m=a;
	for(int i=M-1;i>=0;--i){
		if((dep[a]-dep[b])>>i&1){
			a=par[a][i];
			d+=(1<<i);
		}
	}
//	a==b 即lca(a,b)==b
	if(a!=b){
		for(int i=M-1;i>=0;--i){
			if(par[a][i]!=par[b][i]){
				a=par[a][i];
				b=par[b][i];
				d+=(1<<(i+1));
			}
		}
		a=par[a][0];b=par[b][0];
		d+=(1<<1);
	}
	if(d==1){
		return dp[la]-(n-sz[la]);
	}
	for(int i=M-1;i>=0;--i){
		if((d/2)>>i&1){
			m=par[m][i];
		}
	}
//	printf("m:%d\n",m);
	ll ans=dp[la]+dp[lb]-dp[m];
//	m是lca的情况 恰与d是偶数能平分的情况统一 故不需特判
	ans-=1ll*sz[m]*(d-d/2);
	ans-=1ll*(n-sz[m])*(d/2);
	return ans;
}
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d%d",&n,&q);
		for(int i=1;i<=n;++i){
			e[i].clear();
			dp[i]=0;
		}
		for(int i=1;i<n;++i){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		dfs2(1,0);
//		for(int i=1;i<=n;++i){
//			printf("%d:%lld\n",i,dp[i]);
//		}
		while(q--){
			scanf("%d%d",&u,&v);
			printf("%lld\n",cal(u,v));
		}
	}
	return 0;
}
