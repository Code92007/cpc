template<int N>
struct LCA{
    static const int K=32-__builtin_clz(N);
    int fa[N][K],dep[N];
    vector<int> e[N];
    void init(int n){
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
        dep[0]=0;
        memset(fa[0],0,sizeof fa[0]);
    }
    void add(int u,int v){
        e[u].push_back(v);
        e[v].push_back(u);
    }
    void build(int u,int f=0){
        dep[u]=dep[f]+1;
        fa[u][0]=f;
        for(int i=1;i<K;++i){
            fa[u][i]=fa[fa[u][i-1]][i-1];
        }
        for(int &v:e[u]){
            if(v!=f)build(v,u);
        }
    }
    int lca(int u,int v){
        if(dep[u]<dep[v])swap(u,v);
        for(int i=K-1;i>=0;--i){
            if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
        }
        if(u==v)return u;
        for(int i=K-1;i>=0;--i){
            if(fa[u][i]==fa[v][i])continue;
            u=fa[u][i],v=fa[v][i];
        }
        return fa[u][0];
    }
    int dist(int u,int v){
        return dep[u]+dep[v]-2*dep[lca(u,v)];
    }
};
