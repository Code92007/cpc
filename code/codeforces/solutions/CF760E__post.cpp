#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
int m;
int pos,op,v;
int ans[maxn];
int dat[maxn*5],cov[maxn*5];
void pushup(int p)
{
	dat[p]=max(dat[p<<1],dat[p<<1|1]);
	//其实是维护这两段和是否大于0
	//正+正>0,负+负<0 如果两段和>0一定是大正+小负
}
void pushdown(int p,int l,int r)
{
	if(cov[p])
	{
		int mid=(l+r)/2;
		dat[p<<1]+=cov[p];
		dat[p<<1|1]+=cov[p];
		cov[p<<1]+=cov[p];
		cov[p<<1|1]+=cov[p];
		cov[p]=0;
	}
}
void update(int p,int l,int r,int ql,int qr,int v)
{
	if(ql<=l&&r<=qr)
	{
		dat[p]+=v;
		cov[p]+=v;
		return;
	}
	pushdown(p,l,r);
	int mid=(l+r)/2;
	if(ql<=mid)update(p<<1,l,mid,ql,qr,v);
	if(qr>mid)update(p<<1|1,mid+1,r,ql,qr,v);
	pushup(p);
}
int ask(int p,int l,int r)
{
	if(l==r)return dat[p]>0?ans[l]:-1;
	pushdown(p,l,r);
	int mid=(l+r)/2;
	if(dat[p<<1|1]>0)return ask(p<<1|1,mid+1,r);
	if(dat[p<<1]>0)return ask(p<<1,l,mid);
	return -1;
}
int main()
{
	scanf("%d",&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&pos,&op);
		if(op)
		{
			scanf("%d",&v);
			ans[pos]=v;
			update(1,1,m,1,pos,1);
		}
		else update(1,1,m,1,pos,-1);
		printf("%d\n",ask(1,1,m));
	}
	return 0;
}
