#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=13;
int n,mx,ans[1<<N],bit[N];
bool used[1<<N];
bool dfs(int x,int v)
{
	if(used[v])return 0;
	if(x==mx)return 1;
	ans[x]=v&1;
	used[v]=1;
	if(dfs(x+1,(v<<1)&(mx-1)))return 1;
	if(dfs(x+1,(v<<1|1)&(mx-1)))return 1;
	used[v]=0;
	return 0;
}
int main()
{
	bit[0]=1;
	for(int i=1;i<=11;++i)
	bit[i]=bit[i-1]*2;
	scanf("%d",&n);
	mx=bit[n];
	dfs(1,0);
	printf("%d ",mx);
	for(int i=1;i<n;++i)putchar('0');
	for(int i=1;i<=mx-n+1;++i)printf("%d",ans[i]);
	puts("");
	return 0;
}
