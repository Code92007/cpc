#include<iostream>
#include<cstdio>
#include<cstring>
#include<map>
using namespace std;
const int maxn=1e5+10;
int T,head[maxn],cnt;
struct edge{
	int to,nex;
}e[maxn<<1];
void init()
{
	memset(head,-1,sizeof(head));
	cnt=0;
}
void add(int u,int v)
{
	e[cnt].to=v;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
int dfs(int u,int fa)
{
	int sg=0;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].to;
		if(v!=fa)sg^=(dfs(v,u)+1);
	}
	return sg;
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		int n;
		init();
		scanf("%d",&n);
		for(int i=1;i<n;++i)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			add(u,v);
			add(v,u);
		}
		int ans=0;
		ans=dfs(1,-1);//dfs(now,fa)
		if(ans)puts("Alice");
		else puts("Bob");
	}
	return 0;
}
