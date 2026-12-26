#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair<int,int> P;
const int N=1e5+10,M=30*N;
int n,u,v,w,a[N],tr[M][2],id[M],c;
vector<P>e[N];
ll ans;
void dfs(int u,int fa){
    for(P x:e[u]){
        int v=x.fi,w=x.se;
        if(v==fa)continue;
        a[v]=a[u]^w;
        dfs(v,u);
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
int unite(int x,int y,int d){
    if(d==0){
        return a[id[x]]^a[id[y]];
    }
    int res=1<<30;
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
    if(ls && rs)ans+=unite(ls,rs,d-1);
}
int main(){
    scanf("%d",&n);
    for(int i=2;i<=n;++i){
        scanf("%d%d%d",&u,&v,&w);
        u++;v++;
        e[u].push_back(P(v,w));
        e[v].push_back(P(u,w));
    }
    dfs(1,-1);
    for(int i=1;i<=n;++i){
        ins(a[i],i);
    }
    cal(0,30);
    printf("%lld\n",ans);
    return 0;
}
