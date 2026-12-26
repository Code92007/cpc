#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int maxn=1e5+10;
vector<int>E[maxn];
bool ok[maxn];
int n,m,d;
int u,v,w;//两个距离最远的点
int dis1[maxn],dis2[maxn];
int ans,res;//最大深度 最终答案
void add2(int u,int v)
{
	E[u].push_back(v);
	E[v].push_back(u);
}
void dfs(int dis[],int u,int fa,int dep,int &res)
{
	dis[u]=dep;
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		if(v==fa)continue;
		dfs(dis,v,u,dep+1,res);
	}
	if(dep>ans&&ok[u])//是被影响的点 还是最深的
	{
		ans=dep;
		res=u;//最深节点
	}
}
int main()
{
	scanf("%d%d%d",&n,&m,&d);
	for(int i=1;i<=m;++i)
	{
	 scanf("%d",&u);
	 ok[u]=1;
    }
	for(int i=1;i<n;++i)
	{
		scanf("%d%d",&u,&v);
		add2(u,v);
	}
	ans=-1;//最大深度初始化
	dfs(dis1,1,-1,0,u);//(距离数组,出发点,父节点,当前深度,距出发点最远的节点)
	ans=-1;
	dfs(dis1,u,-1,0,v);
	ans=-1;
	dfs(dis2,v,-1,0,w);
	for(int i=1;i<=n;++i)
	if(dis1[i]<=d&&dis2[i]<=d)res++;
	printf("%d\n",res);
	return 0;
}
