#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<map>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int maxn=1e4+1e3;
const int maxm=4e4+4e3;
int level[maxn];
int head[maxn],cnt;
struct edge{int v,nex;ll w;}e[maxm];
void init()
{
	cnt=0;
	memset(head,-1,sizeof head);
}
void add(int u,int v,ll w)
{
	e[cnt].v=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void add2(int u,int v,ll w,bool op)//是否为有向图
{
	add(u,v,w);
	add(v,u,op?0:w);
}
bool bfs(int s,int t)
{
	queue<int>q;
	memset(level,0,sizeof level);
	level[s]=1;
	q.push(s);
	while(!q.empty())
	{
		int x=q.front();
		q.pop();
		if(x==t)return 1;
		for(int u=head[x];~u;u=e[u].nex)
		{
			int v=e[u].v;ll w=e[u].w;
			if(!level[v]&&w)
			{
				level[v]=level[x]+1;
				q.push(v);
			}
		}
	}
	return 0;
}
ll dfs(int u,ll maxf,int t)
{
	if(u==t)return maxf;
	ll ret=0;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].v;ll w=e[i].w;
		if(level[u]+1==level[v]&&w)
		{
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
ll Dinic(int s,int t)
{
	ll ans=0;
	while(bfs(s,t))
	ans+=dfs(s,INF,t);
	return ans;
}
int t,n,m,a,b,c,v;
char s[105][105];
int f(int x,int y){
	return x*m+y;
}
int main()
{
    scanf("%d",&t);
    while(t--){
    	init();
    	scanf("%d%d%d%d",&n,&m,&a,&b);
    	int st=10500,ed=st+1;
    	for(int i=1;i<=n;++i){
    		scanf("%s",s[i]);
    	}
    	for(int i=1;i<=n;++i){
    		for(int j=0;j<m;++j){
    			if(s[i][j]=='1')continue;
    			if(i-1>=1 && s[i-1][j]!='1')add2(f(i-1,j),f(i,j),1,0);
    			if(j-1>=0 && s[i][j-1]!='1')add2(f(i,j-1),f(i,j),1,0);
    		}
    	}
    	for(int i=1;i<=a;++i){
    		scanf("%d",&v);v--;
    		add2(st,f(0,v),1,0);
    		if(s[1][v]!='1')add2(f(0,v),f(1,v),1,0);
    	}
    	for(int j=1;j<=b;++j){
    		scanf("%d",&v);v--;
    		add2(f(n+1,v),ed,1,0);
    		if(s[n][v]!='1')add2(f(n,v),f(n+1,v),1,0);
    	}
    	puts(Dinic(st,ed)==a?"Yes":"No");
    }
	return 0;
}
