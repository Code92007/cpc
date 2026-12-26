#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2e5+10;
int t,n,m,a[M],b[M];
vector<int> g[4*N],rg[4*N];
int cnt,ord[4*N],bel[4*N];
bool vis[4*N];

int x(int i){
    return 4*(i-1);
}

int pre(int i){
    return 4*(i-1)+2;
}

void add(int u,int v){
    g[u].push_back(v);
    rg[v].push_back(u);
}

void imply(int u,int v){
    add(u,v);
    add(v^1,u^1);
}

void dfs1(int u){
    vis[u]=true;
    for(int v:g[u]){
        if(!vis[v])dfs1(v);
    }
    ord[++cnt]=u;
}

void dfs2(int u,int id){
    bel[u]=id;
    for(int v:rg[u]){
        if(!bel[v])dfs2(v,id);
    }
}

bool sat(){
    cnt=0;
    for(int i=0;i<4*n;++i){
        if(!vis[i])dfs1(i);
    }
    for(int i=cnt;i;--i){
        int u=ord[i];
        if(!bel[u])dfs2(u,i);
    }
    for(int i=0;i<4*n;i+=2){
        if(bel[i]==bel[i^1])return false;
    }
    return true;
}

bool check(int d){
    for(int i=0;i<4*n;++i){
        g[i].clear();
        rg[i].clear();
        vis[i]=false;
        bel[i]=0;
    }
    for(int i=1;i<=m;++i){
        imply(x(a[i])^1,x(b[i]));
    }
    for(int l=1;l<=n;l+=d){
        int r=min(n,l+d-1);
        for(int i=l;i<=r;++i){
            imply(x(i),pre(i));
            if(i==l)continue;
            imply(pre(i-1),pre(i));
            // 同块中排在 i 前面的点
            imply(x(i),pre(i-1)^1);
            // 下一块中与 i 的距离不足 d 的点
            if(r<n)imply(x(i),pre(min(n,i+d-1))^1);
        }
    }
    return sat();
}

void sol(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;++i){
        scanf("%d%d",&a[i],&b[i]);
    }
    int l=1,r=n,res=0;
    while(l<=r){
        int mid=(l+r)/2;
        if(check(mid))res=mid,l=mid+1;
        else r=mid-1;
    }
    printf("%d\n",res);
}

int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
