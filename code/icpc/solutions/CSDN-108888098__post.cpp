#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,ll> P;
#define fi first
#define se second
#define pb push_back
const int N=1e5+10,INF=0x3f3f3f3f,mod=1e9+7;//998244353
vector<P>E[N];
int n,f;
ll w,ans;
unordered_map<ll,ll>now;
ll dis[N],d[N];
int sz[N];
int st[N],ed[N],dfn[N],tot;
void dfs(int u,int fa){
    sz[u]=1;
    st[u]=++tot;
    dfn[tot]=u;
    for(P x:E[u]){
        int v=x.fi;ll w=x.se;
        if(v!=fa){
            dis[v]=dis[u]^w;
            d[v]=d[u]+1;
            dfs(v,u);
            sz[u]+=sz[v];
        }
    }
    ed[u]=tot;
}
void dfs(int u,int fa,bool keep){
    int mx=-1,son=-1;
    for(P x:E[u]){
        int v=x.fi;
        if(v!=fa&&sz[v]>mx)
            mx=sz[v],son=v;
    }
    for(P x:E[u]){
        int v=x.fi;
        if(v!=fa&&v!=son){
            dfs(v,u,0);
        }
    }
    if(son!=-1){
        dfs(son,u,1);
        ans=(ans+1ll*now[dis[u]]*(n-sz[son])%mod)%mod;
    }
    for(P x:E[u]){
        int v=x.fi;ll w=x.se;
        if(v!=fa&&v!=son){
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i];
                if(now.count(dis[x])){
                	ans=(ans+1ll*now[dis[x]]*sz[x]%mod)%mod;
                }
                if(dis[x]==dis[u]){
                	ans=(ans+1ll*(n-sz[v])*sz[x]%mod)%mod;
                }
            }
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i];
                now[dis[x]]+=sz[x];
            }
        }
    }
    now[dis[u]]+=sz[u];
    if(keep==0){
    	now.clear();
    }
}
int main(){
    scanf("%d",&n);
    for(int i=2;i<=n;++i){
        scanf("%d%lld",&f,&w);
        E[f].pb(P(i,w));//E[i].pb(P(fa,w));
    }
    dfs(1,-1);
    dfs(1,-1,0);
    printf("%lld\n",ans);
    return 0;
}
