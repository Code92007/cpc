template<int N>
struct HLD{
    vector<int> e[N];
    int fa[N],dep[N],sz[N],son[N],top[N],id[N],cnt;
    void init(int n){
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
        sz[0]=dep[0]=0;
    }
    void add(int u,int v){
        e[u].push_back(v);
        e[v].push_back(u);
    }
    void dfs(int u,int f){
        fa[u]=f,dep[u]=dep[f]+1;
        sz[u]=1,son[u]=0;
        for(int &v:e[u]){
            if(v==f)continue;
            dfs(v,u);
            sz[u]+=sz[v];
            if(sz[v]>sz[son[u]])son[u]=v;
        }
    }
    void split(int u,int t){
        top[u]=t,id[u]=++cnt;
        if(son[u])split(son[u],t);
        for(int &v:e[u]){
            if(v!=fa[u] && v!=son[u])split(v,v);
        }
    }
    void build(int r){
        cnt=0;
        dfs(r,0);
        split(r,r);
    }
    int lca(int u,int v){
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]])swap(u,v);
            u=fa[top[u]];
        }
        return dep[u]<dep[v]?u:v;
    }
    template<class F>
    void path(int u,int v,F op){
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]])swap(u,v);
            op(id[top[u]],id[u]);
            u=fa[top[u]];
        }
        if(dep[u]>dep[v])swap(u,v);
        op(id[u],id[v]);
    }
};
