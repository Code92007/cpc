#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
struct edge
{
	int v,nex;
}e[205];
int n,m,head[105],sg[105],cnt,ans;
bool ok;
void add(int u,int v)
{
	e[cnt].v=v;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void dfs(int u,int fa)
{
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].v;
		if(v!=fa)
		{
			dfs(v,u);
			sg[u]^=sg[v]+1;
		}
	}
}
int main()
{
	while(~scanf("%d",&n))
	{
		ans=0;ok=0;
		for(int i=0;i<n;++i)//n棵树
		{
		 memset(head,-1,sizeof(head));
		 memset(sg,0,sizeof(sg));
		 cnt=0;
		 scanf("%d",&m);//每棵树m个点
		 for(int i=1;i<m;++i)
		 {
		 	int u,v;
		 	scanf("%d%d",&u,&v);
		 	add(u,v);
		 	add(v,u);
		 }
		 dfs(1,-1);
		 if(sg[1]>1)ok=1;
		 ans^=sg[1];
	    }
	    if((!ans&&!ok)||(ans&&ok))puts("PP");
	    else puts("QQ");
	}
	return 0;
}
