#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
int n,m,par[maxn];
int x,y,cnt,ans;
struct edge
{
	int u,v,w;
}e[maxn*2];
bool cmp(edge a,edge b)
{
	return a.w>b.w;
}
int find(int x)
{
	return par[x]==x?x:par[x]=find(par[x]);
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		ans=cnt=0;
		for(int i=1;i<=n;++i)
		{
			par[i]=i;
			scanf("%d%d",&x,&y);
		}
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
			ans+=e[i].w;
		}
		sort(e+1,e+m+1,cmp);
		for(int i=1;i<=m;++i)
		{
			x=find(e[i].u),y=find(e[i].v);
			if(x==y)continue;
			ans-=e[i].w;
			cnt++;
			if(x<y)par[y]=x;
			else par[x]=y;
		}
		printf("%d %d\n",m-cnt,ans);
	}
	return 0;
}
