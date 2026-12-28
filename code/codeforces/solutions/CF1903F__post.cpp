#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2e5+10;
int t,n,m,a[M],b[M];
vector<int> g[4*N],rg[4*N];
int cnt,ord[4*N],bel[4*N];
bool vis[4*N];

// 点i拆成四个点，分别是4*i、4*i+1、4*i+2、4*i+3，表示i、非i、pi、非pi
int x(int i){
    return 4*(i-1);
}

int pre(int i){
    return 4*(i-1)+2;
}

void add(int u,int v){
    g[u].push_back(v);//正图
    rg[v].push_back(u);//反图
}

void imply(int u,int v){
    add(u,v);
    add(v^1,u^1);//逆否命题等价，所以也需要连边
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

bool sat(){ //korasaju板子部分，两次dfs
    cnt=0;
    for(int i=0;i<4*n;++i){
        if(!vis[i])dfs1(i);
    }
    for(int i=cnt;i;--i){
        int u=ord[i];
        if(!bel[u])dfs2(u,i);
    }
    for(int i=0;i<4*n;i+=2){//如果i、非i在一个scc内无解，否则有解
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
        imply(x(a[i])^1,x(b[i]));//非ai->bi，不选ai的话此时必须选bi，也就是两个点至少要选一个，也就是题目原限制
    }
    for(int l=1;l<=n;l+=d){
        int r=min(n,l+d-1);
        for(int i=l;i<=r;++i){
            imply(x(i),pre(i));//xi->pi，前缀优化建图部分
            if(i==l)continue;
            imply(pre(i-1),pre(i));//p[i-1]->p[i]，前缀优化建图部分
            // 同块中排在 i 前面的点
            imply(x(i),pre(i-1)^1);//xi->非p[i-1]，同块前缀约束限制部分
            // 下一块中与 i 的距离不足 d 的点
            if(r<n)imply(x(i),pre(min(n,i+d-1))^1);//xi->非p[i-1+d]，跨块前缀约束限制部分，前提是得有下一块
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
