#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
typedef long long ll;
int n,a[maxn];
int b[]={0,2,3,2};
bool check(int x)
{
	if(x==1)return 0;
	for(int i=2;i*i<=x;++i)
	if(x%i==0)return 0;
	return 1;
}
void solve(int n)
{
	if(n==1)
	{
		if(!a[1])puts("2");
		else if(check(a[1]))printf("%d\n",a[1]);
		else puts("Impossible");
	}
	if(n==2)//四种情况
	{
		if(a[1]&&a[2])
		{
			if(check(a[1])&&check(a[2])&&check(a[1]+a[2]))
			printf("%d %d\n",a[1],a[2]);
			else puts("Impossible");
		}
		else if(!a[1]&&!a[2])puts("2 3");
		else if(!a[1]&&a[2])
		{
			if(a[2]==2)puts("3 2");
			else if(check(a[2])&&check(a[2]+2))printf("%d %d\n",2,a[2]);
			else puts("Impossible");
		}
		else
		{
			if(a[1]==2)puts("2 3");
			else if(check(a[1])&&check(a[1]+2))printf("%d %d\n",a[1],2);
			else puts("Impossible");
		}
	}
	if(n==3)//只有2 3 2一组解
	{
		bool flag=1;
		for(int i=1;i<=3;++i)
		{
			if(!a[i])continue;
			if(b[i]!=a[i])flag=0;
		}
		if(!flag)puts("Impossible");
		else puts("2 3 2");
	}
	if(n>=4)puts("Impossible");
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	solve(n);
	return 0;
}
