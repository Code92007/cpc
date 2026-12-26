#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<cmath>
#include<iostream>
#include<algorithm>
using namespace std;
const int maxn=2005;
int cas,n,now;
double ans;
double x[maxn];
double x1,y1,x2,y2;
struct node
{
	int l,r;
	double len2,len1;//被覆盖两次的长度,被覆盖一次的长度
	int cnt;//当前有cnt条重叠的下线段
}e[maxn*5];
struct edge
{
	double l,r,h;//当前线段的左界,右界,高度
	int op;//矩形op==1是下线段,-1是上线段
	edge(){}
	edge(double ll,double rr,double hh,int o):l(ll),r(rr),h(hh),op(o){}
	friend bool operator<(edge a,edge b){return a.h<b.h;}
}g[maxn];
void build(int p,int l,int r)
{
	e[p].l=l;e[p].r=r;
	e[p].len2=e[p].len1=0;
	e[p].cnt=0;
	if(l==r)return;
	int mid=(l+r)/2;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
}
void pushup(int p)
{
	if(e[p].cnt>1)e[p].len2=e[p].len1=x[e[p].r+1]-x[e[p].l];//[l,r)的线段由[l,r-1]表示,但长度仍为[l,r]的长度
	//当前父覆盖了1边 考虑让子的不完整1边变为不完整2边
	/*
	  形如
	  -------- e[p].cnt++;
	  --    -- e[p<<1].cnt=e[p<<1|1].cnt=1
	*/
	else if(e[p].cnt==1)
	{
		if(e[p].l==e[p].r)e[p].len2=0;
		else e[p].len2=e[p<<1].len1+e[p<<1|1].len1;
		e[p].len1=x[e[p].r+1]-x[e[p].l];
	}
	else
	{
		if(e[p].l==e[p].r)e[p].len2=e[p].len1=0;
		else
		{
			e[p].len2=e[p<<1].len2+e[p<<1|1].len2;
			e[p].len1=e[p<<1].len1+e[p<<1|1].len1;
		}
	}
}
void update(int p,int ql,int qr,int op)
{
	if(ql<=e[p].l&&e[p].r<=qr)
	{
		e[p].cnt+=op;
		pushup(p);
		return;
	}
	int mid=(e[p].l+e[p].r)/2;
	if(ql<=mid)update(p<<1,ql,qr,op);
	if(qr>mid)update(p<<1|1,ql,qr,op);
	pushup(p);
}
int main()
{
	scanf("%d",&cas);
	while(cas--)
	{
	    scanf("%d",&n);
		for(int i=1;i<=n;++i)//1到2*n
		{
			scanf("%lf%lf%lf%lf",&x1,&y1,&x2,&y2);
			x[2*i-1]=x1;
			x[2*i]=x2;
			g[2*i-1]=edge(x1,x2,y1,1);
			g[2*i]=edge(x1,x2,y2,-1);
		}
		sort(x+1,x+2*n+1);
		now=1;
		for(int i=2;i<=2*n;++i)//强制去重x数组
		if(x[i]!=x[now])x[++now]=x[i];
		build(1,1,now);
		sort(g+1,g+2*n+1);
		ans=0;
		for(int i=1;i<=2*n-1;++i)
		{
			int l=lower_bound(x+1,x+now+1,g[i].l)-x;
			int r=lower_bound(x+1,x+now+1,g[i].r)-x;
			//[l,l+1)代表线段l,边权线段比点少一个 3个点2条边
			//[l,r)内有线段r-l条,故用[l,r-1]来代替
			//每个线段对应一个标号
			update(1,l,r-1,g[i].op);
			//printf("[%d]:%lf [%d]:%lf\n",i+1,g[i+1].h,i,g[i].h);
			//printf("e[1].len2:%lf\n",e[1].len2);
			ans+=(g[i+1].h-g[i].h)*e[1].len2;
		}
		printf("%.2lf\n",ans);
	}
	return 0;
}
