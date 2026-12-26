#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=1e3+5;
const int INF=0x3f3f3f3f;
int n,m,par[maxn],ans;
struct edge
{
   int from,to,w;
}e[maxn];
bool operator<(edge a,edge b)
{
   	return a.w<b.w;
}
int find(int x)
{
	return par[x]==x?x:par[x]=find(par[x]);
}
void unite(int x,int y)
{
	x=find(x),y=find(y);
	if(x==y)return;
	if(x<y)par[y]=x;
	else par[x]=y;
}

int main()
{
	while(~scanf("%d%d",&n,&m))
	{
	ans=INF;
	for(int i=0;i<m;++i)
	{
		scanf("%d%d%d",&e[i].from,&e[i].to,&e[i].w);
	}
	sort(e,e+m);
	for(int i=0;i<m;++i)
	{
		int tmp=INF;
		for(int j=1;j<=n;++j)par[j]=j;
		for(int j=i;j<m;++j)
		{
			int u=e[j].from,v=e[j].to;
			if(find(u)==find(v))continue;
			else unite(u,v);
			if(find(1)==find(n))
			{
			 tmp=e[j].w-e[i].w;
			 break;
		    }
		}
		ans=min(ans,tmp);
	}
	printf("%d\n",ans);
    }
	return 0;
}
