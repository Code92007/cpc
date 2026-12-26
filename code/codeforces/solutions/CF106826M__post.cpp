#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10,INF=0x3f3f3f3f;
int t,n,m,mn[N];
ll ans[N];

struct edge{
    int u,v,w;
    bool touch(int l,int r)const{
        return (l<=u && u<=r) || (l<=v && v<=r);
    }
};

struct dsu{
    int fa[N],sz[N];

    void init(const vector<edge> &a){
        for(auto [u,v,w]:a){
            fa[u]=u,fa[v]=v;
            sz[u]=sz[v]=1;
        }
    }

    int find(int x){
        if(fa[x]==x)return x;
        return fa[x]=find(fa[x]);
    }

    bool merge(int x,int y){
        x=find(x),y=find(y);
        if(x==y)return false;
        if(sz[x]<sz[y])swap(x,y);
        fa[y]=x;
        sz[x]+=sz[y];
        return true;
    }
}f,g;

void solve(int l,int r,const vector<edge> &a,int cnt,ll sum){
    f.init(a);
    if(l==r){
        for(auto [u,v,w]:a){
            if(u==l || v==l)continue;
            if(f.merge(u,v)){
                ++cnt;
                sum+=w;
            }
        }
        ans[l]=cnt==n-2?sum+mn[l]:-1;
        return;
    }

    // f 跑完整的 Kruskal，g 只缩掉区间内每个询问都能用的树边
    g.init(a);
    for(auto e:a){
        if(f.merge(e.u,e.v) && !e.touch(l,r)){
            g.merge(e.u,e.v);
            ++cnt;
            sum+=e.w;
        }
    }

    // 在缩点后的图上，只用两端都在区间外的边跑 Kruskal
    f.init(a);
    vector<edge> b;
    b.reserve(a.size());
    for(auto e:a){
        e.u=g.find(e.u);
        e.v=g.find(e.v);
        if(e.u==e.v)continue;
        if(e.touch(l,r) || f.merge(e.u,e.v))b.push_back(e);
    }

    int mid=(l+r)/2;
    solve(l,mid,b,cnt,sum);
    solve(mid+1,r,b,cnt,sum);
}

void sol(){
    scanf("%d%d",&n,&m);
    fill(mn+1,mn+n+1,INF);
    vector<edge> a(m);
    for(auto &[u,v,w]:a){
        scanf("%d%d%d",&u,&v,&w);
        mn[u]=min(mn[u],w);
        mn[v]=min(mn[v],w);
    }
    sort(a.begin(),a.end(),[](const edge &x,const edge &y){
        return x.w<y.w;
    });
    solve(1,n,a,0,0);
    for(int i=1;i<=n;++i){
        printf("%lld%c",ans[i],i==n?'\n':' ');
    }
}

int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
