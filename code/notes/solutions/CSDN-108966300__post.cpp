#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=1e6+10;
int son[N],len[N];//长儿子
int n,u,v;
int l[N],r[N],dfn;//长链的dfs序区间段
int sum[N],ans[N];
vector<int>e[N];
void dfs1(int u,int fa){
	for(int v:e[u]){
		if(v==fa)continue;
		dfs1(v,u);
		if(!son[u] || len[son[u]]<len[v]){
			son[u]=v;
		}
	}
	len[u]=len[son[u]]+1;
}
void dfs2(int u,int fa){
	l[u]=++dfn;
	r[u]=l[u]+len[u]-1;
	if(son[u]){
		dfs2(son[u],u);
		ans[u]=ans[son[u]]+1;//答案来自长儿子
	}
	for(int v:e[u]){
		if(v==fa || v==son[u])continue;
		dfs2(v,u);
		//答案来自短儿子
		for(int j=l[v],k=1;j<=r[v];++j,++k){
			sum[l[u]+k]+=sum[j];
			if((k>ans[u] && sum[l[u]+k]>sum[l[u]+ans[u]]) || (k<ans[u] && sum[l[u]+k]>=sum[l[u]+ans[u]])){
				ans[u]=k;
			}
		}
	}
	sum[l[u]]++;
	if(sum[l[u]]>=sum[l[u]+ans[u]]){
		ans[u]=0;
	}
}
int main(){
	scanf("%d",&n);
	for(int i=2;i<=n;++i){
		scanf("%d%d",&u,&v);
		e[u].pb(v);e[v].pb(u);
	}
	dfs1(1,0);
	dfs2(1,0);
	for(int i=1;i<=n;++i){
		printf("%d\n",ans[i]);
	}
	return 0;
}
