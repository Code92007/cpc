#include<bits/stdc++.h>
using namespace std;
const int maxn=3e5+10;
const int lg=20;
int go[maxn][lg],last[maxn][lg];
int n,q,a[maxn];
int b[lg],cnt;
int x,y;
bool ok()
{
	for(int k=19;k>=0;--k)
	{
		if(!(a[y]>>k&1))continue;
		if(go[x][k]<=y)return 1;
	}
	return 0;
}
int main()
{
	scanf("%d%d",&n,&q);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	for(int i=n+1;i>=1;--i)//go[last[i][b[j]]][k]会用到go[n+1][k]
	{
		for(int k=19;k>=0;--k)
	    go[i][k]=last[i][k]=n+1;
	}
	for(int i=n;i>=1;--i)
	{
		for(int k=19;k>=0;--k)
		{
			if(a[i]>>k&1)last[i-1][k]=i;//对于上一个位置来说,最小一定是本位置
			else last[i-1][k]=last[i][k];
			//printf("last[%d][%d]:%d\n",i-1,k,last[i-1][k]);
	    }
	}
	for(int i=n;i>=1;--i)
	{
		cnt=0;
		for(int k=19;k>=0;--k)
		{
			if(a[i]>>k&1)
		 	{
			  go[i][k]=i;
		 	  b[cnt++]=k;
	   		}
		}
	    for(int k=19;k>=0;--k)
	    {
	    	if(a[i]>>k&1)continue;
	    	for(int j=0;j<cnt;++j)
	    	go[i][k]=min(go[i][k],go[last[i][b[j]]][k]);
	    }
	}
	while(q--)
	{
		scanf("%d%d",&x,&y);
		puts(ok()?"Shi":"Fou");
	}
	return 0;
}
