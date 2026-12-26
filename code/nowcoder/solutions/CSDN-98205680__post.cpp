#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <map>
const int N=5e3+5;
using namespace std;
map<int,int>mp;
int head[N],cnt;
int tot,n,m,cx[N],cy[N];
int a[N],b[N],v;
bool vis[N];
struct edge{int to,nex,w;}e[N*N];
void init()
{
	cnt=0;
	memset(head,-1,sizeof head);
}
void add(int u,int v)
{
	e[cnt].to=v;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
bool dfs(int u)
{
	vis[u]=1;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(cy[v-n]==-1||dfs(cy[v-n]))
			{
				cx[u]=v-n;
				cy[v-n]=u;
				return 1;
			}
		}
	}
	return 0;
}
int hungary()
{
	int res=0;
	memset(vis,0,sizeof vis);
	memset(cx,-1,sizeof cx);
	memset(cy,-1,sizeof cy);
	for(int u=1;u<=n;++u)
	{
		memset(vis,0,sizeof vis);
		res+=dfs(u);
	}
	return res;
}
void MaxIndependentSet()
{
	memset(vis,0,sizeof vis);
	for(int i=1;i<=n;++i)
	if(cx[i]==-1)dfs(i);
	for(int i=1;i<=n;++i)
	if(vis[i])printf("%d ",a[i]);
	for(int i=n+1;i<=n+m;++i)
	if(!vis[i])printf("%d ",b[i-n]);
	puts("");
}
int main()
{
    init();
    scanf("%d",&tot);
    for(int i=1;i<=tot;++i)
    {
    	scanf("%d",&v);
    	int num=0,tmp=v;
    	for(;tmp;tmp>>=1)
		if(tmp&1)num++;
    	if(num&1)a[++n]=v;
    	else b[++m]=v;
    }
    for(int i=1;i<=m;++i)
	mp[b[i]]=n+i;//b[i]的实际点为n+i
	for(int i=1;i<=n;++i)
	{
		for(int j=0;j<32;++j)
		{
			if(mp.count(a[i]^(1<<j)))
			{
				add(i,mp[a[i]^(1<<j)]);
				//printf("%d->%d\n",a[i],a[i]^(1<<j));
			}
		}
	}
	printf("%d\n",n+m-hungary());
	MaxIndependentSet();
	return 0;
}
