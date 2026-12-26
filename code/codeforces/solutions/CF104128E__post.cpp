#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
typedef long long ll;
const int N=1e6+10,M=20;
int t,son[N],len[N],dep[N];//长儿子
int n,k,u,v,a[N],b[N];
int l[N],r[N],dfn;//长链的dfs序区间段
int dp[N],ans[N],f[N][M],lg[N];
vector<int>e[N];
void dfs1(int u,int fa){
    dep[u]=dep[fa]+1;
    //dp[u]=b[dep[u]];
    for(int v:e[u]){
        if(v==fa)continue;
        dfs1(v,u);
        if(!son[u] || len[son[u]]<len[v]){
            son[u]=v;
        }
    }
    len[u]=len[son[u]]+1;
}
int ask(int l,int r){
    int x=lg[r-l+1];
    return min(f[l][x],f[r-(1<<x)+1][x]);
}
void dfs2(int u,int fa){
    l[u]=++dfn;
    r[u]=l[u]+len[u]-1;
    if(son[u]){
        dfs2(son[u],u);
    }
    //printf("u:%d dep:%d\n",u,dep[u]);
    dp[l[u]]=ask(0,dep[u]);
    //dp[u]=b[dep[u]];
    for(int v:e[u]){
        if(v==fa || v==son[u])continue;
        dfs2(v,u);
        //答案来自短儿子
        for(int j=l[v],k=1;j<=r[v];++j,++k){
            int x=l[u]+k;
            // printf("u:%d v:%d x:%d j:%d dpx:%d dpj:%d\n",u,v,x,j,dp[x],dp[j]);
            //printf("x:%d k:%d j:%d k+depu:%d ask:%d\n",x,k,j,k+dep[u],ask(k,k+dep[u]));
            dp[x]+=dp[j];
            dp[x]=min(dp[x],ask(k,k+dep[u]));
        }
    }
    // printf("u:%d lu:%d ru:%d\n",u,l[u],r[u]);
    // rep(i,l[u],r[u]){
    //     printf("i:%d dp:%d\n",i,dp[i]);
    // }
}
int main(){
    rep(i,2,N-5)lg[i]=lg[i>>1]+1;
    dep[0]=-1;
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        for(int i=0;i<n;++i){
            scanf("%d",&a[i]);
            //if(i==0)b[i]=a[i];
            //else b[i]=min(b[i-1],a[i]);
            f[i][0]=a[i];
        }
        for(int j=1;(1<<j)<=n;++j){
            for(int i=0;i<n;++i){
                f[i][j]=min(f[i][j-1],f[i+(1<<(j-1))][j-1]);
            }
        }
        for(int i=2;i<=n;++i){
            scanf("%d%d",&u,&v);
            e[u].pb(v);e[v].pb(u);
        }
        dfs1(1,0);
        dfs2(1,0);
        ll ans=0;
        for(int i=l[1];i<=r[1];++i){
            ans+=dp[i];
        }
        printf("%lld\n",ans);
        for(int i=1;i<=n;++i){
            son[i]=len[i]=dep[i]=0;
            e[i].clear();
        }
        dfn=0;
    }
    return 0;
}
