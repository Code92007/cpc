#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=1e5+10,INF=0x3f3f3f3f;
int n,m,q,dis[N],ans[N];
vector<P>e[N];
int bfs(int t){
    queue<int>q;
    q.push(1);
    memset(dis,INF,sizeof dis);
    dis[1]=0;
    while(!q.empty()){
        int u=q.front();q.pop();
        for(auto &[v,w]:e[u]){
            if(w<=t && dis[v]>dis[u]+1){
                dis[v]=dis[u]+1;
                q.push(v);
            }
        }
    }
    return *max_element(dis+1,dis+n+1);
}
int main(){
    cin>>n>>m>>q;
    for(int i=1;i<=m;++i){
        int u,v;
        cin>>u>>v;
        e[u].push_back(P(v,0));
        e[v].push_back(P(u,0));
    }
    for(int i=1;i<=q;++i){
        int u,v;
        cin>>u>>v;
        e[u].push_back(P(v,i));
        e[v].push_back(P(u,i));
    }
    for(int i=0;i<=q;){
        int d=bfs(i);
        int l=i+1,r=q;
        while(l<=r){
            int mid=(l+r)/2;
            if(d<=2*bfs(mid))l=mid+1;
            else r=mid-1;
        }
        while(i<=r)ans[i++]=d;
    }
    for(int i=0;i<=q;++i){
        cout<<ans[i]<<" \n"[i==q];
    }
    return 0;
}
