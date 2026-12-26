#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
const ll INF=1e14,N=210,M=2*N*N+10;
int level[N],head[N],cnt;
int n,m,a[N][N],ss,ee;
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
    init();
    scanf("%d%d",&n,&m);
    ll psum=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            scanf("%d",&a[i][j]);
            if(a[i][j]>0)psum+=a[i][j];
        }
    }
    ss=n+m+1,ee=n+m+2;
    for(int i=1;i<=n;++i){
        ll nsum=0;
        for(int j=1;j<=m;++j){
            if(a[i][j]<0)nsum+=abs(a[i][j]);
        }
        add2(ss,i,nsum,1);
    }
    for(int j=1;j<=m;++j){
        ll nsum=0;
        for(int i=1;i<=n;++i){
            if(a[i][j]<0)nsum+=abs(a[i][j]);
        }
        add2(n+j,ee,nsum,1);
    }
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            if(a[i][j]>=0){
                add2(i,n+j,a[i][j],1);
            }
            else{
                add2(n+j,i,INF,1);
            }
        }
    }
    printf("%lld\n",psum-Dinic(ss,ee));
	return 0;
}
/*
考虑最小割，超级源点S行点i列点j超级汇点T，
行i和列j都不选、只选i、只选j、ij都选这四种情况需要和切i-j、切S-i、切j-T对应，
其中aij为负对ij不能都选的限制必须放在ij这条边上，
aij为负划给一边的时候不能两个都选，
所以只能是ij划给S认为是选j没选i，划给T认为是选i没选j，
所以有S-i代表选i的损失（负代价之和的绝对值），T-j代表选j的损失，
但是此时割掉ij无法区分ij全选还是全没选，
所以ij之间需要建有向边，
aij为正连边i->j代价aij，割掉aijS->i联通j->T联通表示ij都不选损失掉的正代价，
aij为负连边j->i代价INF，割掉aij时有反向流量i->j此时s->j联通i->t联通表示ij都选，
但因为代价INF所以割不掉，最后答案是全局正代价和-最小割
*/