#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=5e4+10;
int n,m,l,r;
int col[maxn];
int pos[maxn];//pos[i]代表i下标所在的块号
ll now[maxn];//now[i]代表颜色i有几只袜子
ll res,len,dom,g;
int sz;//块的大小
ll gcd(ll a,ll b)
{
	return b?gcd(b,a%b):a;
}
struct node
{
	int l,r,id;
	ll ans;
}e[maxn];
bool cmp1(node a,node b)
{
	if(pos[a.l]==pos[b.l])
    {
        if(pos[a.l]&1)return a.r>b.r;
        else return a.r<b.r;
    }
	return a.l<b.l;
}
bool cmp2(node a,node b)
{
	return a.id<b.id;
}
void add(int pos,int v)
{
	res-=now[col[pos]]*(now[col[pos]]-1);
	now[col[pos]]+=v;
	res+=now[col[pos]]*(now[col[pos]]-1);
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		res=0;
		for(int i=1;i<=n;++i)
		{
		 scanf("%d",&col[i]);
		 now[i]=0;
	    }
		sz=(int)sqrt(n);
		for(int i=1;i<=n;++i)
		pos[i]=1+(i-1)/sz;
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d",&e[i].l,&e[i].r);
			e[i].id=i;
		}
		sort(e+1,e+m+1,cmp1);
		l=1;r=0;//[l,r] 初始什么都没有
		for(int i=1;i<=m;++i)
		{
			for(;r<e[i].r;r++)add(r+1,1);
			for(;r>e[i].r;r--)add(r,-1);
			for(;l<e[i].l;l++)add(l,-1);
			for(;l>e[i].l;l--)add(l-1,1);
			e[i].ans=res;
		}
		sort(e+1,e+m+1,cmp2);
		for(int i=1;i<=m;++i)
		{
			len=(e[i].r-e[i].l+1);
			dom=len*(len-1);
			g=gcd(e[i].ans,dom);
			e[i].ans/=g;
			dom/=g;
			printf("%lld/%lld\n",e[i].ans,dom);
		}
	}
	return 0;
}
