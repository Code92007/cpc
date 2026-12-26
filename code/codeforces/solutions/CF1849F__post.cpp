#include<bits/stdc++.h>
//#include<iostream>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair<int,ll> P;
const int N=2e5+10,M=30*N;
int n,u,v,w,a[N],tr[M][2],id[M],c;
char ans[N];
vector<int>e[N];
bool vis[N];
void dfs(int u,int w){
    ans[u]=w+'0';
    vis[u]=1;
    for(auto &v:e[u]){
        if(vis[v])continue;
        dfs(v,w^1);
    }
}
void ins(int v,int y){
    int rt=0;
    for(int j=29;j>=0;--j){
        int x=v>>j&1;
        if(!tr[rt][x]){
            tr[rt][x]=++c;
            tr[c][0]=tr[c][1]=id[c]=0;
        }
        rt=tr[rt][x];
    }
    id[rt]=y;
}
P unite(int x,int y,int d){
    if(d==0){
        return P(a[id[x]]^a[id[y]],1ll*id[x]*N+id[y]);
    }
    P res=P(1<<30,0);
    bool zero=0;
    for(int i=0;i<2;++i){
        if(tr[x][i] && tr[y][i]){
            res=min(res,unite(tr[x][i],tr[y][i],d-1));
            zero=1;
        }
    }
    if(!zero){
        if(tr[x][0] && tr[y][1]){
            res=min(res,unite(tr[x][0],tr[y][1],d-1));
        }
        else if(tr[x][1] && tr[y][0]){
            res=min(res,unite(tr[x][1],tr[y][0],d-1));
        }
    }
    return res;
}
void cal(int u,int d){
    int ls=tr[u][0],rs=tr[u][1];
    if(ls)cal(ls,d-1);
    if(rs)cal(rs,d-1);
    if(ls && rs){
        P x=unite(ls,rs,d-1);
        int y=x.se/N,z=x.se%N;
        e[y].pb(z);
        e[z].pb(y);
    }
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        ins(a[i],i);
    }
    for(int i=1;i<=n;++i){
        ins(a[i],i);
    }
    cal(0,30);
    for(int i=1;i<=n;++i){
        if(!vis[i])dfs(i,1);
    }
    ans[n+1]='\0';
    printf("%s\n",ans+1);
    return 0;
}
