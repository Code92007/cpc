#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
#define pb push_back
int n,b,u,v;
int dfn[N],c;
int cnt,rt[N],bel[N];
vector<int>e[N];
void dfs(int u,int fa){
    int now=c;
    for(int i=0;i<e[u].size();++i){
        int v=e[u][i];
        if(v==fa)continue;
        dfs(v,u);
        //若干个v子树的大小的和
        if(c-now>=b){
            rt[++cnt]=u;
            for(;c>now;--c){
                bel[dfn[c]]=cnt;
            }
        }
    }
    dfn[++c]=u;//后序
}
int main(){
    scanf("%d%d",&n,&b);
    for(int i=2;i<=n;++i){
        scanf("%d%d",&u,&v);
        e[u].pb(v);e[v].pb(u);
    }
    dfs(1,-1);
    if(!cnt)rt[++cnt]=1;//如果1还没有当省会 就开一个
    for(;c;--c){//把根节点1及最后的点都放入1最后的一个省会的集合里
        bel[dfn[c]]=cnt;
    }
    printf("%d\n",cnt);
    for(int i=1;i<=n;++i){
        printf("%d%c",bel[i]," \n"[i==n]);
    }
    for(int i=1;i<=cnt;++i){
        printf("%d%c",rt[i]," \n"[i==cnt]);
    }
    return 0;
}
