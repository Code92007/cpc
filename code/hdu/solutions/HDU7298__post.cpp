#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf=0x3f3f3f3f3f3f3f3fll;
const int INF=0x3f3f3f3f,maxn=9e3+10,maxm=maxn*8,M=(1<<10)+5;
int level[maxn];
int head[maxn],a[maxn],cnt;
int n,m,k,u,v,las[maxn];
struct edge{
	int v,nex;
	ll w;
}e[maxm];
void init(){
	cnt=0;
	memset(head,-1,sizeof head);
}
void add(int u,int v,ll w){
	e[cnt].v=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void add2(int u,int v,ll w,bool op) {
	add(u,v,w);
	add(v,u,op?0:w);
}bool bfs(int s,int t){
	queue<int>q;
	memset(level,0,sizeof level);
	level[s]=1;
	q.push(s);
	while(!q.empty()){
		int x=q.front();
		q.pop();
		if(x==t)return 1;
		for(int u=head[x];~u;u=e[u].nex){
			int v=e[u].v;ll w=e[u].w;
			if(!level[v]&&w){
				level[v]=level[x]+1;
				q.push(v);
			}
		}
	}
	return 0;
}
ll dfs(int u,ll maxf,int t){
	if(u==t)return maxf;
	ll ret=0;
	for(int i=head[u];~i;i=e[i].nex){
		int v=e[i].v;ll w=e[i].w;
		if(level[u]+1==level[v]&&w){
			ll MIN=min(maxf-ret,w);
			w=dfs(v,MIN,t);
			e[i].w-=w;
			e[i^1].w+=w;
			ret+=w;
			if(ret==maxf)break;
		}
	}
	if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
	return ret;
}
ll Dinic(int s,int t){
	ll ans=0;
	while(bfs(s,t))
	ans+=dfs(s,INF,t);
	return ans;
}
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		init();
		scanf("%d%d%d",&n,&m,&k);
		int ss=maxn-1,ee=maxn-2,now=n;
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			las[i]=i;
			add2(ss,i,1,1);
		}
		for(int i=1;i<=m;++i){
			scanf("%d%d",&u,&v);
			int fu=las[u],fv=las[v];
			las[u]=++now;
			las[v]=++now;
			add2(fu,las[u],a[u],1);
			add2(fv,las[v],a[v],1);
			add2(las[u],las[v],1,0);
		}
		for(int i=1;i<=k;++i){
			scanf("%d",&v);
			add2(las[v],ee,a[v],1);
		}
		printf("%lld\n",Dinic(ss,ee));
	}
	return 0;
}
