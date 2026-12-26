#include<iostream>
#include<cstdio>
#include<unordered_map>
#include<set>
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,ll> P;
#define fi first
#define se second
#define pb push_back
const int N=2e5+10,INF=0x3f3f3f3f,mod=1e9+7;//998244353
int n,x,y,ans;
set<int>now[N];
int a[N],sz[N];
bool ban[N];
vector<int>E[N];
void dfs(int u,int fa,int w){
    bool ban=0;
    now[u].insert(w);
    for(auto &v:E[u]){
        if(v==fa)continue;
        dfs(v,u,w^a[v]);
        if(now[u].size()<now[v].size())now[u].swap(now[v]);
        for(auto &x:now[v]){
            if(now[u].count(x^a[u])){
                ban=1;
                break;
            }
        }
        for(auto &x:now[v]){
            now[u].insert(x);
        }
        now[v].clear();
    }
    if(ban){
        now[u].clear();
        ans++;
    }
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    for(int i=2;i<=n;++i){
        scanf("%d%d",&x,&y);
        E[x].push_back(y);//E[i].pb(P(fa,w));
        E[y].push_back(x);//E[i].pb(P(fa,w));
    }
    dfs(1,0,a[1]);
    printf("%d\n",ans);
    return 0;
}
