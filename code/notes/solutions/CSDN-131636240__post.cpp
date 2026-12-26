#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=1e5+10,maxm=3e6+10,INF=0x3f3f3f3f;
int level[maxn];
int head[maxn],cnt;
int ca,n,m,ss,ee,ten[10],st,sum[maxn];
bool ban[maxn];
struct edge{int v,nex;ll w;}e[maxm];
void init(){
	cnt=0;
	memset(head,-1,sizeof head);
	memset(ban,0,sizeof ban);
}
void add(int u,int v,ll w){
	e[cnt].v=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
//是否为有向图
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
	if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
	return ret;
}
ll Dinic(int s,int t){
	ll ans=0;
	while(bfs(s,t))
	ans+=dfs(s,INF,t);
	return ans;
}
int in(){
	int v;
	scanf("%d",&v);
	return v;
}
void link(int i){
	if(ban[i])return;
	if(sum[i]==sum[st]){
		add2(ss,i,1,1);
		for(int j=0;j<m;++j){
			int x=(i/ten[j])%10,y=i-x*ten[j];
			for(int k:{-1,1}){
				int nx=(x+k+10)%10,ny=y+nx*ten[j];
				if(ban[ny])continue;
				add2(i,ny,1,1);
			}
		}
	}
	else{
		add2(i,ee,1,1);
	}
}
int main(){
	ten[0]=1;
	for(int i=1;i<=6;++i)ten[i]=ten[i-1]*10;
	for(int i=1;i<=ten[5];++i)sum[i]=(sum[i/10]+(i%10))%2;
    scanf("%d",&ca);
    while(ca--){
    	init();
    	scanf("%d%d",&m,&n);
    	ss=ten[m];ee=ten[m]+1;
    	st=in();
    	for(int i=1;i<=n;++i){
    		ban[in()]=1;
    	}
    	for(int i=0;i<ten[m];++i){
    		if(i==st)continue;
    		link(i);
    	}
    	Dinic(ss,ee);
    	link(st);
    	puts(Dinic(ss,ee)?"Alice":"Bob");
    }
	return 0;
}
