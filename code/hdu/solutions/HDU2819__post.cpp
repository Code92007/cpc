#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=105;
bool vis[N*2];
int head[N*2],cnt,n,ans;
int link[N*2];
int a[N],b[N],tot,v;
struct edge{int to,next,w;}e[N*N*2];
void init()
{
	memset(head,0,sizeof head);
	cnt=0;
	tot=0;
}
void add(int u,int v)
{
	e[++cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt;
}
bool dfs(int u)
{
	for(int i=head[u];i;i=e[i].next)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(link[v]==-1||dfs(link[v]))
			{
				link[v]=u;
				return 1;
			}
		}
	}
	return 0;
}
int hungary(int n)
{
	int res=0;
	memset(vis,0,sizeof vis);
	memset(link,-1,sizeof link);
	for(int u=1;u<=n;++u)
	{
		memset(vis,0,sizeof vis);
		res+=dfs(u);
	}
	return res;
}
int main()
{
	while(~scanf("%d",&n))
	{
		init();
		for(int i=1;i<=n;++i)
		{
			for(int j=1;j<=n;++j)
			{
				scanf("%d",&v);
				if(v)add(i,j);
			}
		}
		ans=hungary(n);
		if(ans<n){puts("-1");continue;}
		int j;
		for(int i=1;i<=n;++i)//枚举行
		{
			for(j=1;j<=n;++j)
			if(link[j]==i)break;
			if(j!=i)//交换第i列和第j列
			{
				a[++tot]=i;
				b[tot]=j;
				swap(link[i],link[j]);
			}
		}
		printf("%d\n",tot);
		for(int i=1;i<=tot;++i)
		printf("C %d %d\n",a[i],b[i]);
	}
	return 0;
}
