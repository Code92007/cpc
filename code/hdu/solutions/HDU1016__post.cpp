#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int n,cnt,step[20];
bool ok[45],vis[20];
void init()
{
	for(int i=2;i<45;++i)
	{
		for(int j=i*i;j<45;j+=i)
		ok[j]=1;
	}
}
void dfs(int pos)
{
	if(pos==n)
	{
		for(int i=0;i<n;++i)
		printf("%d%c",step[i],i==n-1?'\n':' ');
		return;
	}
	for(int i=2;i<=n;++i)
	{
		if(vis[i])continue;
		if(!ok[i+step[pos-1]]&&(pos<n-1||(pos==n-1&&!ok[1+i])))
		{
			step[pos]=i;
			vis[i]=1;
			dfs(pos+1);
			vis[i]=0;
		}
	}
}
int main()
{
	init();
	step[0]=1;
	while(~scanf("%d",&n))
	{
		memset(vis,0,sizeof vis);
		printf("Case %d:\n",++cnt);
		dfs(1);
		puts("");
	}
	return 0;
}
