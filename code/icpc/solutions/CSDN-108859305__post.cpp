#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=2e3+10,M=4e3,O=2*M+5,mod=1e9+7;
int n,m,a[N],c,u,v;
vector<int>e[N];
bool vis[N];
int dp[N][O][2],tp[N][O][2],ans;
void add(int &x,int y){
	x+=y;
	if(x>=mod)x-=mod;
	if(x<0)x+=mod;
}
int dfs(int u){
	vis[u]=1;
	for(int v:e[u]){
		if(vis[v])continue;
		return dfs(v)+1;
	}
	return 1;
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i){
		scanf("%d%d",&u,&v);
		e[u].pb(v);e[v].pb(u);
	}
	vis[1]=1;
	for(int v:e[1]){
		if(!vis[v]){
			a[++c]=dfs(v)+1;
		}
	}
	dp[0][M][0]=tp[0][M][0]=1;
	int sz=0;
	for(int i=1;i<=c;++i){
		for(int j=-sz;j<=sz;++j){
			add(dp[i][j+a[i]+M][0],dp[i-1][j+M][0]);//红
			add(dp[i][j-a[i]+M][0],dp[i-1][j+M][0]);//蓝
			add(dp[i][j+M][0],dp[i-1][j+M][0]);//不

			add(dp[i][j+a[i]+M][1],dp[i-1][j+M][1]);//红
			add(dp[i][j-a[i]+M][1],dp[i-1][j+M][1]);//蓝
			add(dp[i][j+M][1],dp[i-1][j+M][1]);//不

			add(tp[i][j+a[i]+M][0],tp[i-1][j+M][0]);//红
			add(tp[i][j-a[i]+M][0],tp[i-1][j+M][0]);//蓝

			add(tp[i][j+a[i]+M][1],tp[i-1][j+M][1]);//红
			add(tp[i][j-a[i]+M][1],tp[i-1][j+M][1]);//蓝

			for(int x=1;x<a[i];++x){//红x蓝y
				int y=a[i]-x;
				add(dp[i][j+x-y+M][1],2ll*dp[i-1][j+M][0]%mod);//环内点相遇 顺逆
			}
			for(int x=1;x<a[i]-1;++x){
				int y=(a[i]-1)-x;
				add(dp[i][j+x-y+M][1],2ll*dp[i-1][j+M][0]%mod);//环内边相遇 顺逆
			}
			add(tp[i][j+(a[i]-1)+M][1],2ll*tp[i-1][j+M][0]%mod);//红 1号点和边相遇 顺逆
			add(tp[i][j-(a[i]-1)+M][1],2ll*tp[i-1][j+M][0]%mod);//蓝 1号点和边相遇 顺逆
		}
		sz+=a[i];
	}
	add(ans,dp[c][M][1]);
	add(ans,tp[c][M][0]);
	add(ans,tp[c][M][1]);
	printf("%d\n",ans);
	return 0;
}
