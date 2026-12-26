#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
const int maxn=1e6+10;
struct node
{
	int l,r,v;
}e[maxn*45];
//1e5开*40,1e6开*45
//其实开(log(maxn)*(n+m)*maxn)就好
int n,m,cnt;
int ver,op,pos,v;//版本,操作类型,位置,值
int a[maxn];
int root[maxn];//开m+1的规模
void build(int &p,int l,int r)
{
	p=++cnt;
	if(l==r)
	{
		e[p].v=a[l];
		return;
	}
	int mid=(l+r)/2;
	build(e[p].l,l,mid);
	build(e[p].r,mid+1,r);
}
void update(int l,int r,int &cur,int las,int pos,int v)
{
	cur=++cnt;
	e[cur]=e[las];//考虑到树只有一个节点,所以l,r,v都赋成一样的
	if(l==r)
	{
		e[cur].v=v;
		return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)update(l,mid,e[cur].l,e[las].l,pos,v);
	else update(mid+1,r,e[cur].r,e[las].r,pos,v);
}
int query(int p,int l,int r,int pos)
{
	if(l==r)return e[p].v;
	int mid=(l+r)/2;
	if(pos<=mid)return query(e[p].l,l,mid,pos);
	else return query(e[p].r,mid+1,r,pos);
}
int ask(int cur,int las,int pos)
{
	root[cur]=++cnt;
	e[root[cur]]=e[root[las]];
	return query(root[cur],1,n,pos);
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	build(root[0],1,n);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&ver,&op);
		if(op==1)
		{
			scanf("%d%d",&pos,&v);
			update(1,n,root[i],root[ver],pos,v);
		}
		else
		{
			scanf("%d",&pos);
			printf("%d\n",ask(i,ver,pos));
		}
	}
	return 0;
}
