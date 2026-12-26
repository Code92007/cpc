#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int n,sg[2005];
bool vis[2005];
void getsg()
{
	sg[0]=0;
	sg[1]=sg[2]=sg[3]=1;
	sg[4]=sg[5]=2;
	for(int i=6;i<=2000;++i)
	{
		memset(vis,0,sizeof vis);
		vis[sg[i-3]]=1;//下左右端界
		vis[sg[i-4]]=1;
		vis[sg[i-5]]=1;
		for(int l=1;i-l-5>=1;l++)
		{
			int r=i-l-5;
			vis[sg[l]^sg[r]]=1;
		}
		for(int v=0;;v++)
		{
			if(!vis[v])
			{
				sg[i]=v;
				break;
			}
		}
	}
}
int main()
{
	getsg();
	while(~scanf("%d",&n))
	{
		puts(sg[n]?"1":"2");
	}
	return 0;
}
