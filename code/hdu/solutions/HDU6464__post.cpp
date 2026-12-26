#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
using namespace std;
const int mod=1e9+7;
const int maxn=1e5+10;
typedef long long ll;
struct node
{
	int op;
	ll x,y;
}e[maxn];
ll num[maxn*5],sum[maxn*5];
ll a[maxn];
int q,n;
void pushup(int p)
{
	num[p]=num[p<<1]+num[p<<1|1];
	sum[p]=(sum[p<<1]+sum[p<<1|1])%mod;
}
void update(int p,int l,int r,int pos,ll v)
{
	if(l==r)
	{
		num[p]+=v;
		(sum[p]+=v*a[l]%mod)%mod;
		return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)update(p<<1,l,mid,pos,v);
	else update(p<<1|1,mid+1,r,pos,v);
	pushup(p);
}
ll ask(int p,int l,int r,ll cnt)
{
	if(cnt==0)return 0;
	if(l==r)return cnt*a[l]%mod;
	int mid=(l+r)/2;
	if(num[p<<1]>cnt)return ask(p<<1,l,mid,cnt)%mod;
	else return (sum[p<<1]+ask(p<<1|1,mid+1,r,cnt-num[p<<1]))%mod;
}
int main()
{
	scanf("%d",&q);
	for(int i=1;i<=q;++i)
	{
		scanf("%d%lld%lld",&e[i].op,&e[i].x,&e[i].y);
		if(e[i].op==1)a[++n]=e[i].y;
	}
	sort(a+1,a+n+1);
	n=unique(a+1,a+n+1)-(a+1);
	for(int i=1;i<=q;++i)
	{
		if(e[i].op==1)
		{
			int pos=lower_bound(a+1,a+n+1,e[i].y)-a;
			update(1,1,n,pos,e[i].x);
		}
		else
		{
			ll L=ask(1,1,n,e[i].x-1);
			ll R=ask(1,1,n,e[i].y);
			//printf("R:%lld L:%lld\n",R,L);
			printf("%lld\n",(R-L+mod)%mod);
		}
	}
	return 0;
}
