#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=2e5+10;
ll sum1[maxn],cnt1;//小数前缀和
ll sum2[maxn],cnt2;//大数前缀和
int tree1[maxn*5],cov1[maxn*5];//小数树
int tree2[maxn*5],cov2[maxn*5];//大数树
int c[maxn];
int n,q,x;
int op,l,r;
int pre1,pre2;//[1,l-1]区间里有多少小数和大数
int num1,num2;//[l,r]区间里有多少小数和大数
void pushup(int a[],int b[],int p)
{
	a[p]=a[p<<1]+a[p<<1|1];
	if((~b[p<<1])&&(~b[p<<1|1]))b[p]=-1;
}
void build(int a[],int b[],int p,int l,int r,int op)
{
	b[p]=-1;//-1表示没有操作,与区间赋0区别
	if(l==r)
	{
		if(op)a[p]=(c[l]<=x);//小于等于x的树
		else a[p]=(c[l]>x);//大于x的树
		return;
	}
	int mid=(l+r)/2;
	build(a,b,p<<1,l,mid,op);
	build(a,b,p<<1|1,mid+1,r,op);
	pushup(a,b,p);
}
void pushdown(int a[],int b[],int p,int l,int r)
{
	if(~b[p])
	{
		int mid=(l+r)/2;
		a[p<<1]=b[p]*(mid-l+1);
		a[p<<1|1]=b[p]*(r-mid);
		b[p<<1]=b[p];
		b[p<<1|1]=b[p];
		b[p]=-1;
	}
}
void update(int a[],int b[],int p,int l,int r,int ql,int qr,int v)//区间赋1或赋0
{
	if(ql<=l&&r<=qr)
	{
		a[p]=v*(r-l+1);
		b[p]=v;
		return;
	}
	pushdown(a,b,p,l,r);
	int mid=(l+r)/2;
	if(ql<=mid)update(a,b,p<<1,l,mid,ql,qr,v);
	if(qr>mid)update(a,b,p<<1|1,mid+1,r,ql,qr,v);
	pushup(a,b,p);
}
int ask(int a[],int b[],int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)return a[p];
	pushdown(a,b,p,l,r);
	int mid=(l+r)/2,ans=0;
	if(ql<=mid)ans+=ask(a,b,p<<1,l,mid,ql,qr);
	if(qr>mid)ans+=ask(a,b,p<<1|1,mid+1,r,ql,qr);
	return ans;
}
int main()
{
	scanf("%d%d%d",&n,&q,&x);
	for(int i=1;i<=n;++i)
	{
	 scanf("%d",&c[i]);
	 if(c[i]<=x)sum1[++cnt1]=sum1[cnt1-1]+c[i];
	 else sum2[++cnt2]=sum2[cnt2-1]+c[i];
	}
	build(tree1,cov1,1,1,n,1);
	build(tree2,cov2,1,1,n,0);
	while(q--)
	{
		scanf("%d%d%d",&op,&l,&r);
		if(op==1)
		{
		if(l>1)
		{
			pre1=ask(tree1,cov1,1,1,n,1,l-1);
			pre2=l-1-pre1;
		}
		else pre1=pre2=0;
		num1=ask(tree1,cov1,1,1,n,l,r);
		num2=(r-l+1)-num1;
		//printf("num1:%d num2:%d sum1:%lld sum2:%lld\n",num1,num2,sum1[num1],sum2[num2]);
		printf("%lld\n",sum1[pre1+num1]-sum1[pre1]+sum2[pre2+num2]-sum2[pre2]);
		}
		else
		{
			num1=ask(tree1,cov1,1,1,n,l,r);
			num2=(r-l+1)-num1;
			update(tree1,cov1,1,1,n,l,r,0);
			update(tree2,cov2,1,1,n,l,r,0);
		    if(op==2)
		    {
		    	update(tree1,cov1,1,1,n,l,l+num1-1,1);
		    	update(tree2,cov2,1,1,n,l+num1,r,1);
		    }
		    else
	     	{
	     		update(tree2,cov2,1,1,n,l,l+num2-1,1);
			    update(tree1,cov1,1,1,n,l+num2,r,1);
		    }
		}
	}
	return 0;
}
