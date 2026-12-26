template<int N>
struct DSU{
    int fa[N],sz[N];
    void init(int n){
        for(int i=1;i<=n;++i){
            fa[i]=i,sz[i]=1;
        }
    }
    int find(int x){
        return fa[x]==x?x:fa[x]=find(fa[x]);
    }
    bool merge(int x,int y){
        x=find(x),y=find(y);
        if(x==y)return false;
        if(sz[x]<sz[y])swap(x,y);
        fa[y]=x;
        sz[x]+=sz[y];
        return true;
    }
};
