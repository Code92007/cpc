#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
struct node
{
	int x,y;
}step[11];
int n,ans[11];
bool vis[11];
void dfs(int pos,int num)
{
	if(pos==num)
	{
		ans[num]++;
		return;
	}
	for(int i=1;i<=num;++i)
	{
		if(vis[i])continue;
		step[pos].x=1+pos;step[pos].y=i;
		bool flag=1;
		for(int j=0;j<pos&&flag;++j)
		{
			if(step[j].y-step[j].x==step[pos].y-step[pos].x)flag=0;
			if(step[j].y+step[j].x==step[pos].y+step[pos].x)flag=0;
			if(step[j].y==step[pos].y)flag=0;
		}
		if(flag)
		{
			vis[i]=1;
			dfs(pos+1,num);
			vis[i]=0;
		}
	}
}
void init()
{
	for(int i=1;i<=10;++i)
	{
		memset(vis,0,sizeof vis);
		dfs(0,i);
	}
}
int main()
{
	init();
	while(~scanf("%d",&n)&&n)
	printf("%d\n",ans[n]);
	return 0;
}
