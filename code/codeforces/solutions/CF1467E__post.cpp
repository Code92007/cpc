#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=2e5+10;
map<int,int>to;
vector<int>e[N];
int n,a[N],u,v,x,ans;
int in[N],out[N],c;
int add,sum[N];
int up[N],cnt[N];
void dfs(int u,int fa){
	in[u]=++c;
	int pre=cnt[a[u]];
	for(auto &v:e[u]){
		if(v==fa)continue;
		int ppre=cnt[a[u]];
		dfs(v,u);
		int nnow=cnt[a[u]];
		if(nnow-ppre>0){//v子树有a[u] 对区间[in[v],out[v]]以外的区间打标
			sum[1]++;
			sum[in[v]]--;
			sum[out[v]+1]++;
		}
	}
	out[u]=c;
	cnt[a[u]]++;
	int now=cnt[a[u]];
	if(now-pre<up[a[u]]){//子树外有a[u] 对区间[in[u],out[u]]打标
		sum[in[u]]++;
		sum[out[u]+1]--;
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		if(!to.count(a[i])){
			to[a[i]]=++x;
		}
	}
	for(int i=1;i<=n;++i){
		a[i]=to[a[i]];
		up[a[i]]++;
	}
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		e[u].pb(v);e[v].pb(u);
	}
	dfs(1,-1);
	for(int i=1;i<=n;++i){
		add+=sum[i];
		if(!add){
			ans++;
		}
	}
	printf("%d\n",ans);
    return 0;
}
