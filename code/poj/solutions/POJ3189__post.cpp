#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int N=1e3+5;
bool vis[N];
int mp[N][22],mx[22];//mx:右yi节点流量限制
int head[N],cnt,ans;
int t,n,m,u,v;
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
bool dfs(int u)
{
	for(int i=head[u];i;i=e[i].next)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(link[v].cnt<mx[v])
			{
				link[v].k[link[v].cnt++]=u;
				return 1;
			}
			for(int j=0;j<link[v].cnt;++j)
			{
				if(dfs(link[v].k[j]))
				{
					link[v].k[j]=u;
					return 1;
				}
			}
		}
	}
	return 0;
}
bool hungary(int n)
{
	memset(link,0,sizeof link);
	for(int u=1;u<=n;++u)
	{
		memset(vis,0,sizeof vis);
		if(!dfs(u))return 0;
	}
	return 1;
}
bool ok(int len)
{
	for(int l=1;l+len-1<=m;++l)//建[l,l+len-1]的图
	{
		init();
		int r=l+len-1;
		for(int i=1;i<=n;++i)
		{
			for(int j=l;j<=r;++j)
			add(i,mp[i][j]);
		}
		if(hungary(n))return 1;
	}
	return 0;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		for(int i=1;i<=n;++i)
		{
			for(int j=1;j<=m;++j)
			{
				scanf("%d",&mp[i][j]);
			}
		}
		for(int i=1;i<=m;++i)
		scanf("%d",&mx[i]);
		int L=0,R=m;//二分最大rank和最小rank的差值
		while(L<=R)
		{
			int mid=(L+R)/2;
			if(ok(mid))R=mid-1;
			else L=mid+1;
		}
		printf("%d\n",L);
	}
	return 0;
}
