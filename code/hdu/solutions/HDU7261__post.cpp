#include<cstdio>
#include<algorithm>
#include<vector>
#include<stack>
using namespace std;
const int N=2e5+10,M=2e6+4e5+10;
int t,n,m,u,v,cnt,ed,head[M],deg[M];
int to[M],nex[M],ans[M];
inline void add(int u,int v){
    to[++cnt]=v;
    nex[cnt]=head[u];
    head[u]=cnt;
    ans[(cnt+1)>>1]=-1;
}
void dfs(int u){
    for(int i=head[u];i;i=head[u]){
        head[u]=nex[i];
        int id=(i+1)>>1;
        if(~ans[id])continue;
        ans[id]=i&1;
        dfs(to[i]);
    }
}
void sol(){
    scanf("%d%d",&n,&m);cnt=0;
    for(int i=0;i<=n;++i)head[i]=deg[i]=0;
    for(int i=1;i<=m;++i){
        scanf("%d%d",&u,&v);
        deg[u]++;deg[v]++;
        add(u,v);add(v,u);
    }
    for(int i=1;i<=n;++i){
        if(deg[i]&1)add(0,i),add(i,0);
    }
    for(int i=0;i<=n;++i){
        dfs(i);
    }
    for(int i=1;i<=m;++i)printf("%d",ans[i]);
    puts("");
}
int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
