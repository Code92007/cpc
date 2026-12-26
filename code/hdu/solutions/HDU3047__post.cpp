#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=5e4+10;
int n,m;
int a,b,x,ans;
int par[maxn],pos[maxn];
void init()
{
	for(int i=1;i<maxn;++i)
	{
		par[i]=i;
		pos[i]=0;
	}
	ans=0;
}
int find(int x)
{
	if(par[x]==x)return x;
	int fa=par[x];//直接基类
	par[x]=find(par[x]);//路径压缩
	pos[x]+=pos[fa];//树上前缀和 两链变一链 直接连树根
	return par[x];//返回树根
}
bool unite(int x,int y,int v)//y比x大v
{
	int px=find(x),py=find(y);
	if(px==py)
	{
		if(pos[x]+v!=pos[y])return 0;
		return 1;
	}
	//把y所在树的树根挂在x所在树的树根上 只改树根py
	par[py]=px;//rank[py]=rank[y现在]-rank[y之前]==(rank[x]+v)-rank[y]
	pos[py]=pos[x]+v-pos[y];//注意rank可能有负 与将负旋为0的根是等价的
	return 1;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		init();
		while(m--)
		{
			scanf("%d%d%d",&a,&b,&x);
			if(!unite(a,b,x))ans++;
		}
		printf("%d\n",ans);
	}
	return 0;
}
