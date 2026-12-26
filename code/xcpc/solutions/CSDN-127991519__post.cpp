#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int N=1e6+10,mod=998244353,owt=(mod+1)/2;
int n,m,k,u,v,a,b[N],sum[3],tot[3];
int col[N];
vector<int>e[N];
//1 2 二分图染色
bool dfs(int u,int fa,int c){
    col[u]=c;
    sum[c]=(sum[c]+b[u])%k;
    tot[c]++;
    for(auto &v:e[u]){
        if(v==fa)continue;
        if(col[v]==c)return 0;
        if(!col[v]){
            if(!dfs(v,u,c^3))return 0;
        }
    }
    return 1;
}
int solve(){
    if(k==2 || !dfs(1,0,1)){
        return n;
    }
    int u=1,v=2;
    if(sum[u]==sum[v]){
        return n;
    }
    if(sum[u]==(sum[v]+1)%k){
        return tot[v];
    }
    swap(u,v);
    if(sum[u]==(sum[v]+1)%k){
        return tot[v];
    }
    return 0;
}
int main(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i){
        scanf("%d%d",&a,&b[i]);
        b[i]=(b[i]-a+k)%k;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    printf("%d\n",solve());
    return 0;
}
