#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
const int maxn=32000;
int C[maxn+5],level[maxn+5];
int n,x,y;
int sum(int i)
{
	int ans=0;
	for(;i;i-=i&(-i))
	ans+=C[i];
	return ans;
}
void add(int i,int v)
{
	for(;i<=maxn+1;i+=i&(-i))
	C[i]+=v;
}
int main()
{
	while(~scanf("%d",&n))
	{
		memset(C,0,sizeof(C));
		memset(level,0,sizeof(level));
		for(int i=0;i<n;++i)
		{
			scanf("%d%d",&x,&y);
			x++;//将x搞到1-32001 BIT下标不能为0
			level[sum(x)]++;
			add(x,1);
		}
		for(int i=0;i<n;++i)
		printf("%d\n",level[i]);
	}
	return 0;
}
