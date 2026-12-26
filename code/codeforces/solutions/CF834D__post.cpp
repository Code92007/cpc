#include<iostream>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
const int maxn=35010;
int n,k;
int a[maxn];
int dp[maxn],last[maxn];
int dat[maxn*4],cov[maxn*4];
void pushup(int p)
{
	dat[p]=max(dat[p<<1],dat[p<<1|1]);
}
void pushdown(int p,int l,int r)
{
	if(cov[p])
	{
		dat[p<<1]+=cov[p];
		dat[p<<1|1]+=cov[p];
		cov[p<<1]+=cov[p];
		cov[p<<1|1]+=cov[p];
		cov[p]=0;
	}
}
void build(int p,int l,int r)
{
	cov[p]=0;
	if(l==r)
	{
		dat[p]=dp[l];
		return;
	}
	int mid=(l+r)>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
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
	int mid=(l+r)>>1;
	if(ql<=mid)update(p<<1,l,mid,ql,qr,v);
	if(qr>=mid+1)update(p<<1|1,mid+1,r,ql,qr,v);
	pushup(p);
}
int query(int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)return dat[p];
	int res=0,mid=(l+r)>>1;
	pushdown(p,l,r);
	if(ql<=mid)res=max(res,query(p<<1,l,mid,ql,qr));
	if(qr>=mid+1)res=max(res,query(p<<1|1,mid+1,r,ql,qr));
	return res;
}
int main()
{
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	for(int i=1;i<=k;++i)
	{
		build(1,0,n);
		for(int j=1;j<=n;++j)
		dp[j]=last[a[j]]=0;
		for(int j=1;j<=n;++j)
		{
			update(1,0,n,last[a[j]],j-1,1);
			last[a[j]]=j;
			dp[j]=query(1,0,n,0,j-1);
		}
	}
	printf("%d\n",dp[n]);
	return 0;
}
