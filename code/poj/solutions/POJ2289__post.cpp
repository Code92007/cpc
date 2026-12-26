#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int N=1e3+5;
bool vis[N];
int head[N],cnt,ans;
int t,n,m,u,v;
char s[20],ch;
struct edge{int to,next,w;}e[N*N*2];
struct node
{
	int cnt;//右yi节点的匹配个数
	int k[N];//与右yi匹配的左节点xi的集合
}link[N];
void init()
{
	memset(head,0,sizeof head);
	cnt=0;
}
void add(int u,int v)
{
	e[++cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt;
}
//mx为u对应的流量 可以先建图再跑
bool dfs(int u,int mx)
{
	for(int i=head[u];i;i=e[i].next)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(link[v].cnt<mx)
			{
				link[v].k[link[v].cnt++]=u;
				return 1;
			}
			for(int j=0;j<link[v].cnt;++j)
			{
				if(dfs(link[v].k[j],mx))
				{
					link[v].k[j]=u;
					return 1;
				}
			}
		}
	}
	return 0;
}
bool hungary(int n,int mx)
{
	memset(link,0,sizeof link);
	for(int u=1;u<=n;++u)
	{
		memset(vis,0,sizeof vis);
		if(!dfs(u,mx))return 0;
	}
	return 1;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		if(!n&&!m)break;
		init();
		for(int i=1;i<=n;++i)
		{
			scanf("%s",s);
			while(1)
			{
				scanf("%d%c",&v,&ch);
				add(i,1+v);
				if(ch=='\n')break;
			}
		}
		int L=0,R=n;
		while(L<=R)
		{
			int mid=(L+R)/2;
			if(hungary(n,mid))R=mid-1;
			else L=mid+1;
		}
		printf("%d\n",L);
	}
	return 0;
}
