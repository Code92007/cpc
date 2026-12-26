#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=5e5+10;
const int maxm=1e5+10;
int t;
int n,X[maxm];
int dat[maxn],res;
map<int,int>id;
struct node
{
	int x,y,v;
}e[maxm];
bool operator<(node a,node b)
{
	if(a.y!=b.y)return a.y<b.y;
	return a.x>b.x;
}
void update(int p,int l,int r,int x,int v)
{
	if(l==r)
	{
		dat[p]=max(dat[p],v);
		return;
	}
	int mid=(l+r)>>1;
	if(x<=mid)update(p<<1,l,mid,x,v);
	else update(p<<1|1,mid+1,r,x,v);
	dat[p]=max(dat[p<<1],dat[p<<1|1]);
}
int ask(int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)return dat[p];
	int mid=(l+r)>>1;
	int res=0;
	if(ql<=mid)res=max(res,ask(p<<1,l,mid,ql,qr));
	if(qr>=mid+1)res=max(res,ask(p<<1|1,mid+1,r,ql,qr));
	return res;
}
void init()
{
	id.clear();
	memset(dat,0,sizeof dat);
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		init();
		scanf("%d",&n);
		for(int i=1;i<=n;++i)
		{
			scanf("%d%d%d",&e[i].x,&e[i].y,&e[i].v);
			X[i]=e[i].x;
		}
		sort(X+1,X+n+1);
		int num=unique(X+1,X+n+1)-(X+1);
		for(int i=1;i<=num;++i)id[X[i]]=i;
		sort(e+1,e+n+1);
		for(int i=1;i<=n;++i)
		{
			e[i].x=id[e[i].x];
			if(e[i].x==1)res=0;
			else res=ask(1,1,n,1,e[i].x-1);
			update(1,1,n,e[i].x,res+e[i].v);
		}
		printf("%d\n",ask(1,1,n,1,n));
    }
	return 0;
}
