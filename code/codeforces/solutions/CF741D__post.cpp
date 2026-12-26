#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
typedef long long ll;
typedef double db;
#define fi first
#define se second
#define pb push_back
#define vi vector<int>
#define SZ(x) (int)(x.size())
#define sci(x) scanf("%d",&(x))
#define all(v) (v).begin(),(v).end()
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
ll modpow(ll x,ll n,ll mod){ll res=1;for(;n;n>>=1,x=x*x%mod)if(n&1)res=res*x%mod;return res;}
const db eps=1e-8,PI=acos(-1.0);
const int N=5e5+10,M=(1<<22)+5,INF=0x3f3f3f3f,mod=1e9+7;//998244353
vector<P>E[N];
int n,f;
char s[5];
ll ans[N],dis[N],d[N],now[M];//now i:表示子树里链异或值为i的最大深度为nowi
int sz[N];
int st[N],ed[N],dfn[N],tot;
void dfs(int u,int fa){
    sz[u]=1;
    st[u]=++tot;
    dfn[tot]=u;
    for(P x:E[u]){
        int v=x.fi,w=x.se;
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
        int v=x.fi,w=x.se;
        if(v!=fa&&sz[v]>mx)
            mx=sz[v],son=v;
    }
    for(P x:E[u]){
        int v=x.fi,w=x.se;
        if(v!=fa&&v!=son){
            dfs(v,u,0);
            ans[u]=max(ans[u],ans[v]);//1.来自轻儿子
        }
    }
    if(son!=-1){
        dfs(son,u,1);
        ans[u]=max(ans[u],ans[son]);//1.来自重儿子
    }
    for(P x:E[u]){
        int v=x.fi,w=x.se;
        if(v!=fa&&v!=son){
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i];
                if(now[dis[x]]){
                    ans[u]=max(ans[u],now[dis[x]]+d[x]-2*d[u]);//2.把轻儿子往u所在重儿子子树上挂 统计异或为0的答案
                }
                for(int k=0;k<22;++k){
                    if(now[dis[x]^(1<<k)]){
                        ans[u]=max(ans[u],now[dis[x]^(1<<k)]+d[x]-2*d[u]);//2.把轻儿子往u所在重儿子子树上挂 统计二进制仅一位的答案
                    }
                }
            }
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i];
                now[dis[x]]=max(now[dis[x]],d[x]);
            }
        }
    }
    if(now[dis[u]]){//3.以根为一端的一条链 异或为0 异或二进制仅一位
        ans[u]=max(ans[u],now[dis[u]]-d[u]);
    }
    for(int k=0;k<22;++k){
        if(now[dis[u]^(1<<k)]){
            ans[u]=max(ans[u],now[dis[u]^(1<<k)]-d[u]);
        }
    }
    now[dis[u]]=max(now[dis[u]],d[u]);
    if(keep==0){
        for(int i=st[u];i<=ed[u];i++){
            int x=dfn[i];
            now[dis[x]]=0;
        }
    }
}
int main(){
    scanf("%d",&n);
    for(int i=2;i<=n;++i){
        scanf("%d%s",&f,s);
        int w=1<<(s[0]-'a');
        E[f].pb(P(i,w));//E[i].pb(P(fa,w));
    }
    dfs(1,-1);
    dfs(1,-1,0);
    for(int i=1;i<=n;++i)
    printf("%lld%c",ans[i]," \n"[i==n]);
    return 0;
}
