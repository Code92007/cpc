#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef pair<int,int> P;
#define fi first
#define se second
const int N=505,INF=0x3f3f3f3f;
vector<P>e[N];
int deg[N],sz[N];
//f[i][j]:i的子树回到i的代价
int n,q,rt,x,ca,u,v,w;
int f[N][N],g[N][N];
void dfs(int u){
    f[u][1]=g[u][1]=0;
    sz[u]=1;
    int len=e[u].size();
    for(int i=0;i<len;++i){
        int v=e[u][i].fi,w=e[u][i].se;
        dfs(v);
        sz[u]+=sz[v];
        for(int j=sz[u];j>=2;--j){
            for(int k=1;k<=sz[v];++k){
                if(j-k<0)break;
                g[u][j]=min(g[u][j],f[u][j-k]+w+g[v][k]);
                g[u][j]=min(g[u][j],g[u][j-k]+w+f[v][k]+w);
            }
        }
        for(int j=sz[u];j>=2;--j){
            for(int k=1;k<=sz[v];++k){
                if(j-k<0)break;
                f[u][j]=min(f[u][j],f[u][j-k]+w+f[v][k]+w);
            }
        }
    }
}
int main(){
    while(~scanf("%d",&n) && n){
        memset(f,INF,sizeof f);
        memset(g,INF,sizeof g);
        for(int i=0;i<n;++i){
            deg[i]=sz[i]=0;
            e[i].clear();
        }
        for(int i=1;i<n;++i){
            scanf("%d%d%d",&u,&v,&w);
            e[v].push_back(P(u,w));
            deg[u]++;
        }
        for(int i=0;i<n;++i){
            if(!deg[i]){
                rt=i;
                break;
            }
        }
        dfs(rt);
        scanf("%d",&q);
        printf("Case %d:\n",++ca);
        while(q--){
            scanf("%d",&x);
            for(int i=n;i;--i){
                if(g[rt][i]<=x){
                    //printf("v:%d\n",g[rt][i]);
                    printf("%d\n",i);
                    break;
                }
            }
        }
    }
    return 0;
}
