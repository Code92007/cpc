#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=5e5+10;
int n,m,l,r;
char op[5];
//tr[]:维护差分数组前缀和
//gcd[]:维护差分数组区间gcd
ll res,v,a[maxn],tr[maxn],gcd[maxn*5];
void add(int x,ll v)
{
	for(int i=x;i<=n;i+=i&-i)
	tr[i]+=v;
}
ll sum(int x)
{
	ll ans=0;
	for(int i=x;i>0;i-=i&-i)
	ans+=tr[i];
	return ans;
}
void pushup(int p)
{
	gcd[p]=__gcd(gcd[p<<1],gcd[p<<1|1]);
}
void build(int p,int l,int r)
{
	if(l==r)
	{
		gcd[p]=a[l];
		return;
	}
	int m=l+r>>1;
	build(p<<1,l,m);
	build(p<<1|1,m+1,r);
	pushup(p);
}
void update(int p,int l,int r,int pos,ll v)
{
	if(l==r)
	{
		gcd[p]+=v;
		return;
	}
	int m=l+r>>1;
	if(pos<=m)update(p<<1,l,m,pos,v);
	else update(p<<1|1,m+1,r,pos,v);
	pushup(p);
}
ll ask(int p,int l,int r,int ql,int qr)
{
	if(ql>qr)return 0;
	if(ql<=l&&r<=qr)return gcd[p];
	ll res=0;
	int m=l+r>>1;
	if(ql<=m)res=__gcd(res,ask(p<<1,l,m,ql,qr));
	if(qr>m)res=__gcd(res,ask(p<<1|1,m+1,r,ql,qr));
	return res;
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)
	scanf("%lld",&a[i]);
	for(int i=n;i>=1;--i)
	{
		a[i]=a[i]-a[i-1];
		add(i,a[i]);
	}
	build(1,1,n);
	while(m--)
	{
		scanf("%s",op);
		if(op[0]=='C')
		{
			scanf("%d%d%lld",&l,&r,&v);
			add(l,v);
			update(1,1,n,l,v);
			if(r+1<=n)
			{
				add(r+1,-v);
				update(1,1,n,r+1,-v);
			}
		}
		else if(op[0]=='Q')
		{
			scanf("%d%d",&l,&r);
			printf("%lld\n",abs(__gcd(sum(l),ask(1,1,n,l+1,r))));
		}
	}
	return 0;
}
