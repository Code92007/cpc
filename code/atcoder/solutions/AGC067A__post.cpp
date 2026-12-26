#include<bits/stdc++.h>
using namespace std;
const int N=2005;
int T,n,m,col[N];
bool g[N][N];

bool bfs(int s){
    queue<int>q;
    col[s]=1;
    q.push(s);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int v=1;v<=n;++v){
            if(u==v || g[u][v])continue; // 剩下的 v 都是 u 在补图中的邻点
            if(!col[v]){
                col[v]=3-col[u];
                q.push(v);
            }
            else if(col[v]==col[u])return false;
        }
    }
    return true;
}

bool sol(){
    scanf("%d%d",&n,&m);
    if(1ll*n*(n-2)>4ll*m){
        for(int i=1;i<=m;++i){
            scanf("%*d%*d"); // 读完本组剩余的边
        }
        return false;
    }
    for(int i=1;i<=n;++i){
        col[i]=0;
        fill(g[i]+1,g[i]+n+1,false);
    }
    for(int i=1;i<=m;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u][v]=g[v][u]=true;
    }
    for(int i=1;i<=n;++i){
        if(!col[i] && !bfs(i))return false;
    }
    return true;
}

int main(){
    scanf("%d",&T);
    while(T--){
        puts(sol()?"Yes":"No");
    }
    return 0;
}
