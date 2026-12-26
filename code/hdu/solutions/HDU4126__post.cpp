#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<numeric>
using namespace std;
typedef long long ll;
const int N=3005,M=N*N,INF=0x3f3f3f3f;
struct rd{int u,v,w;}e[M];
bool operator<(rd a,rd b){return a.w<b.w;}
struct edge{int v,w,nex;}f[N*2];
int n,m,q,par[N],head[N],dp[N][N],dis[N][N],cnt;
bool used[N][N];
ll ans,sum;
void init()
{
	memset(used,false,sizeof used);
	memset(head,0,sizeof head);
	memset(dis,INF,sizeof dis);
	memset(dp,INF,sizeof dp);
	ans=sum=cnt=0;
}
int find(int x)
{
	return par[x]==x?x:par[x]=find(par[x]);
}
void add(int u,int v,int w)
{
	f[++cnt]=edge{v,w,head[u]};
	head[u]=cnt;
}
void kruskal()
{
	iota(par,par+n,0);//填充0-(n-1)的连续值
	sort(e+1,e+m+1);
	int tot=0,u,v,w;
	for(int i=1;i<=m;++i)
	{
		u=find(e[i].u),v=find(e[i].v),w=e[i].w;
		if(u!=v)
		{
			par[u]=v;sum+=w;tot++;
			add(e[i].u,e[i].v,w);
			add(e[i].v,e[i].u,w);
			used[e[i].u][e[i].v]=used[e[i].v][e[i].u]=1;
		}
		if(tot==n-1)break;
	}
}
//通过枚举树根rt rt与i相通 v通过树外边与rt相通 从而与i相通
int dfs(int u,int fa,int rt)
{
	int res=INF;
	for(int i=head[u];i;i=f[i].nex)
	{
		int v=f[i].v;
		if(v==fa)continue;
		int tmp=dfs(v,u,rt);//v这棵子树 切断了rt到v的路径后 通过树外的一条边 到rt的最小距离
		dp[u][v]=min(dp[u][v],tmp);
		dp[v][u]=dp[u][v];
		res=min(res,tmp);//u这棵子树 间接通过所有v 到rt的最小距离
	}
	if(fa!=rt&&fa!=-1)res=min(res,dis[rt][u]);//u本身 通过树外一条边 到达rt 判断与rt不直连即可
	//fa!=rt时还有一种情况 刚进入dfs(rt,-1,rt)时 应判fa!=-1 但不影响 因为此时dis[u][u]=INF
	return res;
}
int main()
{
	int u,v,w;
	while(~scanf("%d%d",&n,&m))
	{
		if(!n&&!m)break;
		init();
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			e[i]=rd{u,v,w};
			dis[u][v]=dis[v][u]=w;
		}
		kruskal();
		for(int i=0;i<n;++i)
		dfs(i,-1,i);
		scanf("%d",&q);
		for(int i=1;i<=q;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			//printf("u:%d v:%d dp:%d\n",u,v,dp[u][v]);
			if(!used[u][v])ans+=sum;
			else ans+=sum-dis[u][v]+min(dp[u][v],w);
		}
		printf("%.4lf\n",1.0*ans/q);
	}
	return 0;
}
