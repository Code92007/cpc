#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e3+5;
int T,n,sg[105];
bool vis[105];
void getsg()
{
	sg[0]=0;sg[1]=1;
	for(int i=2;i<=100;++i)
	{
		memset(vis,0,sizeof(vis));
		for(int j=0;j<=i-1;++j)
		{
			vis[sg[j]]=1;
		}
		for(int k=1;k<=i;++k)
		{
			for(int l=1;l<=i;++l)
			{
				if(k+l>i)break;
				for(int m=1;m<=i;++m)
				{
					if(k+l+m>i)break;
					if(k+l+m==i)vis[sg[k]^sg[l]^sg[m]]=1;
				}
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
	for(int i=0;i<=100;++i)
	{
		printf("sg[%3d]:%3d ",i,sg[i]);
	    if((i+1)%10==0)puts("");
	}
}
int main()
{
	getsg();
	return 0;
}
