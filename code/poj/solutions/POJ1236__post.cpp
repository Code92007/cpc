#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=105;
const int maxm=2e4+5;
int n,m,u,v;
int incnt,outcnt;//最后答案 出度为0点的个数
int head[maxn],cnt;
int low[maxn],dfn[maxn],num;//最早非负祖先时间戳 时间戳
int stack[maxn],top,now;//用数组模拟栈 栈顶 当前栈顶值
int par[maxn],tot;//染色 颜色数
bool In[maxn];//是否在栈中
int in[maxn],out[maxn];//如果不在一个连通分量里 统计出度
int sum[maxn];//每个连通分量里的点的个数
struct edge
{
	int to,next;
}e[maxm];
void add(int u,int v)
{
	e[++cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt;
}
void dfs(int u)
{
	low[u]=dfn[u]=++num;
	In[u]=1;
	stack[++top]=u;
	for(int i=head[u];i;i=e[i].next)
	{
		int v=e[i].to;
		if(!dfn[v])
		{
			dfs(v);
			low[u]=min(low[u],low[v]);
		}
		else if(In[v])
		{
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(low[u]==dfn[u])//环的第一个点
	{
		tot++;
		do
		{
			now=stack[top--];
			par[now]=tot;
			sum[tot]++;
			In[now]=0;
		}while(now!=u);
	}
}
void init()
{
	memset(head,0,sizeof head);
	memset(low,0,sizeof low);
	memset(dfn,0,sizeof dfn);
	memset(par,0,sizeof par);
	memset(sum,0,sizeof sum);
	memset(In,0,sizeof In);
	memset(in,0,sizeof in);
	memset(out,0,sizeof out);
	cnt=num=top=tot=0;
	incnt=outcnt=0;
}
void solve()
{
	for(int i=1;i<=n;++i)
	if(!dfn[i])dfs(i);
	for(int u=1;u<=n;++u)
	{
		for(int i=head[u];i;i=e[i].next)
		{
			int v=e[i].to;//u->v的有向边
			//不在同一个连通分量里
			if(par[u]!=par[v])
			out[par[u]]++,in[par[v]]++;
		}
	}
	for(int i=1;i<=tot;++i)//枚举连通分量
	{
		if(!in[i])incnt++;
		if(!out[i])outcnt++;
	}
}
int main()
{
	while(~scanf("%d",&n))
	{
		init();
		for(int i=1;i<=n;++i)
		{
			int x;
			while(~scanf("%d",&x)&&x)
			add(i,x);
		}
		solve();
		if(tot==1)puts("1"),puts("0");//注意特判一个SCC
		else printf("%d\n%d\n",incnt,max(incnt,outcnt));
	}
	return 0;
}
