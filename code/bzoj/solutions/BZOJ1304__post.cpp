#include<bits/stdc++.h>
using namespace std;
#define pb push_back
typedef pair<int,int> P;
typedef long long ll;
const int N=1e4+10;//INF=0x3f3f3f3f;
vector<int>e[N];
bool ok[N];
int b[N],w[N],same[N];
int rt,n,m,u,v,sz[N],dp[N],col[N];
int res,ans;
void dfs(int u,int fa){
	sz[u]=ok[u];
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		if(col[v]==0)b[u]++;
		else if(col[v]==1)w[u]++;
		else if(col[v]==2)same[u]++;
	}
	if(b[u]>w[u]){
		col[u]=0;
		dp[u]=b[u]+same[u]-1;
	}
	else if(b[u]<w[u]){
		col[u]=1;
		dp[u]=w[u]+same[u]-1;
	}
	else{
		col[u]=2;
		dp[u]=w[u]+same[u]-1;
	}
	ans+=dp[u];
}
void dfs2(int u,int fa){
	res=max(res,ans);
	for(auto &v:e[u]){
		if(v==fa)continue;
		if(v<=m)continue;
		int pcu=col[u],pdpu=dp[u],pbu=b[u],pwu=w[u],psu=same[u];
		int pcv=col[v],pdpv=dp[v],pbv=b[v],pwv=w[v],psv=same[v];
		int pans=ans;
		if(col[v]==0)b[u]--;
		else if(col[v]==1)w[u]--;
		else if(col[v]==2)same[u]--;
		sz[u]-=sz[v];
		ans-=dp[u];
		if(b[u]>w[u]){
			col[u]=0;
			dp[u]=b[u]+same[u]-1;
		}
		else if(b[u]<w[u]){
			col[u]=1;
			dp[u]=w[u]+same[u]-1;
		}
		else{
			col[u]=2;
			dp[u]=w[u]+same[u]-1;
		}
		ans+=dp[u];
		if(col[u]==0)b[v]++;
		else if(col[u]==1)w[v]++;
		else if(col[u]==2)same[v]++;
		sz[v]+=sz[u];
		ans-=dp[v];
		if(b[v]>w[v]){
			col[v]=0;
			dp[v]=b[v]+same[v]-1;
		}
		else if(b[v]<w[v]){
			col[v]=1;
			dp[v]=w[v]+same[v]-1;
		}
		else{
			col[v]=2;
			dp[v]=w[v]+same[v]-1;
		}
		ans+=dp[v];
		dfs2(v,u);
		col[u]=pcu,dp[u]=pdpu,b[u]=pbu,w[u]=pwu,same[u]=psu;
		col[v]=pcv,dp[v]=pdpv,b[v]=pbv,w[v]=pwv,same[v]=psv;
		ans=pans;
	}
}
int main(){
	scanf("%d%d",&n,&m);
	res=ans=0;
	for(int i=1;i<=m;++i){
		scanf("%d",&col[i]);
		if(col[i]==0)b[i]++;
		else w[i]++;
		ok[i]=1;
	}
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].pb(v);
		e[v].pb(u);
	}
	rt=m+1;
	dfs(rt,-1);
//	for(int i=1;i<=n;++i){
//		printf("i:%d b:%d w:%d same:%d col:%d dp:%d\n",i,b[i],w[i],same[i],col[i],dp[i]);
//	}
//	printf("ans:%d\n",ans);
	dfs2(rt,-1);
	printf("%d\n",m-res);
	return 0;
}
