#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;
typedef pair<int,int> P;
const int maxn=505;
const int maxm=1e4+5;
//原图有n个点m条边 但是新树有m个点
int T,n,m,q;
int u,v,num;
int ans;
vector<int>E[maxm];//新树每个节点存的儿子
P edge[maxm];//新树每个节点屯的边
struct DSU
{
	int par[maxn];//原图的连通关系
	void init(int n=500)
	{
		for(int i=1;i<=n;++i)
		par[i]=i;
	}
	void copy(const DSU &b)
	{
		for(int i=1;i<=n;++i)
		par[i]=b.par[i];
	}
	int find(int x)
	{
		return par[x]==x?x:par[x]=find(par[x]);
	}
	void unite(int x,int y)
	{
		x=find(x),y=find(y);
		if(x==y)return;
		par[x]=y;
	}
}e[maxm];//新树里,每个节点建一个并查集
void dfs(int u,int fa)
{
	e[u].copy(e[fa]);//可继承并查集
	e[u].unite(edge[u].first,edge[u].second);//释放u藏的边将其合并
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		dfs(v,u);
	}
}
int main()
{
	scanf("%d",&T);
    for(int cas=1;cas<=T;++cas)
    {
	 scanf("%d%d",&n,&m);
	 for(int i=1;i<=m;++i)//新树有m个点
	 E[i].clear();
	 for(int i=1;i<m;++i)
	 {
	 	scanf("%d",&u);
		E[u].push_back(i+1);
	 }
	 for(int i=1;i<=m;++i)
	 {
	 	scanf("%d%d",&u,&v);
	 	edge[i]=P(u,v);//每个点可以释放一条边
	 }
	 e[0].init(n);
	 dfs(1,0);
	 printf("Case #%d:\n",cas);
	 scanf("%d",&q);
	 while(q--)
	 {
	   ans=0;
	   e[0].init(n);
	   scanf("%d",&num);
	   for(int i=1;i<=num;++i)
	   {
	   	scanf("%d",&u);//在u所在的链并查集里
	   	for(int j=1;j<=n;++j)
	   	{
	   		int fa=e[u].find(j);//在u所在并查集里,fa和j在同一个集合
	   		if(fa!=j)e[0].unite(fa,j);//所以,在0这个并查集里,fa和j也该在同一个集合里
	   	}
	   }
	   for(int i=1;i<=n;++i)
	   if(e[0].find(i)==i)ans++;
	   printf("%d\n",ans);
	 }
	}
	return 0;
}
