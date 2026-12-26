template<int N>
struct Bipartite{
    int col[N],q[N],n;
    vector<int> e[N];
    void init(int m){
        n=m;
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
    }
    void add(int u,int v){
        e[u].push_back(v);
        e[v].push_back(u);
    }
    bool run(){
        memset(col,0,(n+1)*sizeof *col);
        for(int s=1;s<=n;++s){
            if(col[s])continue;
            int l=0,r=0;
            col[s]=1;
            q[r++]=s;
            while(l<r){
                int u=q[l++];
                for(int &v:e[u]){
                    if(col[v]==col[u])return false;
                    if(col[v])continue;
                    col[v]=3-col[u];
                    q[r++]=v;
                }
            }
        }
        return true;
    }
};
