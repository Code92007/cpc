#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
bool vis[2005];
char s[505][2005];
int main()
{
	int t;
	scanf("%d",&t);
	for(int k=1;k<=t;++k)
	{
		memset(vis,0,sizeof(vis));
		int n,ans=-1;
		scanf("%d",&n);
		for(int i=0;i<n;++i)
		{
			scanf("%s",s[i]);
		}
		for(int i=1;i<n;++i)
		{
			for(int j=i-1;j>=0;--j)//暴力从前面串里找
			{
				if(vis[j])continue;//ans更新后，遇到了没有价值的前串
				else if(strstr(s[i],s[j])==0)ans=i+1;//i找到一个不匹配的j，答案+1
				else vis[j]=1; //这说明前串被后串匹配了，前串没有价值了
			}
		}
		printf("Case #%d: %d\n",k,ans);
	}
	return 0;
}
