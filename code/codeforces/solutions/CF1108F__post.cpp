#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=2e5+10;
struct edge{int u,v,w;}e[maxn];
bool operator<(edge a,edge b)
{
	return a.w<b.w;
}
int n,m,par[maxn],ans;
int find(int x)
{
	return par[x]==x?x:par[x]=find(par[x]);
}
int main()
{
	for(int i=1;i<maxn;++i)par[i]=i;
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;++i)
	scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
	sort(e,e+m);
	for(int i=0;i<m;)
	{
	int j=i;
	while(j+1<m&&e[j+1].w==e[i].w)j++;
	int tmp=0;
	for(int k=i;k<=j;++k)
	if(find(e[k].u)!=find(e[k].v))tmp++;
	for(int k=i;k<=j;++k)
	{
		int uu=find(e[k].u),vv=find(e[k].v);
		if(uu!=vv)
		{
			if(uu>vv)par[uu]=vv;
			else par[vv]=uu;
			tmp--;
		}
	}
	ans+=tmp;
	i=j+1;
    }
    printf("%d\n",ans);
    return 0;
}
