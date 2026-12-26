#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
typedef long long ll;
typedef pair<int,int> P;
int n,q,x,y,u,v,w;
ll sum[N],ans;
bool ok[N];
multiset<int>now[N];
vector<int>e[N];
struct edge{
    int u,v,w;
}f[N];
ll cal(int x){
    if(ok[x])return sum[x];
    ll mx=*now[x].rbegin(),oth=sum[x]-mx;
    if(mx>oth)return mx-oth;
    else return sum[x]&1;
}
void dfs(int u,int fa){
    int c=0;
    for(auto &v:e[u]){
        if(v==fa)continue;
        dfs(v,u);c++;
    }
    if(!c)ok[u]=1;
    ans+=cal(u);
}
void add(int u,int y){
    now[u].insert(y);
    sum[u]+=y;
    ans+=cal(u);
}
void add2(int u,int v,int w){
    sum[u]+=w;
    now[u].insert(w);
    e[u].push_back(v);
}
void del(int u,int y){
    ans-=cal(u);
    sum[u]-=y;
    now[u].erase(now[u].find(y));
}
int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<n;++i){
        scanf("%d%d%d",&u,&v,&w);
        add2(u,v,w);
        swap(u,v);
        add2(u,v,w);
        f[i]={u,v,w};
    }
    dfs(1,0);
    printf("%lld\n",ans/2);
    while(q--){
        scanf("%d%d",&x,&y);
        int u=f[x].u,v=f[x].v,w=f[x].w;
        del(u,w);add(u,y);
        swap(u,v);
        del(u,w);add(u,y);
        f[x].w=y;
        printf("%lld\n",ans/2);
    }
    return 0;
}
