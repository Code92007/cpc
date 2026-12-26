#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef pair<int,int> P;
#define fi first
#define se second
const int N=1e4+10,K=11;
//只考虑u->v这一步的贡献
int n,s,k,u,v,w;
int dp[N][K];
//dp[i][j]表示在i的子树里(不含i)留下了j个机器人 且遍历完所有的点的最小代价
//dp[i][0]表示留下了0个，即都回到了根i
//显然 如果v的子树里不留机器人 仅用一个机器人去遍历v的子树最优
vector<P>e[N];
void dfs(int u,int fa){
    for(int i=0;i<e[u].size();++i){
        int v=e[u][i].fi,w=e[u][i].se;
        if(v==fa)continue;
        dfs(v,u);
        for(int j=k;j>=0;--j){
            dp[u][j]+=dp[v][0]+2*w;//u->v v->u 只用一个机器人访问v子树 并且回到v节点
            for(int l=1;l<=j;++l){//在v的子树里留下[1,j]个机器人 u->v l个机器人下放
                dp[u][j]=min(dp[u][j],dp[u][j-l]+dp[v][l]+l*w);
            }
        }
    }
}
int main(){
    while(~scanf("%d%d%d",&n,&s,&k)){
        memset(dp,0,sizeof dp);
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
        for(int i=1;i<n;++i){
            scanf("%d%d%d",&u,&v,&w);
            e[u].push_back(P(v,w));
            e[v].push_back(P(u,w));
        }
        dfs(s,-1);
        printf("%d\n",dp[s][k]);
    }
    return 0;
}
