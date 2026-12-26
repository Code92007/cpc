#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=1e5,mod=998244353;
int n,u,v,phi[N],a[N],sz[N],all,ans,cnt;
bool vis[N];
vector<int>e[N],fac[N],h[N];
vector<int>now;
struct edge{
	int u,v;
}f[N];
void dfs(int u,int fa){
	all++;
	vis[u]=1;
	sz[u]=1;
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
}
void dfs2(int u,int fa){
	for(auto &v:e[u]){
		if(v==fa)continue;
		cnt=(cnt+1ll*sz[v]*(all-sz[v])%mod)%mod;
		dfs2(v,u);
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
	}
	for(int i=1;i<=M;++i){
		phi[i]=i;
	}
	for(int i=1;i<=M;++i){
		fac[i].push_back(i);
		for(int j=2*i;j<=M;j+=i){
			fac[j].push_back(i);
			phi[j]-=phi[i];
		}
	}
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		f[i]=edge{u,v};
		int g=__gcd(a[u],a[v]);
		//printf("g:%d\n",g);
		for(auto &w:fac[g]){
			//printf("w:%d i:%d\n",w,i);
			h[w].push_back(i);
		}
	}
	for(int i=1;i<=M;++i){
		if(!h[i].size())continue;
		now.clear();
		for(auto &w:h[i]){
			u=f[w].u,v=f[w].v;
			e[u].push_back(v);
			e[v].push_back(u);
			//printf("i:%d u:%d <- -> v:%d\n",i,u,v);
			if(!vis[u]){
				now.push_back(u);
				vis[u]=1;
			}
			if(!vis[v]){
				now.push_back(v);
				vis[v]=1;
			}
		}
		for(auto &v:now)vis[v]=0;
		for(auto &v:now){
			if(!vis[v]){
				all=cnt=0;
				dfs(v,-1);
				dfs2(v,-1);
				cnt=(cnt+1ll*all*(all-1)/2%mod)%mod;
				//printf("i:%d phi:%d all:%d cnt:%d\n",i,phi[i],all,cnt);
				ans=(ans+1ll*phi[i]*cnt%mod)%mod;
			}
		}
		for(auto &v:now){
			e[v].clear();
			vis[v]=0;
		}
	}
	printf("%d\n",ans);
	return 0;
}
