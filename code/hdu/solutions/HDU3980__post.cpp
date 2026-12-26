#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e3+5;
int t,n,m,sg[maxn];
bool vis[maxn];
void getsg()
{
	for(int i=0;i<m;++i)sg[i]=0;
	sg[m]=1;
	for(int i=m+1;i<=n;++i)
	{
		memset(vis,0,sizeof vis);
		for(int j=0;j<=i-m;++j)
		vis[sg[j]^sg[i-m-j]]=1;
		for(int j=0;;++j)
		if(!vis[j])
		{
			sg[i]=j;
			break;
		}
	}
}
int main()
{
	scanf("%d",&t);
	for(int k=1;k<=t;++k)
	{
		memset(sg,0,sizeof(sg));
		scanf("%d%d",&n,&m);
		printf("Case #%d: ",k);
		getsg();
		if((n>m&&!sg[n-m])||n==m)puts("aekdycoin");
		else puts("abcdxyzk");
	}
	return 0;
}
