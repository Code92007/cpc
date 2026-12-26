#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
const int maxn=3e5+10;
int dat[maxn*5],cov[maxn*5];
int n,m,a[maxn],cnt;
int l,r,len,v,w;
int now,out[maxn];
bool vis[maxn];
vector<int>pos[maxn];
struct node
{
	int l,r,v;
	node(){
	}
	node(int ll,int rr,int vv):l(ll),r(rr),v(vv){
	}
}e[maxn];
bool operator<(node a,node b)
{
	return a.l<b.l||(a.l==b.l&&a.r>b.r);
}
void pushup(int p)
{
	dat[p]=dat[p<<1]+dat[p<<1|1];
}
void build(int p,int l,int r)
{
	if(l==r)
	{
		dat[p]=cov[p]=0;
		return;
	}
	int mid=(l+r)>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
}
void pushdown(int p,int l,int r)
{
	if(cov[p])
	{
		int mid=(l+r)>>1;
		dat[p<<1]=mid-l+1;
		cov[p<<1]=1;
		dat[p<<1|1]=r-mid;
		cov[p<<1|1]=1;
		cov[p]=0;
	}
}
int ask(int p,int l,int r,int x)//x 位置
{
	if(l==r)return dat[p];
	pushdown(p,l,r);
	int mid=(l+r)>>1;
	if(x<=mid)return ask(p<<1,l,mid,x);
	else return ask(p<<1|1,mid+1,r,x);
}
void update(int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)
	{
		dat[p]=(r-l+1);
		cov[p]=1;
		return;
	}
	pushdown(p,l,r);
	int mid=(l+r)>>1;
	if(ql<=mid)update(p<<1,l,mid,ql,qr);
	if(qr>mid)update(p<<1|1,mid+1,r,ql,qr);
	pushup(p);
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
	  scanf("%d",&a[i]);
	  pos[a[i]].push_back(i);
    }
    build(1,1,n);
	scanf("%d",&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d",&v);
		if(vis[v])continue;
		vis[v]=1;
		len=pos[v].size();
		if(!len)continue;
		l=n+1;r=0;
		for(int j=0;j<len;++j)
		{
			w=pos[v][j];
			int op=ask(1,1,n,w);//看w这个值有没有被覆盖
			if(!op)l=min(l,w),r=max(r,w);
		}
		//if(l<=r)printf("l:%d r:%d\n",l,r);
		if(l>r)continue;
		else
		{
			update(1,1,n,l,r);
			e[cnt++]=node(l,r,v);
		}
	}
	sort(e,e+cnt);
	for(int i=0;i<cnt;++i)
	{
		if(e[i].l>now)
		{
			for(int j=now+1;j<e[i].l;++j)//对中间空段赋原值
			out[j]=a[j];
			for(int j=e[i].l;j<=e[i].r;++j)//[e[i].l,e[i].r]赋值
			out[j]=e[i].v;
			now=e[i].r;
		}
	}
	for(int j=now+1;j<=n;++j)//对最后空段赋原值
	out[j]=a[j];
	for(int i=1;i<=n;++i)
	printf("%d%c",out[i],i==n?'\n':' ');
	return 0;
}
