#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<cmath>
using namespace std;
const int maxn=1e6+10;
int mx[maxn][22];
int n,m;
int a[maxn],num[maxn];
int l,r,pos,ans;
void ST(int n)
{
	for(int i=1;i<=n;++i)
	mx[i][0]=num[i];
	for(int len=1;(1<<len)<=n;++len)
	{
		for(int i=1;i+(1<<len)-1<=n;i++)
		mx[i][len]=max(mx[i][len-1],mx[i+(1<<(len-1))][len-1]);
	}
}
int RMQ(int l,int r)
{
	int len=log(r-l+1)/log(2);
	return max(mx[l][len],mx[r-(1<<len)+1][len]);
}
int erfen(int l,int r)//最大的==a[l]的下标
{
	int v=a[l];
	while(l<r)
	{
		int mid=(l+r)/2;
		if(a[mid]==v)l=mid+1;
		else r=mid;
	}
	if(a[l]!=v)l--;
	return l;
}
int main()
{
	while(~scanf("%d",&n)&&n)
	{
		//num[0]=a[0]=0 默认
		scanf("%d",&m);
		for(int i=1;i<=n;++i)
		scanf("%d",&a[i]);
		for(int i=1;i<=n;++i)
		{
			if(a[i]==a[i-1])num[i]=num[i-1]+1;//尺取 连续子段长度
			else num[i]=1;
		}
		ST(n);
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d",&l,&r);
			pos=erfen(l,r);//[l,pos],[pos+1,r]
			if(pos==r)ans=r-l+1;
			else ans=max(pos-l+1,RMQ(pos+1,r));
			printf("%d\n",ans);
		}
	}
	return 0;
}
