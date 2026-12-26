#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
const int N=1e5+10,M=400;
const double eps=1e-9;
struct node
{
	int cnt;
	double a[M],mx;
	node():cnt(0),mx(0){
	}
}e[M];
int n,m,x,y,blk,up,in[N],l[N],r[N],L,R,mid,ans;
double now[N],h;
int main()
{
	scanf("%d%d",&n,&m);
	blk=sqrt(n);
	for(int i=0;i<n;++i)
	{
		in[i]=i/blk;
		l[i]=in[i]*blk;
		r[i]=min(n,l[i]+blk);
	}
	up=in[n-1];
	while(m--)
	{
		scanf("%d%d",&x,&y);
		x--;
		now[x]=1.0*y/(x+1.0);
		int &z=in[x];
		e[z].cnt=e[z].mx=0;
		for(int i=l[x];i<r[x];++i)
		{
			if(now[i]<=e[z].mx)continue;
			e[z].mx=now[i];
			e[z].a[++e[z].cnt]=e[z].mx;
		}
		h=0;ans=0;
		for(int i=0;i<=up;++i)
		{
			if(!e[i].cnt||e[i].mx<=h)continue;
			L=1,R=e[i].cnt;
			while(L<=R)
			{
				mid=(L+R)>>1;
				if(e[i].a[mid]>=h)R=mid-1;
				else L=mid+1;
			}
			ans+=e[i].cnt-L+1;
			h=e[i].a[e[i].cnt];
		}
		printf("%d\n",ans);
	}
	return 0;
}
