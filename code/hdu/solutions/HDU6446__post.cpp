#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
//2*(n-1)!*M*(n-M)*v
const int mod=1e9+7;
const int maxn=1e5+10;
const int maxm=2e5+10;
struct edge
{
	int v,nex;
	ll w;
}e[maxm];
int n,head[maxn],cnt,siz[maxn];
ll ans,f[maxn];
void dfs(int u,int fa)
{
	siz[u]++;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].v;
		ll w=e[i].w;
		if(v!=fa)
		{
			dfs(v,u);
			ans+=w*siz[v]*(n-siz[v])%mod;
			if(ans>=mod)ans%=mod;
			siz[u]+=siz[v];
		}
		//贡献:顺序2*全排列相邻(n-1)!*一边点M*另一边点(n-M)*权值v
	}
}
void init()
{
	memset(head,-1,sizeof head);
	memset(siz,0,sizeof siz);
	cnt=ans=0;
}
void add(int u,int v,ll w)
{
	e[cnt].v=v;
	e[cnt].w=w;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
int main()
{
	f[0]=f[1]=1;
	for(int i=2;i<maxn;++i)
	{
		f[i]=f[i-1]*i;
		if(f[i]>=mod)f[i]%=mod;
	}
	while(~scanf("%d",&n))
	{
		init();
		for(int i=1;i<=n-1;++i)
		{
			int u,v;ll w;
			scanf("%d%d%lld",&u,&v,&w);
			add(u,v,w);add(v,u,w);
		}
		dfs(1,-1);
		printf("%lld\n",f[n-1]*ans*2%mod);
	}
	return 0;
}
