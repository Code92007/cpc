#include<iostream>
#include<cstdio>
#include<cstring>
const int maxn=1e5+10;
int to[maxn],nex[maxn];
int head[maxn],num,cnt;
int siz[maxn];
int dfn[maxn];
int tree[maxn];
int n,m;
struct query
{
	int op,i,a;
}a[4*maxn];
void add(int u,int v)
{
	to[++cnt]=v;
	nex[cnt]=head[u];
	head[u]=cnt;
}
void dfs(int u)
{
	siz[u]++;
	dfn[u]=++n;
	for(int i=head[u];i;i=nex[i])
	{
		int v=to[i];
		dfs(v);
		siz[u]+=siz[v];
	}
}
void update(int x,int v)
{
	for(int i=x;i<=n;i+=i&-i)
	tree[i]+=v;
}
int ask(int x)
{
	int res=0;
	for(int i=x;i;i-=i&-i)
	res+=tree[i];
	return res;
}
int main()
{
	scanf("%d",&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&a[i].op,&a[i].i);
		if(a[i].op==2)scanf("%d",&a[i].a);
		if(a[i].op==1)
		{
			num++;
			add(a[i].i,num);
			a[i].i=num;//将1询问的结点赋为新的根节点
		}
	}
	dfs(0);//节点可以0开头，但时间戳映射到差分BIT上一定从1开始
	for(int i=1;i<=m;++i)
	{
		if(a[i].op==1)
		{
			int v=ask(dfn[a[i].i]);
			update(dfn[a[i].i],-v);//由于非负 子树一定大 对树根清零 子树一定非负
			update(dfn[a[i].i]+1,v);//这里如果+1是只对树根清0 +siz[a[i].i]则对整棵树清零
		}
		else if(a[i].op==2)
		{
			update(dfn[a[i].i],a[i].a);
			update(dfn[a[i].i]+siz[a[i].i],-a[i].a);
		}
		else printf("%d\n",ask(dfn[a[i].i]));
	}
	return 0;
}
