#include<bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
#define lson p<<1,l,mid
#define rson p<<1|1,mid+1,r
using namespace std;
typedef long long ll;
const int maxn=3e5;
const int N=maxn+10;
typedef pair<int,int> P;
map<P,int> last;//last[P]代表这个点上一次存在的位置
vector<P>dat[4*N];//储存点坐标的线段树向量
//把点i处理成在[li,ri]询问内,点i存在
//从而处理成线段树染色问题 如果完整区间包含就不递归子树 称线段树分治
//dfs序访问线段树的树 进入时修改 离开时撤销 用可撤销并查集维护
int n,par[2*N],cntx[2*N],cnty[2*N],sz[2*N];
P a;
ll now,ans[N];
int find(int x)
{
	return par[x]==x?x:find(par[x]);//不带路径压缩,因为要撤销
}
void merge(int x,int y,stack<P> &q)
{
	x=find(x),y=find(y);
	if(x==y)return;
	//按秩合并 按disjoint集合大小合并 小的向大的合 这里不维护高度
	if(sz[x]<sz[y])swap(x,y);
	now-=1ll*cntx[x]*cnty[x];//在用到int*int时,转1ll
	now-=1ll*cntx[y]*cnty[y];
	q.push(P(x,y));//用栈保留更改 由于记录的是两棵树的树根 逆序撤销时只需令par[y]=y即可
	sz[x]+=sz[y];
	cntx[x]+=cntx[y];
	cnty[x]+=cnty[y];
	par[y]=x;
	now+=1ll*cntx[x]*cnty[x];
}
void undo(stack<P> &q)//撤销线段树上这个结点的操作
{
	while(!q.empty())
	{
		int x=q.top().fi;
		int y=q.top().se;
		q.pop();
		now-=1ll*cntx[x]*cnty[x];
		sz[x]-=sz[y];
		cntx[x]-=cntx[y];
		cnty[x]-=cnty[y];
		par[y]=y;//将y还原为没合并之前的树根y
		now+=1ll*cntx[x]*cnty[x];
		now+=1ll*cntx[y]*cnty[y];
	}
}
void update(int p,int l,int r,int ql,int qr,P v)
{
	if(ql<=l&&r<=qr)
	{
		dat[p].pb(v);
		return;
	}
	int mid=(l+r)/2;
	if(ql<=mid)update(lson,ql,qr,v);
	if(qr>mid)update(rson,ql,qr,v);
}
void dfs(int p,int l,int r)
{
	stack<P>q;
	for(auto v:dat[p])//处理当前节点所包含区间的事件
	merge(v.fi,v.se,q);
	if(l==r)ans[l]=now;
	else
	{
		int mid=(l+r)/2;
		dfs(lson);
		dfs(rson);
	}
	undo(q);
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d%d",&a.fi,&a.se);
		a.se+=maxn;
		if(last.count(a))
		{
			update(1,1,n,last[a],i-1,a);//a实际存在的事件时刻是[last[a],i-1]
			last.erase(a);
		}
		else last[a]=i;
	}
	for(auto v:last)//没有被删掉的 认为存在到事件尾
	update(1,1,n,v.se,n,v.fi);//第一维点对 第二维位置
	for(int i=1;i<=maxn;++i)
	par[i]=i,sz[i]=1,cntx[i]=1;
	for(int i=maxn+1;i<=2*maxn;++i)
	par[i]=i,sz[i]=1,cnty[i]=1;
	dfs(1,1,n);//按dfs序,即前序,遍历线段树
	for(int i=1;i<=n;++i)
	printf("%I64d%c",ans[i],i==n?'\n':' ');
	return 0;
}
