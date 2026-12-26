#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
#define pb push_back
#define fi first
#define se second
#define sci(a) scanf("%d",&(a))
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
typedef pair<int,int> P;
struct edge{
    int u,v,w,id;
    bool operator<(const edge &x){
        return w<x.w;
    }
}f[N];
int n,m,u,v,x,y,w,par[N],ans[N];
int low[N],dfn[N],tot;
vector<P>e[N];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void add(int x,int y,int id){
    e[x].pb(P(y,id));
    e[y].pb(P(x,id));
}
void unite(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[y]=x;
}
void dfs(int u,int in){//含重边的求桥法 必记录上一条边的边号 不能反向边回去
    low[u]=dfn[u]=++tot;
    for(P x:e[u]){
        int v=x.fi,id=x.se;
        if(!dfn[v]){
            dfs(v,id);
            low[u]=min(low[u],low[v]);
            if(low[v]>dfn[u]){
                ans[f[id].id]=2;//桥边 必在
            }
        }
        else if(id!=in)//不是反向边
        low[u]=min(low[u],dfn[v]);
    }
}
int main(){
    sci(n),sci(m);
    rep(i,1,n){
        par[i]=i;
    }
    rep(i,1,m){
        sci(u),sci(v),sci(w);
        f[i]=edge{u,v,w,i};
    }
    sort(f+1,f+m+1);
    rep(i,1,m){
        w=f[i].w;
        int j=i;
        while(j+1<=m && f[j+1].w==f[i].w)j++;
        now.clear();
        ver.clear();
        rep(k,i,j){
            //printf("k:%d\n",k);
            u=find(f[k].u),v=find(f[k].v);
            if(u==v){
                ans[f[k].id]=-1;//必不在最小生成树中
                continue;
            }
            else{
                ans[f[k].id]=1;//可能在
                if(!e[u].empty())e[u].clear(),dfn[u]=0;
                if(!e[v].empty())e[v].clear(),dfn[v]=0;
            }
        }
        rep(k,i,j){//对不在同一分量的rt建边
            u=find(f[k].u),v=find(f[k].v);
            if(u==v){
                continue;
            }
            add(u,v,k);
            add(v,u,k);
        }
        tot=0;
        rep(k,i,j){//若u-v之间无边说明在同一分量 否则只dfs(u)求桥即可
            u=find(f[k].u);
            if(!dfn[u]){
                dfs(u,0);
            }
        }
        rep(k,i,j){//正常建MST
            u=find(f[k].u),v=find(f[k].v);
            unite(u,v);
        }
        i=j;
    }
    rep(i,1,m){
        if(ans[i]==2)puts("any");
        else if(ans[i]==-1)puts("none");
        else puts("at least one");
    }
    return 0;
}
