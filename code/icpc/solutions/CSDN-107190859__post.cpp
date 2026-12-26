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
const int N=1e5+10,INF=0x3f3f3f3f,mod=1e9+7;//998244353

vector<int>E[N];
ll res;

int rt[N],ls[N*200],rs[N*200],num[N*200],c;
void upd(int &p,int l,int r,int x,int v){
    if(!p)p=++c;
    num[p]+=v;
    if(l==r){
        return;
    }
    int mid=(l+r)/2;
    if(x<=mid)upd(ls[p],l,mid,x,v);
    else upd(rs[p],mid+1,r,x,v);
}
int ask(int p,int l,int r,int ql,int qr){
    if(!p)return 0;//注意 树可能没有这个区间对应的点
    if(ql>qr)return 0;
    if(ql<=l && r<=qr){
        return num[p];
    }
    int ans=0,mid=(l+r)/2;
    if(ql<=mid)ans+=ask(ls[p],l,mid,ql,qr);
    if(qr>mid)ans+=ask(rs[p],mid+1,r,ql,qr);
    return ans;
}

int n,k,w[N],f;
int d[N];
int sz[N];
int st[N],ed[N],dfn[N],tot;
void dfs(int u,int fa){
    sz[u]=1;
    st[u]=++tot;
    dfn[tot]=u;
    for(int v:E[u]){
        if(v!=fa){
            d[v]=d[u]+1;
            dfs(v,u);
            sz[u]+=sz[v];
        }
    }
    ed[u]=tot;
}
void dfs(int u,int fa,bool keep){
    int mx=-1,son=-1;
    for(int v:E[u]){
        if(v!=fa&&sz[v]>mx)
            mx=sz[v],son=v;
    }
    for(int v:E[u]){
        if(v!=fa&&v!=son){
            dfs(v,u,0);
        }
    }
    if(son!=-1){
        dfs(son,u,1);
    }
    for(int v:E[u]){
        if(v!=fa&&v!=son){
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i],oth=2*w[u]-w[x];
                if(oth>=0 && oth<=n){
                    res+=ask(rt[oth],0,n,0,min(n,2*d[u]+k-d[x]));
                }
            }
            for(int i=st[v];i<=ed[v];i++){
                int x=dfn[i];
                upd(rt[w[x]],0,n,d[x],1);
            }
        }
    }
    upd(rt[w[u]],0,n,d[u],1);
    if(keep==0){
        for(int i=st[u];i<=ed[u];i++){
            int x=dfn[i];
            upd(rt[w[x]],0,n,d[x],-1);
        }
    }
}
int main(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;++i){
        scanf("%d",&w[i]);
    }
    for(int i=2;i<=n;++i){
        scanf("%d",&f);
        E[f].pb(i);//E[v].pb(u);
    }
    dfs(1,-1);
    dfs(1,-1,0);
    printf("%lld\n",2ll*res);
    return 0;
}
