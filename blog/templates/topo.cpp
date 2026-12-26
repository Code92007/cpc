template<int N>
struct Topo{
    int n,d[N],q[N];
    vector<int> e[N];
    void init(int m){
        n=m;
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
    }
    bool run(){
        memset(d,0,(n+1)*sizeof *d);
        for(int i=1;i<=n;++i){
            for(int &v:e[i]){
                ++d[v];
            }
        }
        int l=0,r=0;
        for(int i=1;i<=n;++i){
            if(!d[i])q[r++]=i;
        }
        while(l<r){
            int u=q[l++];
            for(int &v:e[u]){
                if(!--d[v])q[r++]=v;
            }
        }
        return r==n;
    }
};
