#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e5+10;
int n,q,u,par,fa[N],ans[N],sz[N],f[N];
vector<int>e[N];
void dfs(int u){
    ans[u]=u;sz[u]=1;
    int mx=0,pos=-1;
    for(int v:e[u]){
        fa[v]=u;
        dfs(v);
        sz[u]+=sz[v];
        if(sz[v]>mx){
            mx=sz[v];
            pos=v;
        }
    }
    f[u]=mx;
    if(f[u]*2>sz[u]){
        int now=ans[pos];
        while(now!=u && max(sz[u]-sz[now],f[now])>max(sz[u]-sz[fa[now]],f[fa[now]])){
            now=fa[now];
        }
        ans[u]=now;
    }
}
int main(){
    scanf("%d%d",&n,&q);
    for(int i=2;i<=n;++i){
        scanf("%d",&par);
        e[par].push_back(i);
    }
    dfs(1);
    while(q--){
        scanf("%d",&u);
        printf("%d\n",ans[u]);
    }
    return 0;
}
