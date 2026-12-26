#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int N=1e4+10;
const int K=1e7+10;
int head[N],cnt;
struct edge{int v,nex;ll w;}e[2*N];
void add(int u,int v,ll w){e[++cnt]=edge{v,head[u],w};head[u]=cnt;}
bool vis[N];
int n,m,k,query[N],l,r,u,v;
int siz,f[N],sz[N],rt;
ll res,q[N],d[N],w;
void init(){
	cnt=0;
	memset(head,0,sizeof head);
}
//找下一次的重心rt
void getrt(int u,int fa,bool op){
	f[u]=0;sz[u]=1;
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v;
		if(v==fa||vis[v])continue;
		getrt(v,u,op);
		f[u]=max(f[u],sz[v]);
		sz[u]+=sz[v];
	}
	if(op){
		f[u]=max(f[u],siz-sz[u]);
		if(f[u]<f[rt])rt=u;
	}
}
//计算重心u到子树内每个点的距离
void getdis(int u,int fa){
	q[++r]=d[u];
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v;
		ll w=e[i].w;
		if(v==fa||vis[v])continue;
		d[v]=d[u]+w;
		getdis(v,u);
	}
}
//计算以u为根的子树的答案
ll cal(int u,ll w){
	r=0;d[u]=w;
	getdis(u,0);
	l=1;ll ans=0;
	sort(q+1,q+r+1);
	while(l<r){
		if(k-q[l]<q[l])break;
		ll v=upper_bound(q+l+1,q+r+1,k-q[l])-lower_bound(q+l+1,q+r+1,k-q[l]);
		ans+=v;l++;
	}
	return ans;
}
void dfs(int u){
	//每次用在u的子树里任取减去在v的子树里的答案
	//每次只计算 必经过u的答案
	res+=cal(u,0);
	vis[u]=1;
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v;
		ll w=e[i].w;
		if(vis[v])continue;
		res-=cal(v,w);
		getrt(v,u,0);//获得正确的sz[v]
		siz=sz[v];rt=0;
		getrt(v,u,1);
		dfs(rt);
	}
 }
int main(){
	scanf("%d%d",&n,&m);
	init();
	for(int i=1;i<n;++i){
		scanf("%d%d%lld",&u,&v,&w);
		add(u,v,w);add(v,u,w);
	}
	for(int i=1;i<=m;++i){
		scanf("%d",&query[i]);
 	}
	for(int i=1;i<=m;++i){
		for(int j=1;j<=n;++j)
		vis[j]=0;
		res=0;k=query[i];
		f[0]=siz=n;rt=0;
		getrt(1,0,1),dfs(rt);
		puts(res?"AYE":"NAY");
	}
	return 0;
}
