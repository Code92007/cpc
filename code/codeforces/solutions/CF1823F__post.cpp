#include<iostream>
#include<vector>
using namespace std;
const int N=2e5+10,mod=998244353;
int n,s,t,u,v;
int dp[N]; // dp[i]:i点经过次数的期望
vector<int>e[N];
bool vis[N],has[N];
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n>>=1,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int inv(int x){
    return modpow(x,mod-2,mod);
}
int d(int x){
    return (int)(e[x].size());
}
void dfs(int u){
    vis[u]=1;
    for(auto &v:e[u]){
        if(vis[v])continue;
        dfs(v);
        if(!has[v])continue;
        dp[u]=1ll*((v==t?0:1ll*dp[v]*inv(d(v)))+1)%mod*d(u)%mod;// dp[u]/d[u]=(dp[v]/d[v])+1，其中从t再走出来的可能性是0
        has[u]=1;
    }
    if(u==t){
        dp[u]=1;
        has[u]=1;
    }
}
void dfs2(int u){
    vis[u]=1;
    for(auto &v:e[u]){
        if(vis[v])continue;
        if(has[u] && u!=t && !has[v]){
            dp[v]=1ll*(1ll*dp[u]*inv(d(u))%mod)*d(v)%mod;// dp[u]/d[u]=dp[v]/d[v]，其中从t再走出来的可能性是0
            has[v]=1;
        }
        dfs2(v);
    }
}
int main(){
    scanf("%d%d%d",&n,&s,&t);
    for(int i=1;i<n;++i){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(s);
    for(int i=1;i<=n;++i)vis[i]=0;
    dfs2(s);
    for(int i=1;i<=n;++i){
        printf("%d%c",dp[i]," \n"[i==n]);
    }
    return 0;
}
