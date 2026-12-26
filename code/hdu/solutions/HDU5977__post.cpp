#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=5e4+10,M=(1<<10)+5;
int head[N],cnt;
struct edge{int v,nex;}e[2*N];
void add(int u,int v){e[++cnt]=edge{v,head[u]};head[u]=cnt;}
bool vis[N];
int n,k,a[N],r,u,v;
int siz,f[N],sz[N],rt;
ll res,q[N],d[N],now[M],w;
void init(int n){
	cnt=0;
	for(int i=1;i<=n;++i){
		vis[i]=head[i]=0;
	}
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
		if(v==fa||vis[v])continue;
		d[v]=d[u]|(1<<a[v]);
		getdis(v,u);
	}
}
//计算以u为根的子树的答案
ll cal(int u,int col){
	r=0;d[u]=col|(1<<a[u]);
	getdis(u,0);
	ll ans=0;
	int up=(1<<k)-1;
	for(int j=0;j<=up;++j){
		now[j]=0;
	}
	for(int i=1;i<=r;++i){
		now[q[i]]++;
	}
	for(int i=0;i<k;++i){
		for(int j=0;j<=up;++j){
			if(!(j>>i&1)){
				now[j]+=now[j|(1<<i)];
			}
		}
	}
	for(int j=1;j<=r;++j){
		ans+=now[up^q[j]];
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
		if(vis[v])continue;
		res-=cal(v,1<<a[u]);
		getrt(v,u,0);//获得正确的sz[v]
		siz=sz[v];rt=0;
		getrt(v,u,1);
		dfs(rt);
	}
 }
int main(){
	while(~scanf("%d%d",&n,&k)){
		init(n);
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			a[i]--;
		}
		for(int i=1;i<n;++i){
			scanf("%d%d",&u,&v);
			add(u,v);add(v,u);
		}
		res=0;
		f[0]=siz=n;rt=0;
		getrt(1,0,1),dfs(rt);
		printf("%lld\n",res);
	}
	return 0;
}
