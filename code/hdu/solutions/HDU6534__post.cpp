#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=27005*3;
int n,m,k,up;
int b[maxn],cnt;
int l,r;
int pos[maxn],sz;
ll tree[maxn],res;
struct op
{
	int l,v,r;
}a[maxn/3];
struct node
{
	int l,r,id;
	ll ans;
}e[maxn];
bool cmp1(node a,node b)
{
	if(pos[a.l]==pos[b.l])return a.r<b.r;
	return a.l<b.l;
}
bool cmp2(node a,node b)
{
	return a.id<b.id;
}
void update(int x,int v)
{
	for(int i=x;i<=up;i+=i&-i)
	tree[i]+=v;
}
ll sum(int x)
{
	ll ans=0;
	for(int i=x;i>0;i-=i&-i)
	ans+=tree[i];
	return ans;
}
void add(int pos,int op)
{
	res+=sum(a[pos].r)-sum(a[pos].l-1);
	update(a[pos].v,op);
}
void del(int pos,int op)
{
	update(a[pos].v,-op);
	res-=sum(a[pos].r)-sum(a[pos].l-1);
}
int main()
{
	while(~scanf("%d%d%d",&n,&m,&k))
	{
		res=0;
		sz=(int)sqrt(n);
		for(int i=1;i<=n;++i)
		pos[i]=1+(i-1)/sz;
		for(int i=1;i<=n;++i)
		{
		 scanf("%d",&a[i].v);
		 b[++cnt]=a[i].v;
		 b[++cnt]=a[i].l=a[i].v-k;
		 b[++cnt]=a[i].r=a[i].v+k;
	    }
	    sort(b+1,b+cnt+1);
	    up=unique(b+1,b+cnt+1)-(b+1);
	    for(int i=1;i<=n;++i)
	    {
	     a[i].l=lower_bound(b+1,b+up+1,a[i].l)-b;
	     a[i].v=lower_bound(b+1,b+up+1,a[i].v)-b;
	     a[i].r=lower_bound(b+1,b+up+1,a[i].r)-b;
	    }
	    for(int i=1;i<=m;++i)
		{
			scanf("%d%d",&e[i].l,&e[i].r);
			e[i].id=i;
		}
		sort(e+1,e+m+1,cmp1);
		l=1;r=0;
		for(int i=1;i<=m;++i)
		{
			for(;r<e[i].r;r++)add(r+1,1);
			for(;r>e[i].r;r--)del(r,1);
			for(;l<e[i].l;l++)del(l,1);
			for(;l>e[i].l;l--)add(l-1,1);
			e[i].ans=res;
		}
		sort(e+1,e+m+1,cmp2);
		for(int i=1;i<=m;++i)
		printf("%lld\n",e[i].ans);
	}
	return 0;
}
