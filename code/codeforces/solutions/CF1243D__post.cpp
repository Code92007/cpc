#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,mod=1e9+7;
int n,m,u,v,x,y;
int sz[N],par[N];
int rt[N],tot,num;//rt[]:满足par[i]==i的集合
int now[N],ans;//now[i]:现在的点的个数
vector<int>e[N];
int find(int x)
{
	return par[x]==x?x:par[x]=find(par[x]);
}
int main()
{
	//求补图连通块的块数
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)
	{
		par[i]=i;
		sz[i]=1;
	}
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;++i)
	{
		for(int v:e[i])
		{
			if(v>i)continue;
			now[find(v)]++;
		}
		for(int j=1;j<=tot;++j)//1-tot为已出现的点 rt[j]为现存的根
		{
			x=find(rt[j]);
			y=find(i);
			if(x==y)continue;
			if(sz[x]>now[x])
			{
				par[y]=x;
				sz[x]+=sz[y];
			}
		}
		num=0;
		for(int j=1;j<=tot;++j)
		if(find(rt[j])==rt[j])rt[++num]=rt[j];
		if(find(i)==i)rt[++num]=i;
		tot=num;
		for(int v:e[i])
		{
			if(v>i)continue;
			now[find(v)]=0;
		}
	}
	for(int i=1;i<=n;++i)
	if(find(i)==i)ans++;
	printf("%d\n",ans-1);
	return 0;
}
