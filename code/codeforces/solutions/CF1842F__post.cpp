#include<iostream>
#include<vector>
#include<cstring>
#include<algorithm>
#include<set>
#include<map>
#include<queue>
using namespace std;
const int N=5e3+10,INF=0x3f3f3f3f;
vector<int>e[N];
int n,u,v,mn[N],dis[N];
void bfs(int u){
    for(int i=1;i<=n;++i)dis[i]=n+1;
    queue<int>q;
    q.push(u);
    dis[u]=0;
    int c=0,sum=0;
    while(!q.empty()){
        u=q.front();q.pop();
        c++;sum+=dis[u];
        mn[c]=min(mn[c],sum);
        for(auto &v:e[u]){
            if(dis[v]>dis[u]+1){
                dis[v]=dis[u]+1;
                q.push(v);
            }
        }
    }
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<n;++i){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    memset(mn,INF,sizeof mn);
    for(int i=1;i<=n;++i){
        bfs(i);
    }
    printf("0");
    for(int i=1;i<=n;++i){
        printf(" %d",(n-1)*i-2*mn[i]);
    }
    return 0;
}
