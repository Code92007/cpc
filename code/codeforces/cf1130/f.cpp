#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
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
const int N=5e5+10;
int t,n,u,v,dn[N],up[N],cnt[N],fa[N],ord[N],tot;
vector<int>e[N];
void sol(){
    rep(i,1,n){
        e[i].clear();
        dn[i]=up[i]=cnt[i]=fa[i]=0;
    }
    rep(i,1,n-1){
        sci(u),sci(v);
        e[u].pb(v);
        e[v].pb(u);
    }
    tot=1;
    ord[1]=1;
    rep(i,1,tot){
        int u=ord[i];
        for(int v:e[u]){
            if(v==fa[u])continue;
            fa[v]=u;
            ord[++tot]=v;
        }
    }
    per(i,tot,1){
        int u=ord[i];
        for(int v:e[u]){
            if(v==fa[u])continue;
            cnt[u]+=dn[v];
        }
        //f(u,fa[u])是否必败，当前在u，上一步在fa[u]
        dn[u]=SZ(e[u])%2==0 && !cnt[u];
    }
    rep(i,1,tot){
        int u=ord[i];
        cnt[u]+=up[u];
        for(int v:e[u]){
            if(v==fa[u])continue;
            //f(u,v)是否必败，当前在u，上一步在v，对于u来说除去v这个方向的全必败就必败
            up[v]=SZ(e[u])%2==0 && cnt[u]==dn[v];
        }
    }
    vector<int>ans;
    rep(i,1,n){
        if(SZ(e[i])%2==0 && !cnt[i]){
            ans.pb(i);
        }
    }
    int sz=SZ(ans);
    if(!sz){
        puts("Alice");
        return;
    }
    puts("Bob");
    pte(sz);
    rep(i,0,sz-1){
        printf("%d%c",ans[i]," \n"[i==sz-1]);
    }
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        sol();
    }
    return 0;
}