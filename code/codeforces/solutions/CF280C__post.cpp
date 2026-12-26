#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,u,v,dep[N];
double ans;
vector<int>e[N];
void dfs(int u,int fa){
    ans+=1.0/dep[u];
    for(int v:e[u]){
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        dfs(v,u);
    }
}
int main(){
    scanf("%d",&n);
    for(int i=2;i<=n;++i){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dep[1]=1;
    dfs(1,-1);
    printf("%.7lf\n",ans);
    return 0;
}
