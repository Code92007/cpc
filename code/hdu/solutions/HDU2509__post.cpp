#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
int sg[105],n;
bool vis[105];
bool ok;
int ans;
void getsg()
{
	sg[0]=0;sg[1]=1;
	for(int i=2;i<=100;++i)
	{
		memset(vis,0,sizeof(vis));
		for(int j=0;j<i;++j)
		vis[sg[j]]=1;
		for(int l=1;l<=i-2;++l)//枚举左半边个数
		{
			//i-l-len是右半边个数
			for(int len=1;i-l-len>=1;++len)
			{
				vis[sg[l]^sg[i-l-len]]=1;
			}
		}
		for(int v=0;;++v)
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
		ans=ok=0;
		for(int i=0;i<n;++i)
		{
			int v;
			scanf("%d",&v);
			ans^=sg[v];
			if(sg[v]>1)ok=1;
		}
		if((!ans&&!ok)||(ans&&ok))puts("Yes");
		else puts("No");
	}
	return 0;
}
