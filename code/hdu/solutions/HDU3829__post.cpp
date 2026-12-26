#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=505;
bool vis[N];
int head[N],cnt,ans;
int link[N];
int t,n,m,p,u,v;
int lena,lenb;
char a[5],b[5];
struct edge{int to,next,w;}e[N*N*2];
struct ch{char a[5],b[5];}f[N];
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
	while(~scanf("%d%d%d",&n,&m,&p))
	{
		init();
		for(int i=1;i<=p;++i)
		scanf("%s%s",f[i].a,f[i].b);
		for(int i=1;i<=p;++i)
		{
			for(int j=1;j<=p;++j)
			{
				if(i==j)continue;
				if(strcmp(f[i].a,f[j].b)==0||strcmp(f[i].b,f[j].a)==0)
				add(i,j);
			}
		}
		ans=hungary(p)/2;
		printf("%d\n",p-ans);
	}
	return 0;
}
