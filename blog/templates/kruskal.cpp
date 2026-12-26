template<int N>
struct Kruskal{
    struct edge{
        int u,v,w;
    };
    vector<edge> e;
    int fa[N],sz[N];
    ll ans;
    int find(int x){
        return fa[x]==x?x:fa[x]=find(fa[x]);
    }
    bool run(int n){
        for(int i=1;i<=n;++i){
            fa[i]=i,sz[i]=1;
        }
        sort(e.begin(),e.end(),[&](edge a,edge b){
            return a.w<b.w;
        });
        int cnt=0;
        ans=0;
        for(auto &a:e){
            int u=find(a.u),v=find(a.v);
            if(u==v)continue;
            if(sz[u]<sz[v])swap(u,v);
            fa[v]=u;
            sz[u]+=sz[v];
            ans+=a.w;
            if(++cnt==n-1)break;
        }
        return cnt==n-1;
    }
};
