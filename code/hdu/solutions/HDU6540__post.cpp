#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
#define pb push_back
const int N=5e3+10,mod=1e9+7;
int n,m,k,u,v,dep[N];
int dp[N][N],now[N];//dp[i][j]表示以i为根的子树 最远关键点为j的方案数
vector<int>e[N];
bool ok[N];
void dfs(int u,int fa){
    dep[u]=0;
    for(int i=0;i<e[u].size();++i){
        int v=e[u][i];
        if(v==fa)continue;
        dfs(v,u);
        dep[u]=max(dep[u],dep[v]+1);
        for(int p=0;p<=dep[u];++p){
            now[p]=dp[u][p];
        }
        for(int p=0;p<=dep[u] && p<=k;++p){
            for(int q=0;q<=dep[v] && p+q+1<=k;++q){
                (now[max(p,q+1)]+=1ll*dp[u][p]*dp[v][q]%mod)%=mod;//把轻儿子往重儿子树上挂的方案数 取之前的一些子树 必取当前子树
            }
        }
        for(int q=0;q<=dep[v];++q){//此时不取根u 只考虑v子树距离+1的情形 所以最后统计答案时要到[0,dep[1]]里统计
            (now[q+1]+=dp[v][q])%=mod;
        }
        for(int p=0;p<=dep[u];++p){
            dp[u][p]=now[p];
        }
    }
    if(ok[u]){
        dp[u][0]=1;
        for(int p=1;p<=dep[u] && p<=k;++p){
            dp[u][p]=(dp[u][p]+dp[u][p])%mod;//原来都是不取根的方案 现在加上距离k以内的 取根的方案
        }
    }
    for(int p=0;p<=dep[u];++p){

    }
}
int main(){
    while(~scanf("%d%d%d",&n,&m,&k)){
        memset(dp,0,sizeof dp);
        memset(now,0,sizeof now);
        for(int i=1;i<=n;++i){
            ok[i]=0;
            e[i].clear();
        }
        for(int i=1;i<n;++i){
            scanf("%d%d",&u,&v);
            e[u].pb(v);e[v].pb(u);
        }
        for(int i=1;i<=m;++i){
            scanf("%d",&v);
            ok[v]=1;
        }
        dfs(1,-1);
        int ans=0;
        for(int i=0;i<=dep[1];++i){
            ans=(ans+dp[1][i])%mod;
        }
        printf("%d\n",ans);
    }
    return 0;
}
