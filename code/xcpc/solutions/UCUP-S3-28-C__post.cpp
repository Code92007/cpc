#include<bits/stdc++.h>
#include<vector>
#include<map>
#include<array>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
#define SZ(x) (int)(x.size())
const int N=505,M=5e3+10,INF=0x3f3f3f3f;
int n,m,u,v,w,a[N],b[N],c[N],level[N],head[N],cnt;
int ss,ee;
struct edge{int v,nex;ll w;}e[M];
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
void add2(int u,int v,ll w,bool op){
	add(u,v,w);
	add(v,u,op?0:w);
}
bool bfs(int s,int t){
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
	if(!ret)level[u]=-1;
	return ret;
}
ll Dinic(int s,int t){
	ll ans=0;
	while(bfs(s,t))
	ans+=dfs(s,INF,t);
	return ans;
}
int main(){
	init();
	scanf("%d%d",&n,&m);
	ss=1,ee=n+1;
	rep(i,1,n-1)scanf("%d",&a[i]);
	rep(i,1,n)scanf("%d",&c[i]);
	rep(i,1,n-1)scanf("%d",&b[i]);
	rep(i,2,n){
		add2(ss,i,a[i-1],1);
		add2(i,ee,b[i-1],1);
	}
	rep(i,2,n-1){
		add2(i,i+1,c[i],0);
	}
	add2(ss,n,c[n],1);
	add2(2,ee,c[1],1);
	rep(i,1,m){
		scanf("%d%d%d",&u,&v,&w);
		u++;v++;
		add2(v,u,w,1);
	}
	printf("%lld\n",Dinic(ss,ee));
    return 0;
}
