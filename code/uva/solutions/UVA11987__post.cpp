#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
int n,m,op,u,v,par[N],sz[N],id[N],c;
ll sum[N];
void init(int n){
    for(int i=1;i<=n;++i){
        par[i]=sum[i]=id[i]=i;
        sz[i]=1;
    }
    c=n;
}
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void chg(int x){
    int fa=find(id[x]);
    sum[fa]-=x;
    sz[fa]--;
    id[x]=++c;
    par[c]=c;
    sum[c]=x;
    sz[c]=1;
}
void unite(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[y]=x;
    sz[x]+=sz[y];
    sum[x]+=sum[y];
}
int main(){
    while(~scanf("%d%d",&n,&m)){
        init(n);
        for(int i=1;i<=m;++i){
            scanf("%d",&op);
            if(op==1){
                scanf("%d%d",&u,&v);
                unite(id[u],id[v]);
            }
            else if(op==2){
                scanf("%d%d",&u,&v);
                if(find(id[u])==find(id[v])){//不加这个会WA是怎么回事
                    continue;
                }
                chg(u);
                unite(id[u],id[v]);
            }
            else{
                scanf("%d",&u);
                v=find(id[u]);
                printf("%d %lld\n",sz[v],sum[v]);
            }
        }
    }
    return 0;
}
