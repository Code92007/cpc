#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
const int N=5e5+10;
int t,n,m,u,v,c,id,deg[N];
vector<P>e[N],ans;
vector<int>f[N];
bool vis[N],used[N];
void dfs(int u){
    vis[u]=1;
    for(auto &v:f[u]){
        if(vis[v])continue;
        dfs(v);
        if(deg[v]&1){
            deg[v]++;
            deg[u]++;
            e[u].pb(P(v,++id));
            e[v].pb(P(u,id));
        }
    }
}
void dfs2(int u){
    while(!e[u].empty()){
        auto [v,id]=e[u].back();
        e[u].pop_back();
        if(used[id])continue;
        used[id]=1;
        dfs2(v);
        ans.pb(P(u,v));
    }
}
bool sol(){
    int rt;
    rep(i,1,n){
        if(!vis[i]){
            dfs(i);
            if(deg[i]&1)return 0;
        }
        if(deg[i])rt=i;
    }
    //printf("rt:%d\n",rt);
    dfs2(rt);
    puts("YES");
    pte(SZ(ans));
    printf("%d",rt);
    for(auto &x:ans){
        rt^=x.fi^x.se;
        printf(" %d",rt);
    }
    puts("");
    return 1;
}
void init(){
    id=0;
    rep(i,1,n){
        e[i].clear();
        f[i].clear();
        vis[i]=0;
        deg[i]=0;
    }
}
int main(){
    sci(t);
    while(t--){
        sci(n),sci(m);
        ans.clear();
        init();
        rep(i,1,m){
            used[i]=0;
            sci(u),sci(v),sci(c);
            if(c==1){
                e[u].pb(P(v,++id));
                e[v].pb(P(u,id));
                deg[u]++;
                deg[v]++;
            }
            else{
                f[u].pb(v);
                f[v].pb(u);
            }
        }
        if(!sol())puts("NO");
    }
    return 0;
}
