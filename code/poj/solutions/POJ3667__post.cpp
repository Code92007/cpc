#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<bitset>
using namespace std;
typedef long long ll;
const int maxn=5e4+10;
int n,m;
//p编号代表的这段区间
//L代表左起最长 R代表右起最长 dat代表区间最长不论位置
//cov代表标记 -1不需要操作 0全赋空 1全赋满
int L[5*maxn],R[5*maxn],dat[5*maxn],cov[5*maxn];
void build(int p,int l,int r)
{
	dat[p]=L[p]=R[p]=r-l+1;
	cov[p]=-1;
	if(l==r)return;
	int mid=(l+r)>>1;
    build(p<<1,l,mid);
    build(p<<1|1,mid+1,r);
}
void pushdown(int p,int l,int r)
{
	if(cov[p]!=-1)
	{
		int mid=(l+r)>>1;
		cov[p<<1]=cov[p<<1|1]=cov[p];
		dat[p<<1]=L[p<<1]=R[p<<1]=cov[p]?0:mid-l+1;//0全赋空 1全赋满
		dat[p<<1|1]=L[p<<1|1]=R[p<<1|1]=cov[p]?0:r-mid;//0全赋空 1全赋满
		cov[p]=-1;
	}
}
void pushup(int p,int l,int r)
{
	int mid=(l+r)>>1;
    dat[p]=max(dat[p<<1],dat[p<<1|1]);
    dat[p]=max(dat[p],R[p<<1]+L[p<<1|1]);
    L[p]=L[p<<1];
    if(L[p<<1]==mid-l+1)L[p]+=L[p<<1|1];
    R[p]=R[p<<1|1];
    if(R[p<<1|1]==r-mid)R[p]+=R[p<<1];
}
void update(int p,int l,int r,int ql,int qr,int c)
{
	if(ql<=l&&r<=qr)
	{
		dat[p]=L[p]=R[p]=c?0:r-l+1;
		cov[p]=c;
		return;
	}
	pushdown(p,l,r);
	int mid=(l+r)>>1;
	if(ql<=mid)update(p<<1,l,mid,ql,qr,c);
	if(qr>mid)update(p<<1|1,mid+1,r,ql,qr,c);
	pushup(p,l,r);
}
int ask(int p,int l,int r,int num)
{
	if(l==r)return l;//左对齐之后递归到端点
	pushdown(p,l,r);
	int mid=(l+r)>>1;
	if(dat[p<<1]>=num)return ask(p<<1,l,mid,num);//左
	else if(R[p<<1]+L[p<<1|1]>=num)return mid-R[p<<1]+1;//拼凑
	else return ask(p<<1|1,mid+1,r,num);//右
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		build(1,1,n);
		int op;
		while(m--)
		{
			scanf("%d",&op);
			if(op==1)
			{
				int len;
				scanf("%d",&len);
				if(dat[1]<len)puts("0");//本店最大的间
				else
				{
				 int start=ask(1,1,n,len);
				 printf("%d\n",start);
				 update(1,1,n,start,start+len-1,1);
			    }
		    }
			else if(op==2)
			{
			    int start,len;
			    scanf("%d%d",&start,&len);
			    update(1,1,n,start,start+len-1,0);
			}
		}
    }
	return 0;
}
