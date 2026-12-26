#include<set>
#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<cmath>
using namespace std;
#define pb push_back
typedef long long ll;
const int N=1e5+10;
set<ll>q;
vector<int>e[N];
bool vis[N];
int n,m,u,v,sz,deg[N],vi[N];
ll ans;
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		for(int i=1;i<=n;++i)
		e[i].clear(),deg[i]=vis[i]=vi[i]=0;
		q.clear();
		ans=0;
		sz=sqrt(m+0.5);
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d",&u,&v);
			e[u].pb(v);e[v].pb(u);
			deg[u]++;deg[v]++;
			q.insert(v+1ll*u*n);
			q.insert(u+1ll*v*n);
		}
		for(int u=1;u<=n;++u)
		{
			vis[u]=1;
			for(auto v:e[u])
			vi[v]=u;
			for(auto v:e[u])//对于每对(u,v)的边 统计位于多少个三元环内
			{
				if(vis[v])continue;
				int cnt=0;
				if(deg[v]<=sz)
				{
					for(auto vv:e[v])
					if(vi[vv]==u)cnt++;
				}
				else
				{
					for(auto vv:e[u])
					if(q.find(vv+1ll*n*v)!=q.end())cnt++;
				}
				ans+=1ll*cnt*(cnt-1)/2;
			}

		}
		printf("%lld\n",ans);
	}
	return 0;
}
