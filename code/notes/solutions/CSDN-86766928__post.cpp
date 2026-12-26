#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
const int maxn=1e5+10;
typedef long long ll;
struct edge
{
	int to,nex,w;
}e[maxn*2];
struct node
{
	int max;
	ll sum;
}tree[maxn*5];
//par[]:当前点的父亲
//dep[]:当前点的深度(以根为0)
//siz[]:当前点的子树大小(包括自己)
//son[]:当前点的重儿子(siz最大的那个儿子)
//id[]:dfs序时间戳
//arc[]:id[]的映射,如id[u]=v,则arc[v]=u
//top[]:某一条链最靠近树根的结点 即边最靠上的那个端点
//tree[]:按照dfs序建的线段树 重链映射到连续区间 轻链映射到一个点
//cnt:edge的标号;num:时间戳的标号
int par[maxn],dep[maxn],siz[maxn],son[maxn],top[maxn];
int head[maxn],cnt,a[maxn];
int id[maxn],arc[maxn],num;
int n,q;
char op[10];
void add(int u,int v,int w)
{
	e[cnt].to=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
void init()
{
	//memset(par,0,sizeof(par)); 由于dfs1的时候会覆盖 不需要
	//memset(dep,0,sizeof(dep)); 由于后续dep[v]=dep[u]+1 只需更新根节点
	//memset(siz,0,sizeof(siz)) 由于siz[u]=1覆盖 不需要
	//memset(tree,0,sizeof(tree));
	//memset(top,0,sizeof(top)); 后续都是根据根节点更新的
	//memset(id,0,sizeof(id)); num=0了什么都好说
	dep[1]=0;top[1]=1;
	memset(son,0,sizeof(son));
	memset(head,-1,sizeof(head));
	cnt=num=0;

}
void dfs1(int u)
{
	siz[u]=1;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].to;
		if(v!=par[u])
		{
			par[v]=u;
			dep[v]=dep[u]+1;
			dfs1(v);
			siz[u]+=siz[v];
			if(siz[v]>siz[son[u]])son[u]=v;
		}
	}
}
void dfs2(int u)
{
	id[u]=++num;//dfs序 时间戳 id[i]即在线段树的第i位 想象给一颗dfs树标号
	arc[id[u]]=u;//arc[i] 第i位的值对应的原节点
	if(son[u])//优先遍历重儿子 保证重链dfs序相邻
	{
		top[son[u]]=top[u];//重链上的根一定和父相同
		dfs2(son[u]);
	}
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].to;
		if(v!=par[u]&&v!=son[u])//非父 轻儿子
		{
			top[v]=v;//轻链以自己为根
			dfs2(v);
		}
	}
}
void pushup(int p)
{
	tree[p].sum=tree[p<<1].sum+tree[p<<1|1].sum;
	tree[p].max=max(tree[p<<1].max,tree[p<<1|1].max);
}
void build(int p,int l,int r)
{
	if(l==r)
	{
		tree[p].sum=tree[p].max=a[arc[l]];
		return;
	}
	int mid=(l+r)>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
}
void update(int p,int l,int r,int pos,int v)//单点修改
{
	if(l==r)
	{
		tree[p].sum+=v;
		tree[p].max+=v;
		return;
	}
	int mid=(l+r)>>1;
	if(pos<=mid)update(p<<1,l,mid,pos,v);
	else update(p<<1|1,mid+1,r,pos,v);
	pushup(p);
}
ll asksum(int p,int l,int r,int ql,int qr)//区间和
{
     if(ql<=l&&r<=qr)return tree[p].sum;
	 ll res=0;
	 int mid=(l+r)>>1;
	 if(ql<=mid)res+=asksum(p<<1,l,mid,ql,qr);
	 if(qr>mid)res+=asksum(p<<1|1,mid+1,r,ql,qr);
	 return res;
}
ll askmax(int p,int l,int r,int ql,int qr)//区间最值
{
	 if(ql<=l&&r<=qr)return tree[p].max;
	 ll res=-1e18;
	 int mid=(l+r)>>1;
	 if(ql<=mid)res=max(res,askmax(p<<1,l,mid,ql,qr));
	 if(qr>mid)res=max(res,askmax(p<<1|1,mid+1,r,ql,qr));
	 return res;
}
int lca(int u,int v)//重链log 轻链log 故O(log)在线查询LCA
{
	//保证u的那条链的top一直在下
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		u=par[top[u]];//从top走向它的父亲
	}
	//此时top[u]==top[v] 初始状况或未swap 判一下 返回靠上的
	if(dep[u]>dep[v])swap(u,v);
	return u;
}
ll findsum(int u,int v)//u->v链之和 按轻重链找
{
	ll ans=0;
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ans+=asksum(1,1,n,id[top[u]],id[u]);//重链区间和或轻链单点和
		u=par[top[u]];
	}
	//u、v现在top相同 在一条链上
	if(dep[u]>dep[v])ans+=asksum(1,1,n,id[v],id[u]);
	else ans+=asksum(1,1,n,id[u],id[v]);
	return ans;
}
ll findmax(int u,int v)//u->v链上的最大值 按轻重链找
{
	ll ans=-1e18;
	while(top[u]!=top[v])
	{
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ans=max(ans,askmax(1,1,n,id[top[u]],id[u]));//重链区间和或轻链单点和
		u=par[top[u]];
	}
	//u、v现在top相同 在一条链上
	if(dep[u]>dep[v])ans=max(ans,asksum(1,1,n,id[v],id[u]));
	else ans=max(ans,asksum(1,1,n,id[u],id[v]));
	return ans;
}
int main()
{
	//freopen("test.in","r",stdin);
	//freopen("test.out","w",stdout);
	int T;
	scanf("%d",&T);
	while(T--)
	{
	 scanf("%d",&n);
	 init();
	 for(int i=1;i<n;++i)//树 n-1条边 边权
	 {
	 	int u,v,w;
	 	scanf("%d%d%d",&u,&v,&w);
	 	add(u,v,w);
	 	add(v,u,w);
	 }
	 for(int i=1;i<=n;++i)
	 scanf("%d",&a[i]);//点上有点权的情况
	 dfs1(1);
	 dfs2(1);
	 build(1,1,n);
	 /*后续操作*/
    }
	return 0;
}
